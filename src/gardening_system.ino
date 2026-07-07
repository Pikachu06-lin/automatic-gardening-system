/*
 * Automatic Gardening System
 * ---------------------------
 * Multi-zone soil moisture monitoring + automated pump control.
 *
 * - Reads capacitive/resistive soil moisture sensors on N zones
 * - Converts raw ADC readings to a calibrated 0-100% moisture value
 *   using per-zone dry/wet calibration points (see calibration.ino)
 * - Drives a relay per zone to run a water pump when moisture drops
 *   below that zone's threshold
 * - Non-blocking (millis()-based) so all zones are serviced every loop
 *   without delay() stalling the others
 * - Serial logging for monitoring + a serial-command calibration mode
 *
 * Hardware assumed (see docs/WIRING.md for full schematic):
 *   - N soil moisture sensors -> analog pins
 *   - N relay modules (active-LOW) -> digital pins, each switching a
 *     12V pump through a flyback-protected MOSFET/relay stage
 *   - Shared 5V logic rail (regulated from 12V supply via a buck
 *     converter / 7805-style IC) powering the Arduino + sensors
 */

#include <EEPROM.h>

// Defined in calibration.ino (Arduino auto-generates cross-file prototypes,
// but we declare explicitly here so the code also builds cleanly with
// stricter toolchains / outside the Arduino IDE).
void handleSerialCommands();

// ---------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------
const uint8_t NUM_ZONES = 3;

const uint8_t MOISTURE_PINS[NUM_ZONES] = { A0, A1, A2 };
const uint8_t PUMP_RELAY_PINS[NUM_ZONES] = { 2, 3, 4 };

// Active-LOW relay modules: LOW = pump ON, HIGH = pump OFF
const uint8_t RELAY_ON = LOW;
const uint8_t RELAY_OFF = HIGH;

// Moisture percentage below which a zone's pump activates
const uint8_t MOISTURE_THRESHOLD_PCT[NUM_ZONES] = { 35, 35, 30 };

// Safety cutoff: never run a single zone's pump longer than this per
// watering cycle, even if the sensor still reads dry (protects against a
// failed/disconnected sensor causing continuous pumping)
const unsigned long MAX_PUMP_RUN_MS = 15000UL; // 15 seconds

// Minimum time between watering checks per zone, to let water soak in
// before re-measuring moisture
const unsigned long CHECK_INTERVAL_MS = 60UL * 1000UL; // 1 minute (demo value;
                                                        // use 30-60 min in the field)

// EEPROM layout: 2 calibration ints (dry, wet) per zone
const int EEPROM_BASE_ADDR = 0;

// ---------------------------------------------------------------------
// Per-zone runtime state
// ---------------------------------------------------------------------
struct ZoneState {
  int dryRaw;             // raw ADC value in dry soil (0% moisture reference)
  int wetRaw;             // raw ADC value in fully wet soil (100% moisture reference)
  unsigned long lastCheckMs;
  unsigned long pumpStartMs;
  bool pumpRunning;
};

ZoneState zones[NUM_ZONES];

// ---------------------------------------------------------------------
// Calibration storage (see calibration.ino for the interactive routine)
// ---------------------------------------------------------------------
void loadCalibration() {
  for (uint8_t i = 0; i < NUM_ZONES; i++) {
    int addr = EEPROM_BASE_ADDR + i * (2 * sizeof(int));
    int dry, wet;
    EEPROM.get(addr, dry);
    EEPROM.get(addr + sizeof(int), wet);

    // Sanity-check stored values; fall back to safe defaults if EEPROM
    // has never been written (fresh board reads as 0xFF / -1 typically)
    if (dry <= 0 || wet <= 0 || dry <= wet) {
      dry = 700;  // typical raw reading for dry soil (higher resistance)
      wet = 300;  // typical raw reading for saturated soil
    }
    zones[i].dryRaw = dry;
    zones[i].wetRaw = wet;
  }
}

void saveCalibration(uint8_t zoneIdx, int dry, int wet) {
  int addr = EEPROM_BASE_ADDR + zoneIdx * (2 * sizeof(int));
  EEPROM.put(addr, dry);
  EEPROM.put(addr + sizeof(int), wet);
  zones[zoneIdx].dryRaw = dry;
  zones[zoneIdx].wetRaw = wet;
}

// ---------------------------------------------------------------------
// Sensor reading
// ---------------------------------------------------------------------
uint8_t readMoisturePercent(uint8_t zoneIdx) {
  int raw = analogRead(MOISTURE_PINS[zoneIdx]);

  // Map raw ADC (dry..wet) onto 0..100%, clamped to valid range.
  // Sensors read HIGHER raw values when drier, hence dry -> 0%, wet -> 100%.
  long pct = map(raw, zones[zoneIdx].dryRaw, zones[zoneIdx].wetRaw, 0, 100);
  pct = constrain(pct, 0L, 100L);
  return (uint8_t)pct;
}

// ---------------------------------------------------------------------
// Pump control
// ---------------------------------------------------------------------
void startPump(uint8_t zoneIdx) {
  digitalWrite(PUMP_RELAY_PINS[zoneIdx], RELAY_ON);
  zones[zoneIdx].pumpRunning = true;
  zones[zoneIdx].pumpStartMs = millis();

  Serial.print(F("[Zone "));
  Serial.print(zoneIdx);
  Serial.println(F("] Pump ON"));
}

void stopPump(uint8_t zoneIdx) {
  digitalWrite(PUMP_RELAY_PINS[zoneIdx], RELAY_OFF);
  zones[zoneIdx].pumpRunning = false;

  Serial.print(F("[Zone "));
  Serial.print(zoneIdx);
  Serial.println(F("] Pump OFF"));
}

// ---------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------
void setup() {
  Serial.begin(9600);

  for (uint8_t i = 0; i < NUM_ZONES; i++) {
    pinMode(PUMP_RELAY_PINS[i], OUTPUT);
    digitalWrite(PUMP_RELAY_PINS[i], RELAY_OFF); // fail-safe: pumps off at boot

    zones[i].lastCheckMs = 0;
    zones[i].pumpStartMs = 0;
    zones[i].pumpRunning = false;
  }

  loadCalibration();

  Serial.println(F("Automatic Gardening System - booted"));
  Serial.println(F("Type 'CAL' over serial to enter calibration mode."));
}

// ---------------------------------------------------------------------
// Main loop
// ---------------------------------------------------------------------
void loop() {
  handleSerialCommands(); // see calibration.ino

  unsigned long now = millis();

  for (uint8_t i = 0; i < NUM_ZONES; i++) {
    // Safety cutoff: force pump off if it's exceeded max run time
    if (zones[i].pumpRunning && (now - zones[i].pumpStartMs >= MAX_PUMP_RUN_MS)) {
      stopPump(i);
      zones[i].lastCheckMs = now; // don't re-check until next interval
      continue;
    }

    if (zones[i].pumpRunning) {
      continue; // still watering this zone, skip re-measuring for now
    }

    if (now - zones[i].lastCheckMs < CHECK_INTERVAL_MS) {
      continue; // not time to check this zone yet
    }

    zones[i].lastCheckMs = now;
    uint8_t moisture = readMoisturePercent(i);

    Serial.print(F("[Zone "));
    Serial.print(i);
    Serial.print(F("] Moisture: "));
    Serial.print(moisture);
    Serial.println(F("%"));

    if (moisture < MOISTURE_THRESHOLD_PCT[i]) {
      startPump(i);
    }
  }
}
