# BOTcorps CYD v1.2.31 (branch fw/cyd-v1.2.31-2026-11-28, code commit bcd9c72, base v1.2.30 = 0389859)

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged (BOTcorps PC offline; upload script is prepared, not run).
Mobandy 4:41 PM ET 2026-11-28: "Build v1.2.31 with the pin-strip scroll and the mix scan screen".

## What changed (src, 6 files)
1. Pin-strip scroll (lv_pager.h, port of backup/cyd-pin-scroll-mock-2026-11-28 @ 9170160, pin art = pre-arrow 9f01f0a)
   - Arrow chips no longer painted. LEFT pin strip = cycle left, RIGHT pin strip = cycle right (route names pager-pin-left / pager-pin-right).
   - Zones (x,y,w,h @240x320): L (0,32,32,38) (0,70,53,150) (0,220,45,85); R (208,32,32,38) (188,70,52,150) (197,220,43,85). Each stops 1 px short of the coil / face / panel.
   - Optional press glow NOT included (lv_pg_pin_press_row removed; lv_pg_pills_row paints nothing).
2. Mix scan screen (lv_term_ps.h, lv_radar.h, lv_radar_pad.h, port of /workspace/cyd-mock-1230 MIX, mock mp4 sha 479a37d7...)
   - Tower-forward face = G2 TERMINALbot typed list of the current towers (lv_rd_list_draw: lv_tps2 typist, var-6 pace, LEAD/MID/CUR), reverse-video highlight row.
   - D-pad L/R with a tower open (lock + folder open) moves the highlight only (lv_radar_pad.h); the towers, RSSI and camera are untouched.
   - HUNT folder: locked 14-band thermometer meter A (lv_rd_fold_meter) with the dBm number after it.
   - Hunt bar removed from the banner: lv_hunt_bar_on() = false, the normal ticker keeps scrolling (lv_hunt_bar stays compiled, unused).
   - Not touched: tower tables, RSSI, camera, fly-in, charge lock in lv_radar.h.
3. Version v1.2.31 (LV_VERSION, G2 on-glass strings x3, BOOT log line).
Mock-only labels dropped from the firmware: banner "MOCK MIX EX.DATA", folder tab "HUNT MTR-A" (now "HUNT"), list header "LIST-B TOWER" (now "TOWER nn/nn"), "DBM" after the number in the meter (as in the mock).

## Bins (/workspace/out/fw-bigbot-1117/v1.2.31/, v1.2.30 files untouched)
- BOTcorps-CYD-v1.2.31.bin (app-only, 0x10000): 1,776,368 B, sha256 4ca920738733584375008af25b773e09a50ed65958d21543740dc1ac56fa0435
  limit 2,741,824 B -> 965,456 B headroom. PASS (v1.2.30 was 1,776,192 B).
- BOTcorps-CYD-v1.2.31-FULL.bin (merged, write at 0x0): 1,841,904 B, sha256 e5a9150f9ab2a2d203b852daa040a8819ebad18d8b5ce67c0db739fb4c427ba8
  first 64 KiB (bootloader/partitions/boot_app0) byte-identical to v1.2.30 FULL; slice at 0x10000 == app bin.
- Build id "cyd-livescan v1.2.31 v1019z bcd9c72"; RAM 113,580 B (v1.2.29/30: 113,564 B), flash 1,775,871 B. pio log gate/pio_build_bcd9c72.log.

## Sim proof (host sim = the firmware's lv_core.h, FAKE radio / canned EX.DATA nodes). Sim-only, not a board pass.
- MIX vs delivered mock: the mock tree re-run here reproduces the delivered mock frames byte for byte. Firmware vs mock label-normalised (3 text strings above made equal): 523 frames (19 dumps: open, hunting, 13 R steps, 3 L steps, end), 0 px diff (gate/mix_fw_vs_labelnormalized_mock.txt).
  Firmware vs the delivered mock as-is: differs only in the "MOCK ... EX.DATA" banner label (90,27)-(152,31), the list header text (19,44)-(134,53), and typing-phase pixels of the rows below it (the header is 7 chars shorter, so the typist clock shifts), plus the folder tab text (gate/mix_fw_vs_delivered_mock.txt).
- PIN SCROLL vs pin-scroll mock: 17 dumps (5 pages, taps in all 6 zones, last/first pin, bounce, face/coil/panel not scrolling), 0 px, same route log (gate/pin_fw_vs_pinscroll_mock.txt, gate/pinF.log). Taps: (31,50) L, (52,100) L, (40,230) L, (2,304) L, (230,50) R, (230,150) R, (230,280) R, (237,33) R; (32,50) = pager-coil, (53,100) = controlbot-theme, (45,230) = cb-scan (not scroll).
  Pager pages vs v1.2.30 (static dumps): only inside the old chip boxes (5,32)-(28,67) / (211,32)-(234,67), 1,381 px (page 0: 686 px, right chip only).
- ALL-THEMES gate (29 themes x pages, LOGbot sub, CTL, radar, Dojo, DL, G2 = 377 files, 3,248 frames) vs v1.2.30: 1,923,157 diff px; 1,922,392 inside the retired chip boxes or the 3-px version digits at (166,150)-(168,153); the other 765 px are all in the LOGbot health strip (host SD free GB, y47-53), not firmware. (gate/allthemes_v1230_vs_v1231.txt)
- RADAR deterministic script (12 recs, 700 frames) vs v1.2.30: arrive, idle, release, theme-20 fold = 0 px. Other frames differ only in: the tower-forward face (17,47)-(124,246), the HUNT folder meter row (125,81)-(192,91), the banner while hunting (hunt bar gone), and the bottom panel selected-tower row (10,253)-(200,257) after pad-L (L now moves the highlight, not the tower). Nothing else (gate/radar_pix_v1230_vs_v1231.txt).
- Device-timeline model (dev_model, K=66, 3 runs each) v1.2.30 -> v1.2.31: arrive 26.6 -> 25.7 ms med; fold open 32.8-34.6 -> 31.5-33.0; foldA 31.9-35.1 -> 33.5-36.8 (+1.6 ms med, same noise band). No regression beyond noise. (gate/frametimes_devmodel_raw.txt)

## Not verified (needs the CYD)
Real SPI timing of the typed list, touch feel of the new pin zones with a real XPT2046, the real tower list ordering/length (sim uses 20 canned nodes), and that real-radio data fits the 11-row window the same way.

## Flash directions (do NOT run without Mobandy's word)
Option A (preferred, Launcher): upload the app-only bin to the SD /Firmware via the work UI: `powershell -File webui-v1231-upload.ps1` on the BOTcorps PC (http://10.0.4.138). It checks size + sha256 via read-back. Not run.
Option B (USB, CYD on COM5, ESP32-D0WD-V3 MAC 8c:94:df:4e:b8:c8): `esptool --chip esp32 --port COM5 --baud 921600 write-flash 0x0 BOTcorps-CYD-v1.2.31-FULL.bin` (esptool v5.2.0; `esptool.py write_flash` on older versions). App-only over an existing layout: `... write-flash 0x10000 BOTcorps-CYD-v1.2.31.bin`.
Verify after: esptool prints "Hash of data verified"; sha256 values above.
