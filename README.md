# Automatic Gardening System

A multi-zone automated irrigation system: capacitive soil moisture sensors
feed an Arduino that drives a relay-switched 12V pump per zone, with
per-zone calibration, a safety cutoff against sensor/pump faults, and a
non-blocking control loop so all zones are serviced independently.

## Highlights

- **Multi-zone, non-blocking control loop** — `millis()`-based scheduling
  services every zone each pass without `delay()` stalling the others.
- **Interactive sensor calibration** — a serial-command routine (`CAL` →
  `D`/`W`/`N`) captures dry/wet reference points per zone and persists them
  to EEPROM, rather than relying on hardcoded ADC thresholds that vary by
  sensor batch and soil type.
- **Fail-safe pump control** — a hard cutoff (`MAX_PUMP_RUN_MS`) stops any
  zone's pump after a bounded time even if the sensor fails or stays
  "dry," and all relays default OFF at boot.
- **Isolated power distribution** — pump switching (12V, inductive) is kept
  on a separate path from the Arduino's regulated 5V logic rail; see
  `docs/WIRING.md`.
- **Weatherproof physical build** — 3D-modeled/printed enclosure for
  outdoor deployment (see resume for the CAD work).

## Repo layout

```
src/
  gardening_system.ino   main control loop: sensing, watering, safety cutoff
  calibration.ino        serial-driven per-zone calibration routine
docs/
  WIRING.md              full schematic, power distribution, BOM
  BUILD_GUIDE.md         assembly, flashing, calibration, tuning, deployment, troubleshooting
  PARTS_LIST.md          shoppable parts list with real purchase links and pricing
hardware/
  enclosure.scad         parametric OpenSCAD enclosure (base + snap-fit lid)
  enclosure_base.stl     pre-rendered, print-ready base tray
  enclosure_lid.stl      pre-rendered, print-ready lid
  README.md              CAD notes, re-rendering instructions, assembly
```

## Quick start

1. Order parts from `docs/PARTS_LIST.md`.
2. Wire the hardware per `docs/WIRING.md`.
3. Print `hardware/enclosure_base.stl` and `hardware/enclosure_lid.stl` (or
   adjust `hardware/enclosure.scad` first if your board footprints differ).
4. Open `src/gardening_system.ino` in the Arduino IDE (it automatically
   includes `src/calibration.ino` as part of the same sketch).
5. Flash, open Serial Monitor at 9600 baud, send `CAL` to calibrate each
   zone's sensor.
6. See `docs/BUILD_GUIDE.md` for full step-by-step instructions, tuning
   guidance, and troubleshooting.

## Why this design

Soil moisture sensor raw readings vary meaningfully by sensor batch, probe
depth, and soil composition — a fixed ADC threshold either overwaters
sandy soil or leaves clay-heavy soil parched. Calibrating each zone against
its own dry/wet reference points, and storing that calibration in EEPROM,
makes the system portable across different sensors and garden beds without
touching the code.
