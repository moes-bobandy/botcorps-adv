# BOTcorps CYD v1.2.35 FLASH.md (branch backup/cyd-v1.2.35-neon-speed-2026-12-02, code commit d37a1bc, base v1.2.34 b060263)

NOT flashed. NOT uploaded to SD. NOT merged. Sim-only gates, NOT tested on the CYD. Flash only when Mobandy says so.
Env built: cyd_livescan (the v1.2.34 field env, same flags). Build id "v1019z d37a1bc".
This rebuild shrinks the neon halo pad 240x32 (7,680 B) to 240x24 (5,760 B). Neon look and the time-based speed fix are unchanged vs 187e5a8.

| file | bytes | sha256 |
|---|---|---|
| BOTcorps-CYD-v1.2.35-full.bin (merged, write at 0x0) | 1,898,112 | 9fbdc683301648e9e4e98cc06ef9aeea7198807f084db108847000fd15dc0080 |
| BOTcorps-CYD-v1.2.35.bin (app-only, Launcher / 0x10000) | 1,832,576 | 64043622f138f557b79f561c0be8b2b23aed3ce375e23e5cbbf7bf340d0af618 |

Launcher slot reference 2,741,824 B: app bin 1,832,576 B, headroom 909,248 B (33.2 % free, app = 66.8 % of slot). FITS.
The slice at 0x10000 of the full bin equals the app bin; its first 64 KiB are byte-identical to v1.2.34-full.

Flash (full bin replaces Launcher on that board; no erase). Confirm the COM port first (last seen COM13 CH340, MAC 8c:94:df:4e:b8:c8; has also been COM5):

    esptool --chip esp32 --port COMx --baud 460800 write-flash --flash-mode dio --flash-freq 40m --flash-size 4MB 0x0 BOTcorps-CYD-v1.2.35-full.bin

Launcher/SD route: copy BOTcorps-CYD-v1.2.35.bin (app-only) to the SD only after Mobandy asks.
