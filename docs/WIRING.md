# Wiring & Power Distribution

## Bill of materials (per zone, x3 for a 3-zone system)

| Part | Notes |
|---|---|
| Arduino Uno/Nano | 1 controls all zones |
| Capacitive soil moisture sensor | analog output, corrosion-resistant (avoid resistive probes — they degrade fast) |
| 5V relay module (active-LOW) | switches the 12V pump circuit, opto-isolated from the Arduino's logic |
| 12V DC submersible/inline pump | one per zone |
| Flyback diode (1N4001 or similar) | across the pump terminals if the relay module doesn't already include one |
| 12V power supply | sized for all pumps running worst-case simultaneously |
| 5V buck converter / 7805 linear regulator + caps | steps 12V down to a clean 5V rail for the Arduino + sensors, isolated from pump switching noise |

## Power distribution

```
12V SUPPLY ──┬──────────────────────────────► Relay COM (pump +12V feed)
             │
             └──► [Buck converter / 7805 IC] ──► 5V ──► Arduino VIN/5V, sensors
                        │
                        └──► decoupling caps (100nF + 100uF) at the regulator
                             output, close to the Arduino's power pins
```

Key points:
- Pump switching (12V, inductive load) is kept on a **separate power path**
  from the Arduino's 5V logic rail — sharing a single regulator between pumps
  and logic invites brownouts/resets when a pump's inrush current dips the
  rail.
- Each relay module is opto-isolated, so a pump fault can't feed 12V back
  into a digital I/O pin.
- A flyback diode across each pump (cathode to +12V, anode to the pump's
  switched terminal) suppresses the inductive kickback when the relay opens.

## Per-zone signal wiring

```
Soil Moisture Sensor          Arduino
  VCC ───────────────────────  5V
  GND ───────────────────────  GND
  AOUT ──────────────────────  A0 (zone 0) / A1 (zone 1) / A2 (zone 2)

Relay Module                  Arduino
  VCC ───────────────────────  5V
  GND ───────────────────────  GND
  IN  ───────────────────────  D2 (zone 0) / D3 (zone 1) / D4 (zone 2)

Relay Module                  Pump circuit
  COM ───────────────────────  12V supply +
  NO  ───────────────────────  Pump +
  Pump − ────────────────────  12V supply GND (common with Arduino GND)
```

All grounds (Arduino, relay logic side, 12V supply) must be tied to a common
ground for the relay's opto-isolator to switch reliably.

## Enclosure

The physical enclosure (3D modeled/printed, see resume) houses the Arduino,
relay board, and regulator, with cable glands for the sensor leads and pump
tubing to keep the electronics dry — sensor probes and pump/tubing live
outside the enclosure at each plant, connected back via weatherproof
connectors.
