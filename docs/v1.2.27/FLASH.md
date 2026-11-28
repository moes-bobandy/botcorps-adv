# BOTcorps-CYD v1.2.27

**Sim-only. Not tested on your CYD.** Not uploaded to SD, not flashed, not merged.

- env `cyd_livescan`, the same flags as v1.2.26.
- Source `fw/cyd-v1.2.27-2026-11-28` at `dc723cb` (v1.2.26 `9a3b3b8` + lossless flash packs). Build ID: `cyd-livescan v1.2.27 v1019z dc723cb`.
- Change: the glossary layers are now raw-deflate row chunks, and the TERMINALbot no-rain colours are palette runs. Pixels are 0 px vs v1.2.26 in sim, with no new RAM. Details, gates and skipped groups are in REPORT.md.

Images:
- `BOTcorps-CYD-v1.2.27.bin`: app-only Launcher /Firmware image (0x10000). 2,631,248 B (cap 2,741,824; 110,576 B spare; 85,088 B smaller than v1.2.26). sha256 `2639ae88f9d2fed4e3e8d4b4cca1e5367fa0c9fa369401a770ab8d1995ef8e55`
- `BOTcorps-CYD-v1.2.27-full.bin`: merged at 0x0. 2,696,784 B. sha256 `23c1c2ec08444b053f5e6cf52a7009a69f5ad11fcc9bc402900f193bebeaa54d`
  - esptool merge-bin: 0x1000 bootloader.bin, 0x8000 partitions.bin (huge_app.csv), 0xe000 boot_app0.bin, 0x10000 firmware.bin.
  - The slice at 0x10000 is byte-identical to the app-only bin.

RAM 37.9% (124,324 / 327,680, identical to v1.2.26). Flash 83.6% (2,630,743 / 3,145,728).

To flash later, only after Mobandy's go: put the app-only bin on SD /Firmware and install it from the Launcher. Whole chip (this overwrites the Launcher):

    esptool --chip esp32 --port COM5 --baud 460800 write-flash --flash-mode dio --flash-freq 40m --flash-size 4MB 0x0 BOTcorps-CYD-v1.2.27-full.bin
