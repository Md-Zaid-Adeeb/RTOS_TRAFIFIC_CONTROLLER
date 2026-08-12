# Circuit / Wiring Notes

## Components
- 1x Arduino Mega 2560
- 1x Red LED + 220Ω resistor
- 1x Yellow LED + 220Ω resistor
- 1x Green LED + 220Ω resistor
- 1x LED for pedestrian "Walk" signal + 220Ω resistor
- 1x Push button (for pedestrian crossing request)
- Jumper wires + breadboard

## Wiring

| Component | Arduino Mega Pin | Notes |
|---|---|---|
| Red LED (anode) | D8 | Cathode → resistor → GND |
| Yellow LED (anode) | D9 | Cathode → resistor → GND |
| Green LED (anode) | D10 | Cathode → resistor → GND |
| Pedestrian LED (anode) | D11 | Cathode → resistor → GND |
| Push Button | D2 | Other leg → GND (uses internal `INPUT_PULLUP`, no external resistor needed) |

## Notes
- Pin D2 supports external interrupts on the Mega, so the pedestrian
  button logic can later be upgraded from polling to an ISR-based design.
- All LEDs are driven directly from digital pins through a current
  limiting resistor — safe for simulation and low-power real hardware.
