# Build Guide

## 1. Assemble the electronics

1. Wire each zone's soil moisture sensor and relay module per
   `docs/WIRING.md`.
2. Build the power distribution board: 12V input → relay COM terminals in
   parallel, and 12V → buck converter/7805 → 5V rail feeding the Arduino and
   sensors. Add the flyback diode across each pump if the relay module
   doesn't already carry one.
3. Bench-test each relay with the pump disconnected first: upload a trivial
   sketch that pulses each relay pin, and confirm you hear/feel it click
   before wiring in the actual pump.

## 2. Flash the firmware

1. Open `src/gardening_system.ino` in the Arduino IDE (it will pick up
   `src/calibration.ino` automatically as part of the same sketch).
2. Adjust `NUM_ZONES`, pin arrays, and `MOISTURE_THRESHOLD_PCT[]` at the top
   of `gardening_system.ino` to match your build.
3. Upload, then open the Serial Monitor at 9600 baud, line ending set to
   "Newline".

## 3. Calibrate each zone's sensor

Sensor raw readings vary by soil type, sensor batch, and probe depth, so
calibrate rather than hardcoding — this is what the resume's "sensor
calibration routines" bullet refers to.

1. Send `CAL` in the Serial Monitor.
2. For zone 0: place the sensor in dry air (or dry soil), send `D`. Then
   place it in a cup of water (or fully saturated soil), send `W`.
3. Send `N` to save that zone and move to the next.
4. Repeat for all zones. Calibration values are written to EEPROM, so they
   persist across power cycles/re-flashes.
5. Send `STATUS` at any time to print live moisture % and pump state per
   zone, useful for verifying calibration looks sane before deploying.

## 4. Tune watering behavior

- `MOISTURE_THRESHOLD_PCT[]` — the % below which a zone starts watering.
  Start conservative (e.g. 30-35%) and adjust based on the plant.
- `MAX_PUMP_RUN_MS` — safety cutoff per watering cycle; set based on your
  pump's flow rate and pot/bed size so a single cycle can't overwater.
- `CHECK_INTERVAL_MS` — how often each zone is re-checked; the shipped
  demo value (1 minute) is deliberately short for testing — set this to
  30-60 minutes for actual deployment so soil has time to absorb water
  between checks.

## 5. Deploy

1. Mount sensors at root depth for each plant, verify tubing/pump placement.
2. Power on, confirm `STATUS` readings look reasonable for current soil
   conditions.
3. Let it run unattended, checking `STATUS`/logs periodically for the first
   few days to confirm watering behavior matches expectations before fully
   trusting it.

## Troubleshooting

**Moisture readings jump around wildly or read 0%/100% constantly**
- Check the sensor's analog signal wire isn't loose or shorted — a floating
  analog input picks up noise.
- Confirm the sensor is fully inserted to its marked depth; partial
  insertion gives inconsistent capacitance readings.
- Re-run calibration (`CAL`) — if dry/wet reference points were captured
  sloppily (e.g., sensor not actually dry, or not actually submerged), every
  reading afterward will be skewed.

**A zone's pump won't turn on even though `STATUS` shows low moisture**
- Check `MAX_PUMP_RUN_MS` didn't just trip — if the pump ran its full
  allowed cycle recently, it won't restart until the next `CHECK_INTERVAL_MS`
  window.
- Verify the relay clicks audibly when the zone should activate — if it
  clicks but the pump doesn't run, the fault is downstream (pump wiring,
  pump power supply, or the pump itself), not the firmware.
- Confirm the relay module's trigger polarity matches `RELAY_ON`/`RELAY_OFF`
  in the code — a relay wired active-HIGH when the code assumes active-LOW
  will behave exactly backwards (off when it should be on).

**Arduino resets or browns out when a pump starts**
- This is almost always the 12V pump surge dipping a shared power rail —
  revisit `docs/WIRING.md`'s power distribution section and confirm the
  Arduino's 5V rail is regulated separately from the pump switching path,
  not sharing the same source without a dedicated regulator.
- Add a bulk capacitor (e.g., 470–1000µF) across the 5V rail near the
  Arduino if brownouts persist after separating the supplies.

**EEPROM calibration doesn't persist across power cycles**
- Confirm you sent `N` to actually save each zone during calibration —
  `D`/`W` alone only capture readings into RAM, `N` is what commits them to
  EEPROM via `saveCalibration()`.
- EEPROM has a finite write-cycle lifespan (~100,000 writes per cell) — not
  a practical concern for occasional recalibration, but avoid calling
  `saveCalibration()` in a loop or automated routine.

**Serial Monitor shows garbled text**
- Confirm baud rate is set to 9600 in the Serial Monitor dropdown, matching
  `Serial.begin(9600)` in the sketch.
