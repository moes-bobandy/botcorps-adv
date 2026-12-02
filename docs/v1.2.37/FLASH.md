# BOTcorps CYD v1.2.37 FLASH.md (branch backup/cyd-v1.2.37-2026-12-02, code commit 7041f9a, base f60faae / v1.2.36 8808318)

Env built: cyd_livescan. Build id "v1019z 7041f9a". Sim-only gates from the source branch, NOT yet tested on the CYD.

| file | bytes | sha256 |
|---|---|---|
| BOTcorps-CYD-v1.2.37-full.bin (merged, write at 0x0) | 1,891,200 | dd23735b2c56e402809b05451e21599eb744724aadf3613c1b66dcecd371da7d |
| BOTcorps-CYD-v1.2.37.bin (app-only, Launcher / 0x10000) | 1,825,664 | bab27fd09a48b449d1437c64fd6bff5e8663640ddc120cd0a5f66e51b850fcf1 |

Launcher slot reference 2,741,824 B: app bin 1,825,664 B, headroom 916,160 B (33.4 % free). FITS.
The slice at 0x10000 of the full bin equals the app bin.

Memory (pio size): IRAM 126,811 B (96.75 %, 4,261 B free of 131,072); DRAM 119,628 B (96.03 %, 4,952 B free of 124,580); Flash image 1,825,159 B used of 3,145,728 (58.0 %).

Flash (esptool v4 underscore syntax; the full bin replaces Launcher on that board; no erase). CYD last seen on COM13 (CH340), MAC 8c:94:df:4e:b8:c8:

    esptool --chip esp32 --port COM13 --baud 460800 write_flash --flash_mode dio --flash_freq 40m --flash_size 4MB 0x0 BOTcorps-CYD-v1.2.37-full.bin

Wait for "Hash of data verified." NEVER flash the app-only bin at 0x10000.

Honest note on the Dojo look: MO_DOJO_TOWER_LOOK defaults to 1 in src/live/lv_morpheus_v13.h and is not overridden in platformio.ini, so the no-wood colored-tower look IS in this bin (plus the behavior fixes). It was not added in this release commit; it was already on backup/cyd-mogotchi-feed-2026-12-02 @ f60faae via d159453.
