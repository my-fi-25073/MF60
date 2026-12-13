# MF60-Gondola firmware

[VIA · Gondola](via.json) · [myfi keymap](keymaps/myfi/keymap.c) · [Sensor settings](config.h)

Hold the center thumb key (`DRG_SCR`) to scroll with the trackball. The default sensitivity is 800 CPI.

## QMK

`qmk_firmware/keyboards/myfi/gondola/`

```sh
qmk compile -kb myfi/gondola -km myfi
```

`myfi` is the 54-key layout. The `default` folder contains a numpad example.
