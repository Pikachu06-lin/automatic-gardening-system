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
