# MF65-EAVA firmware

Use this target for boards with ROW0 on PB3, ROW1 on PA10, COL0 on PA9, COL11 on PA4, COL12 on PB8 and the trackball CS on PC13. PA13 and PA14 are reserved for SWD.

[VIA · MF65-EAVA](via.json) · [Default keymap](keymaps/default/keymap.c) · [Sensor settings](config.h)

In the three-key cluster to the right of the spacebar, hold the middle key (`DRG_SCR`) to scroll. The 1.5u + 1.5u option in VIA omits that key.

## QMK

`qmk_firmware/keyboards/myfi/mf65_eava/`

```sh
qmk compile -kb myfi/mf65_eava -km default
```
