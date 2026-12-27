# MF60-HappyBite

Build the VIA firmware and load the [VIA v3 definition](via.json) for remapping. The default firmware uses the same initial keymap without VIA. The firmware targets STM32F072CBT6 with the STM32 DFU bootloader. USB VID 0x4D46 and PID 0x4842 encode MF and HB.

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

Use this firmware with PCB cc5685c5 and schematic b81ee0a3. The revised routing uses PC13 for COL3 and PB9, PB8, PB7 and PB6 for COL7 through COL10. Earlier firmware for PCB ce74ccfa uses different pins and will miss keys on this revision.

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

The two commands produce `myfi_happybite_default.bin` and `myfi_happybite_via.bin` in the QMK build output. Use the file matching the desired keymap. The binaries are local build artifacts.

PF0/PF1 are columns, so HSE stays off. USB uses HSI48 synchronized to USB frames. PA14 is ROW0 and shares the SWCLK function during debug. The two LEDs use PA6 (Esc) and PB0 (Caps). Physical switch operation, LED brightness, USB enumeration, bootloader entry and VIA persistence still need a hardware test.
