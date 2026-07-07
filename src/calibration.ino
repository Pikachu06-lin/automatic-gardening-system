/*
 * calibration.ino
 * ----------------
 * Interactive per-zone sensor calibration over the Serial Monitor.
 *
 * Arduino compiles every .ino file in a sketch folder together as one
 * translation unit (concatenated in alphabetical order after the main
 * file), so this shares all globals/functions declared in
 * gardening_system.ino directly - no header needed.
 *
 * Usage (via Serial Monitor, 9600 baud, line ending = Newline):
 *   CAL              -> enter calibration mode
 *   During calibration, for each zone:
 *     - place the sensor in DRY air/soil, send: D
 *     - place the sensor in a cup of water / fully saturated soil, send: W
 *     - send: N          -> save this zone's readings and move to next zone
 *   EXIT             -> leave calibration mode without changing remaining zones
 */

enum CalState { CAL_IDLE, CAL_WAIT_DRY, CAL_WAIT_WET };

// Forward declarations (functions are used before their definitions below)
void printCalibrationPrompt();
void printStatus();
void handleCalibrationCommand(const String& cmd);


static CalState calState = CAL_IDLE;
static uint8_t calZoneIdx = 0;
static int calDryReading = -1;
static int calWetReading = -1;

void enterCalibrationMode() {
  calState = CAL_WAIT_DRY;
  calZoneIdx = 0;
  calDryReading = -1;
  calWetReading = -1;

  Serial.println(F("=== Calibration mode ==="));
  printCalibrationPrompt();
}

void printCalibrationPrompt() {
  Serial.print(F("Zone "));
  Serial.print(calZoneIdx);
  Serial.println(F(": place sensor in DRY soil/air, then send 'D'"));
}

void handleCalibrationCommand(const String& cmd) {
  if (cmd == "EXIT") {
    Serial.println(F("Calibration cancelled for remaining zones."));
    calState = CAL_IDLE;
    return;
  }

  if (calState == CAL_WAIT_DRY && cmd == "D") {
    calDryReading = analogRead(MOISTURE_PINS[calZoneIdx]);
    Serial.print(F("  Dry reading captured: "));
    Serial.println(calDryReading);
    Serial.println(F("Now place sensor in WATER/saturated soil, then send 'W'"));
    calState = CAL_WAIT_WET;
    return;
  }

  if (calState == CAL_WAIT_WET && cmd == "W") {
    calWetReading = analogRead(MOISTURE_PINS[calZoneIdx]);
    Serial.print(F("  Wet reading captured: "));
    Serial.println(calWetReading);

    if (calWetReading >= calDryReading) {
      Serial.println(F("  WARNING: wet reading should be LOWER than dry reading"));
      Serial.println(F("  for this sensor type. Check wiring/sensor and redo this zone."));
      Serial.println(F("  Send 'D' to recapture dry, or 'N' to accept anyway."));
      return;
    }

    Serial.println(F("  Send 'N' to save and move to the next zone."));
    return;
  }

  if (cmd == "N") {
    if (calDryReading < 0 || calWetReading < 0) {
      Serial.println(F("  Capture both D and W readings before moving on."));
      return;
    }

    saveCalibration(calZoneIdx, calDryReading, calWetReading);
    Serial.print(F("Zone "));
    Serial.print(calZoneIdx);
    Serial.println(F(" calibration saved."));

    calZoneIdx++;
    calDryReading = -1;
    calWetReading = -1;

    if (calZoneIdx >= NUM_ZONES) {
      Serial.println(F("=== All zones calibrated ==="));
      calState = CAL_IDLE;
    } else {
      calState = CAL_WAIT_DRY;
      printCalibrationPrompt();
    }
    return;
  }

  Serial.println(F("  Unrecognized command during calibration."));
}

void handleSerialCommands() {
  if (!Serial.available()) {
    return;
  }

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();

  if (cmd.length() == 0) {
    return;
  }

  if (calState == CAL_IDLE) {
    if (cmd == "CAL") {
      enterCalibrationMode();
    } else if (cmd == "STATUS") {
      printStatus();
    } else {
      Serial.println(F("Commands: CAL (calibrate), STATUS (print zone readings)"));
    }
    return;
  }

  handleCalibrationCommand(cmd);
}

void printStatus() {
  for (uint8_t i = 0; i < NUM_ZONES; i++) {
    Serial.print(F("Zone "));
    Serial.print(i);
    Serial.print(F(": moisture="));
    Serial.print(readMoisturePercent(i));
    Serial.print(F("%  pump="));
    Serial.println(zones[i].pumpRunning ? F("ON") : F("OFF"));
  }
}
