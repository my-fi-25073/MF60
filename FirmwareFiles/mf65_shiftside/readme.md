# MF65-ShiftSide

Use this target for boards where U2 pins PB6 to PB9 connect to COL10 to COL7.

STM32F072CBT6 · STM32 DFU · COL2ROW · MyFi USB `0x4D46:0x5353`

## Keys and LEDs

- Hold Fn at the lower right (row 4, column 13) and press the number row for F1 through F12. Fn + WASD and Fn + HJKL are arrow keys.
- The default keymap and the initial VIA keymap are the same. All three split spacebar inputs are Space. ISO Enter and the two horizontal Enter keys share row 2, column 14. In the right Shift options, row 3, columns 13 and 14 both start as Shift.
- LED1 lights when a layer other than the base layer is active. The two LED3 positions share the Caps Lock output. On the right, LED2, LED4, LED5, LED6 and LED7 show Num Lock, Scroll Lock, Ctrl, Alt and GUI, in that order. The lock state sent by the host can differ between operating systems.
- Press Fn and the physical T key (row 1, column 6) together to light LED1 through LED7 in sequence at 0.4 s intervals. This combination uses the physical position even if T is reassigned in VIA.
- The LEDs turn off during suspend. When four or more are on, three groups are driven in turn so that at most three outputs are on at once. Each LED is driven from the anode through a 220 Ω series resistor.

## Build

Place this folder in `keyboards/myfi/mf65_shiftside/` in QMK Userspace.

```sh
qmk compile -kb myfi/mf65_shiftside -km default
qmk compile -kb myfi/mf65_shiftside -km via
```

For VIA, use `myfi_mf65_shiftside_via.bin` with the `via.json` in this folder. Select the layout that matches the assembled board from the seven ShiftSide option groups. The default keymap binary is `myfi_mf65_shiftside_default.bin`.

ROW0 connects to PB13, and COL3, COL4 and COL5 connect to PA8, PC13 and PC14. PA13 and PA14 are unconnected in the schematic and are not used by the matrix. PC15 is the COL15 input. Check key input, LEDs, wake from suspend and VIA storage on the physical board.
