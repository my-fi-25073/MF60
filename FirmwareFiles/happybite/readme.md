# MF60-HappyBite

**Build `default` or `via` for the current PCB.** Both use the [VIA v3 definition](via.json), the same initial keymap and STM32F072CBT6 with the STM32 DFU bootloader. USB VID 0x4D46 and PID 0x4842 encode MF and HB.

| Signal | GPIO, in order |
| --- | --- |
| ROW0 to ROW4 | PA15, PA9, PA8, PB12, PF1 |
| COL0 to COL7 | PB11, PB10, PB2, PB1, PB0, PA7, PA6, PA5 |
| COL8 to COL14 | PB15, PA10, PB7, PB6, PB5, PB4, PB3 |
| Esc LED, Caps LED | PB13, PB14 |

These pins match the current [KiCad design](../../KicadFiles/MF60-HappyBite/).

## Controls

Hold the key immediately right of Space for Fn. This key remains on the main PCB with either spacebar.

| Hold Fn and press | Action |
| --- | --- |
| Esc | Grave |
| 1 through 0, minus, equals | F1 through F12 |
| Backspace | Delete |
| W / A / S / D | Up / Left / Down / Right |
| H / J / K / L | Left / Down / Up / Right |
| U / I / O / P | Home / Page Down / Page Up / End |
| M / comma / period | Mute / Volume down / Volume up |
| Caps Lock / Left Alt | Left Ctrl / Left GUI, also available without the tabs |
| B | Enter DFU |

For hardware DFU, hold Boot while pressing and releasing Reset, then release Boot. The Esc LED indicates a non-base layer. The Caps LED follows the host Caps Lock state. Both outputs are active high through 220 Ω series resistors.

## Layout

The [matrix KLE](../../OtherFiles/MF60-HappyBite/HappyBite-layout.json) uses the switch geometry from 770f1b8. The matrix is 5 × 15, COL2ROW. Its 76 switch positions use 66 distinct addresses. Alternative footprints sharing the same address are mutually exclusive. Keymap arguments include all alternative-only addresses, so the physical size of the selected layout can be smaller.

Firmware built for earlier schematics uses different pins and will miss keys on the current PCB.

VIA exposes Backspace, Enter, Caps Lock, left Shift, right Shift and Space choices. Select the installed keycaps. The default choices are 2U Backspace, ANSI, full Caps, 2.25U left Shift, 2.75U right Shift and 6U Space. The drawing shows all four breakaway keys. Removing a tab leaves its position unused and does not renumber other keys.

| Tab | Row, column | Default |
| --- | --- | --- |
| MX67 | 4,0 | Left Ctrl |
| MX68 | 4,1 | Left GUI |
| MX75 | 4,13 | Right GUI |
| MX76 | 4,14 | Right Ctrl |

The bottom row uses 4,3 for Left Alt, 4,7 for Space and 4,11 for Fn. Only the 6U option also uses 4,12 for Right Alt. The shared diode owners follow the schematic, including D46 for MX31/46, D33 for MX32/33 and D64 for MX63/64/65.

## Build

Expose this source directory as `keyboards/myfi/happybite` in the QMK userspace. The tested QMK revision is `6729379041`.

```sh
qmk compile -kb myfi/happybite -km default
qmk compile -kb myfi/happybite -km via
```

Use the local build artifact `myfi_happybite_<keymap>.bin` for the selected keymap.

PF1 is ROW4, so HSE stays off. USB uses HSI48 synchronized to USB frames. PA13 and PA14 are unused and stay available for SWD debugging. Physical switch operation, LED brightness, USB enumeration, bootloader entry and VIA persistence still need a hardware test.
