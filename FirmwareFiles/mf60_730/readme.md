# MF60-730

**Build `default` or `via` for the current PCB.** Both use the [VIA v3 definition](via.json), the same initial keymap and STM32F072CBT6 with the STM32 DFU bootloader. USB VID 0x4D46 encodes MF. PID 0x6730 combines the 6 of MF60 with 730.

| Signal | GPIO, in order |
| --- | --- |
| ROW0 to ROW4 | PA15, PB12, PB6, PC15, PB7 |
| COL0 to COL8 | PB11, PB10, PB2, PB1, PB0, PA7, PA6, PA5, PA4 |
| COL9 to COL17 | PA3, PA2, PA1, PA0, PB14, PB13, PB5, PB4, PB3 |
| Esc LED, Caps LED | PF0, PF1 |

These pins match the current [KiCad design](../../KicadFiles/MF60-730/).

## Controls

Tap Caps Lock for Caps Lock, or hold it for Fn. With the 1.75U + 1U right Shift, the 1U key is also Fn.

| Hold Fn and press | Action |
| --- | --- |
| Esc | Grave |
| 1 through 0, minus, equals | F1 through F12 |
| Backspace | Delete |
| W / A / S / D | Up / Left / Down / Right |
| H / J / K / L | Left / Down / Up / Right |
| U / I / O / P | Home / Page Down / Page Up / End |
| M / comma / period | Mute / Volume down / Volume up |
| Right block 7 / 8 / 9 | Home / Up / Page Up |
| Right block 4 / 6 | Left / Right |
| Right block 1 / 2 / 3 | End / Down / Page Down |
| Right block 0 / period | Insert / Delete |
| Right block 5 | Num Lock |
| Left Alt | Left GUI, also available without the Win keys |
| B | Enter DFU |

The digits in the right block are keypad keys, so the host Num Lock state selects digits or navigation. There is no Num Lock LED.

For hardware DFU, hold Boot while pressing and releasing Reset, then release Boot. The Esc LED indicates a non-base layer. The Caps LED follows the host Caps Lock state. Both outputs are active high through 220 Ω series resistors.

## Layout

The [matrix KLE](../../OtherFiles/MF60-730/MF60-730-Placer.json) is 5 × 18, COL2ROW. Its 83 switch positions use 77 distinct addresses. Alternative footprints sharing the same address are mutually exclusive. Keymap arguments include all alternative-only addresses, so the physical size of the selected layout can be smaller.

VIA exposes Backspace, Caps Lock, right Shift and bottom row choices, which cover all [32 layouts](../../layouts/MF60-730/README.md). The default choices are 2U Backspace, 1.75U Caps, 2.75U right Shift and the 7U bottom row with Ctrl and Win on both sides.

With 1U + 1U Backspace, row 0, column 14 stays Backspace and row 1, column 14 stays `\` until they are reassigned. For the arrangement in the source KLE, set row 0, column 14 to Grave and row 1, column 14 to Backspace in VIA.

## Build

Expose this source directory as `keyboards/myfi/mf60_730` in the QMK userspace. The tested QMK revision is `6729379041`.

```sh
qmk compile -kb myfi/mf60_730 -km default
qmk compile -kb myfi/mf60_730 -km via
```

Use the local build artifact `myfi_mf60_730_<keymap>.bin` for the selected keymap.

PF0 and PF1 drive the LEDs, so HSE stays off. USB uses HSI48 synchronized to USB frames. PA13 and PA14 are unused and stay available for SWD debugging. Physical switch operation, LED brightness, USB enumeration, bootloader entry and VIA persistence still need a hardware test.
