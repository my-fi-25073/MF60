# MF60-Gondola firmware

[VIA · Gondola](via.json) · [myfi keymap](keymaps/myfi/keymap.c) · [Sensor settings](config.h)

Hold the center thumb key (`DRG_SCR`) to scroll with the trackball. The default sensitivity is 800 CPI.

## QMK

`qmk_firmware/keyboards/myfi/gondola/`

```sh
qmk compile -kb myfi/gondola -km myfi
```

`myfi` is the 54-key layout.

## Gondola builds

Both builds use the same six-layer `myfi` keymap and PMW3360 settings.

| Firmware | VIA definition | Build option |
| --- | --- | --- |
| VIA | [Gondola](via.json) | `-e VIA_ENABLE=yes` |
| Standard | — | `-e VIA_ENABLE=no` |

Append the selected build option to the command above. Both builds produce `myfi_gondola_myfi.bin`. Rename the first output before building the second variant. For VIA, load the linked JSON in the Design tab. At startup the keyboard enables NKRO. You can toggle it until the next boot.

LED1 through LED6 correspond to layers 0 through 5. The highest active layer, including the default layer, lights one LED. Suspend turns all six off.
