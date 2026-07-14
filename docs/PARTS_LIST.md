# Parts List (Bill of Materials)

Prices are approximate and will drift — check current pricing at checkout.
This BOM is sized for a **3-zone** system (matches the default
`NUM_ZONES = 3` in `gardening_system.ino`); scale quantities up/down for a
different zone count.

| Qty | Part | Approx. price | Where to buy |
|---|---|---|---|
| 1 | Arduino Uno R3 (or compatible) | $14–28 | [Amazon — official Arduino Uno REV3](https://www.amazon.com/Arduino-A000066-ARDUINO-UNO-R3/dp/B008GRTSV6) or [Amazon — ELEGOO Uno R3 (budget-compatible)](https://www.amazon.com/ELEGOO-Board-ATmega328P-ATMEGA16U2-Compliant/dp/B01EWOE0UU) |
| 3 | Capacitive soil moisture sensor v2.0 | $7–10 for a 5-pack | [Amazon — DFRobot Gravity capacitive sensor](https://www.amazon.com/DFROBOT-Gravity-Capacitive-Corrosion-Resistant/dp/B01GHY0N4K) or [Amazon — 5-pack corrosion-resistant sensors](https://www.amazon.com/Stemedu-Capacitive-Corrosion-Resistant-Electronic/dp/B0BTHL6M19) |
| 1 | 4-channel 5V relay module (opto-isolated) | $8–10 | [Amazon — ELEGOO 4-channel relay module](https://www.amazon.com/Channel-4-Channel-Control-Arduino-Optocoupler/dp/B07RZF67QB) |
| 3 | 12V DC submersible mini water pump | $8–12 each | [Amazon — 2-pack 12V mini submersible pump](https://www.amazon.com/MOUNTAIN_ARK-Submersible-Aquarium-Hydroponic-Fountains/dp/B015GOGPSU) |
| 1 | 12V power supply (sized for all pumps running at once) | $10–15 | Search "12V DC power supply" for your total pump current draw + headroom |
| 1 | LM2596 buck converter module (12V → 5V) | $6–9 | [Amazon — DROK LM2596 adjustable buck converter](https://www.amazon.com/DROK-Display-LM2596-Buck-Converter/dp/B0GPWSHH7Q) |
| 3 | 1N4001 flyback diodes (if not built into relay module) | ~$1 for a pack | Any electronics retailer (Amazon, DigiKey, Microcenter) |
| — | Jumper wires (M-M, M-F) | $6–8 | [Amazon — Elegoo Dupont jumper wire kit](https://www.amazon.com/Gikfun-Capacitive-Corrosion-Resistant-Detection/dp/B07H3P1NRM) *(bundled with sensor listings above, or buy a dedicated kit)* |
| — | Tubing + fittings for pump output | $5–10 | Any hardware store; match your pump's outlet diameter |
| — | 3D printer filament (PETG recommended over PLA for outdoor UV/moisture resistance) | $15–20/roll | Any filament supplier — enclosure uses well under a full roll |

**Approximate total: $90–130** for a 3-zone system, before a 3D printer if
you don't already have access to one.

## Enclosure

A parametric enclosure (base tray + snap-fit lid) is included in
`hardware/enclosure.scad`, with pre-rendered `enclosure_base.stl` and
`enclosure_lid.stl` ready to slice — see `hardware/README.md`. It's sized
for a stock Arduino Uno + generic 4-channel relay module + small buck
converter; measure your actual boards and adjust the dimension variables at
the top of the `.scad` file before printing if your parts differ.

## Notes

- **Capacitive vs. resistive sensors:** buy capacitive, not resistive. The
  original bare 2-prong resistive sensors corrode within weeks of soil
  contact. All linked sensors above are capacitive.
- **Relay module logic level:** confirm "active-LOW" in the listing — the
  firmware in this repo assumes active-LOW relays (`RELAY_ON = LOW` in
  `gardening_system.ino`). If you buy an active-HIGH module, swap that
  constant.
- **Pump sizing:** the linked pumps are small (aquarium/fountain-grade),
  sized for individual potted plants or a small raised bed. For a larger
  garden bed, size up to a dedicated garden drip-irrigation pump instead.
