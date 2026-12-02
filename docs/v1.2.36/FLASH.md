# BOTcorps CYD v1.2.36 FLASH.md (branch backup/cyd-v1.2.36-dojo-2026-12-02, code commit fcbf2f2, base v1.2.35 d37a1bc)

Env built: cyd_livescan. Build id "v1019z fcbf2f2". Sim-only gates, NOT yet tested on the CYD.

| file | bytes | sha256 |
|---|---|---|
| BOTcorps-CYD-v1.2.36-full.bin (merged, write at 0x0) | 1,888,576 | c40cc888dfabe80d57c2ec982b6c7ff8e590c584bf504b72b64f21a1c85ac86e |
| BOTcorps-CYD-v1.2.36.bin (app-only, Launcher / 0x10000) | 1,823,040 | 8450f097156fc1b6541acd3ff719de138e11e1e22b359a629fdc2d86bbdb6586 |

Launcher slot reference 2,741,824 B: app bin 1,823,040 B, headroom 918,784 B (33.5 % free). FITS.
The slice at 0x10000 of the full bin equals the app bin.

Flash (esptool v4 underscore syntax; the full bin replaces Launcher on that board; no erase). CYD last seen on COM13 (CH340), MAC 8c:94:df:4e:b8:c8:

    esptool --chip esp32 --port COM13 --baud 460800 write_flash --flash_mode dio --flash_freq 40m --flash_size 4MB 0x0 BOTcorps-CYD-v1.2.36-full.bin

Wait for "Hash of data verified." NEVER flash the app-only bin at 0x10000.
