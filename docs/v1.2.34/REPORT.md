# BOTcorps CYD v1.2.34 (branch fw/cyd-v1.2.34-2026-11-30, code commit b060263, base v1.2.33 = 0bbddcc)

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged.
Mobandy 2026-11-30 1:40-1:52 PM ET authorized this build: lock SONARbot D, include the MOGOTCHIbot field fix, and keep the v1.2.33 whole-page swipe while fixing the stale readout.

## What is in this bin
1. SONARbot D (LOCKED, new folder LOCKED/ui_sonarbot; no existing lock folder was edited).
   - Full square grid, no static radar circles, B expanding sonar pulse, name SONARbot.
   - Typist prompt (PING LIST / RADAR STYLE) cloned from MOGOTCHIbot F. PING LIST opens the ping termlist. On D, RADAR STYLE stays on the locked look.
   - `-DLV_MOCK_RADAR_CLEAR=1` in cyd_livescan. Default ui=3 (D). LV_RS_SAMPLE stays 0 (real / canned radio, no EX.DATA in the bin).
2. MOGOTCHIbot field fix (from backup/cyd-mogo-fieldfix-2026-11-30 @ 8ed68f6).
   - Device path: after the first "FED UP" cycle the banner alternates `HUN n`; after SCAN it shows `ATE n` or `NO APS` for one cycle.
   - Mid-frame touch sampling while `lv_mg_active()`.
   - 8 px tap pad outside the typist plate (`lv_mg_row_at_pad`). Draw rects untouched.
3. Home swipe: the v1.2.33 whole-page slide is kept. The typist dual-slot / `lv_c17_bind` / `lv_c17_slide_end` stale-readout fix is ported from backup/cyd-pager-slide-c17-dual-2026-11-30 @ 0993baa. The face-and-plate-only slide is NOT in this bin.
Version string v1.2.34 (LV_VERSION, G2 lines, BOOT log). Build id "v1019z b060263".

Everything else is pixel-identical to v1.2.33 outside the changed spots (see gates).

## Bins (/workspace/out/fw-bigbot-1117/v1.2.34/)
- BOTcorps-CYD-v1.2.34.bin (app-only, Launcher / 0x10000): 1,832,032 B, sha256 1e8a47a2af8427ac989158e26fdf0ad88828abde9daaf23848d21b13ce20b5ca
  - Slot reference 2,741,824 B (v1.2.19): margin 909,792 B. PASS.
  - v1.2.33 was 1,826,720 B, so this is +5,312 B.
- BOTcorps-CYD-v1.2.34-full.bin (merged, write at 0x0): 1,897,568 B, sha256 cb0cbfe141b25be239e23085b701c02f2ed2e15864e16ca793fd9716c907fe68
  - pio firmware.factory.bin: 0x1000 bootloader, 0x8000 partitions, 0xe000 boot_app0, 0x10000 app.
  - The slice at 0x10000 equals the app bin. The first 64 KiB are byte-identical to v1.2.33-full.
- RAM 114,244 B, flash 1,831,535 B, build id "v1019z b060263". Log: out/.../pio_b060263.log and this tree after the docs commit.
- Strings in the app bin: "cyd-livescan v1.2.34 v1019z b060263", "> SONARbot", "TAP TO WAKE".
- Flash (needs Mobandy's separate word; do not flash until he says so):
  esptool --chip esp32 --port COMx --baud 460800 write-flash --flash-mode dio --flash-freq 40m --flash-size 4MB 0x0 BOTcorps-CYD-v1.2.34-full.bin
  The CYD on BOTcorps last enumerated as COM13 (CH340, MAC 8c:94:df:4e:b8:c8); it has also been COM5. Confirm the port before flashing. No erase. Full bin at 0x0 replaces Launcher on that board.

## Gates (host sim, the firmware's own lv_core.h, FAKE radio). Sim-only, not a board pass.
See docs/v1.2.34/gate/gate_summary.txt.
- SONARbot D vs locked mocks (SAMPLE=1): D_home, D_after_radar, D_prompt all 0 px. Looked at all three @3x, plus firmware-path (SAMPLE=0) fw_sonar_home / fw_sonar_radar / fw_sonar_prompt / fw_sonar_list.
- 35-theme vs v1.2.33: dl, dlplay, g2, gib, gibdeck, mo, p0-p5 = 0 px (34 themes). logsub diffs only in the SD/heap digit box (host statvfs noise). rsmain typist name 72 px (SONARbot). Radar subscreens differ as designed (D look + prompt).
- MOGOTCHIbot S still and S after Back: 0 px vs v1.2.33 (34 themes). Device-path tour: wake, pin step, SCAN / pad / STATS taps, Back, banner HUN 60 and ATE 9. Looked at mogo_still, tour_awake_fed, tour_sel_scan, tour_after_scan_done, tour_back.
- Swipe vs v1.2.33: outside typist 0 px on all 15 frames (whole-page slide kept). Mid-slide typist diffs are the stale-readout fix. Landed sw_rads typist is SONARbot (looked at).
- tools/logsave/run.sh: PASS (0 fail).

## Not verified (needs the CYD)
- Mid-frame taps on the real glass, the HUN n / ATE n lines, and that a row or right-pin tap sticks a `>` on SCAN/STATS/HATCH/LOG.
- SONARbot pulse, prompt, and ping list on the real panel with live RSSI.
- Typist readout during a real finger swipe.
- SAVE on the real SD card.
