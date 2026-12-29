# MF60-Gondola v2

Build this firmware for the PCB that connects U1 PA10, PB11, PB2, PA1, PB4 and PB3 to LED1 through LED6. Boards with the earlier wiring need the previous `gondola` firmware from the history of this repository. The pin assignments differ, so the two firmware versions are not interchangeable. Both versions share the same key addresses and USB ID.

STM32F072CBT6 · STM32 DFU · COL2ROW · PMW3360 · MyFi USB `0x4D46:0x4744`

## Pins

| Signal | GPIO, in order |
| --- | --- |
| ROW0 to ROW4 | PA15, PB5, PA3, PB1, PA2 |
| COL0 to COL14 | PA9, PA8, PB15, PB14, PB13, PB12, PB10, PB0, PA0, PF1, PF0, PC15, PC14, PC13, PB9 |
| LED1 to LED6 | PA10, PB11, PB2, PA1, PB4, PB3 |
| PMW3360 | CS PA4, SCK PA5, MISO PA6, MOSI PA7 |

## Keys and indicators

- The keymap and sensor settings match the six-layer `myfi` keymap of the earlier version. Hold the center thumb key (`DRG_SCR`) to scroll with the trackball. The default sensitivity is 800 CPI.
- LED1 through LED6 show layers 0 through 5. Only the LED for the highest active layer lights. Suspend turns all six off. Each LED is driven from its anode through a 220 Ω series resistor.

## Build

Place this folder at `keyboards/myfi/mf60_gondola_v2/` in QMK Userspace.

```sh
qmk compile -kb myfi/mf60_gondola_v2 -km default
qmk compile -kb myfi/mf60_gondola_v2 -km via
```

For VIA, use the `via` build with [via.json](via.json).
