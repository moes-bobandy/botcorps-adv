# BOTcorps CYD v1.2.33 (branch fw/cyd-v1.2.33-2026-11-29, code commit 0bbddcc, base v1.2.32 = ceae9db)

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged. Mobandy 2026-11-29 8:17 PM ET: "Yes, build it" (8-item list).

## What is in this bin
1. Split colour themes (6 two-colour splits, no white seam): already in ceae9db.
2. NV WHITE PHOSPHOR (theme 14 / CONTROLbot slot 3) removed. IR WHITE-HOT (17) is the only grey theme.
   - No theme index shifts, so every other saved theme keeps its number.
   - The CONTROLbot face-tap cycle skips slot 3 (NV GREEN BLOOM -> IR IRONBOW).
   - lv_set_theme_any / lv_begin map 14 -> 17. At boot a saved lktheme=14 is rewritten to 17 in NVS (lv_ui.cpp).
   - The slot-3 still data and the name string are still in flash (unreachable). Not repacked, to avoid touching the theme blob.
3. LOGbot SAVE fix (255eb6d -> c0f8733): bytes written are counted; the file is closed, then reopened to check the size.
4. RADARbot pings bigger and brighter, on top of the rain (06f556a -> 348bd19).
5. RADARbot terminal ping list + right pin strip + trend arrow (52b232e -> 9dcf6c9).
6. MOGOTCHIbot home page (S): stock home ticker banner, still pet at full brightness, terminal readout + TAP TO WAKE.
7. MOGOTCHIbot awake screen (F): tap the pet or its readout.
   - E's Tamagotchi banner (pop / slide / exit, 2.1 s loop) + A's termlist controls (SCAN / STATS / HATCH / LOG).
   - RIGHT pin strip steps the selection (top half up / bottom half down, wraps, 280 ms guard), like RADARbot.
   - Tap a row = select + run it (SCAN starts a real Wi-Fi scan; HATCH re-hatches a dead pet).
   - LEFT pin strip = Back to the still home. Coil swipe and page pins are off while awake.
   - The selection stays put (it is no longer cleared when a scan ends).
8. LOGbot home face lift (face rows only).
Version string v1.2.33 (LV_VERSION, G2 lines, BOOT log).

Firmware wiring: items 6-8 compile under the existing cyd_livescan flags (LV_MOCK_MOGOTCHIBOT=1, LV_CYD19_LOGBOT=1). LV_MG_SAMPLE stays 0.
The SIM_MOG_UI selector, A/B/C/D variant code and the in-banner "E" mark are removed.
Verified in the real build config by preprocessing lv_ui.cpp with the pio compile command. Found: the lv_mg_awake, lv_mg_banner_e, lv_mg_step, backbot-mogosub and LOGbot lift lines. Not found: SIM_MOG_UI, lv_mg_mark, lv_mg_ui.
Strings found in the app bin: "cyd-livescan v1.2.33", "TAP TO WAKE", "pager-mogotchibot-wake", "backbot-mogosub", "v1019z 0bbddcc".

## Bins (/workspace/out/fw-bigbot-1117/v1.2.33/)
- BOTcorps-CYD-v1.2.33.bin (app-only, Launcher / 0x10000): 1,826,720 B, sha256 a4c539f6cd15394f61a2e24839affc69d299e2e7ac84022187624885d1ef915a
  - Slot reference 2,741,824 B (v1.2.19): margin 915,104 B. PASS.
  - v1.2.32 was 1,789,616 B, so this is +37,104 B, mostly the split-theme stills from ceae9db.
- BOTcorps-CYD-v1.2.33-full.bin (merged, write at 0x0): 1,892,256 B, sha256 1592aaa7ee02605d42c7fe18d1ec20161ed64c4b8550d9a45ce1eb7f36bb738f
  - esptool merge_bin: 0x1000 bootloader, 0x8000 partitions, 0xe000 boot_app0, 0x10000 app. It is byte-identical to pio firmware.factory.bin.
  - The slice at 0x10000 equals the app bin. The first 64 KiB are byte-identical to v1.2.32-full.
- RAM 114,132 B, flash 1,826,211 B, build id "v1019z 0bbddcc". Log: gate/pio_0bbddcc.log.
- Flash: esptool --chip esp32 --port COM5 --baud 460800 write-flash --flash-mode dio --flash-freq 40m --flash-size 4MB 0x0 BOTcorps-CYD-v1.2.33-full.bin

## Gates (host sim, the firmware's own lv_core.h, FAKE radio). Sim-only, not a board pass.
- gate/gate_summary.txt, GATE A: 35-theme x 18-screen script, 630 dumps, fw flags, theme 14 excluded.
  - dl, dlplay, g2, gib, gibdeck, mo, p1..p5: 0 px vs ceae9db.
  - p0 (LOGbot home): diffs only inside the face window (65,88)-(174,197). That is the approved lift.
  - rsmain, rsradar, rsfind, rslist, rstrack: 0 px vs 52b232e.
  - logsub: 42 px in the SD-free digit box (62..66, 47..53). This is host statvfs noise: ceae9db vs a ceae9db rerun gives 474 px in the same box.
- RADARbot vs the delivered mocks: all 5 termlist stills are 0 px. The pings fw + lock-data scripts are 0 px vs 52b232e (8 clips, 525 frames).
- MOGOTCHIbot S (still home) vs 989b337 SIM_MOG_UI=S: 0 px on all 34 kept themes. The delivered S_still_home@1x.png is 0 px.
- MOGOTCHIbot F (awake) vs 989b337 SIM_MOG_UI=F (gate/gate_F_35themes.txt): on all 34 kept themes, 0 px outside the removed "E" mark (10 px at (4..6,17..21)).
  - Delivered F_ctrlA_bannerE@1x.png: 10 px, the E mark only.
  - F@3x.mp4 cycle: 84 frames, diffs only in the E-mark box.
- After a left-pin Back, the still home is 0 px vs mock S on the kept themes.
- LOGbot home vs the delivered LOGbot_home_after@1x.png: 0 px.
- Theme removal: a sim "theme 14" renders exactly theme 17 (0 bytes). Booting with SIM_THEME=14 is identical to booting with 17.
  The CONTROLbot cycle logs 13 -> 15 (IR IRONBOW); ceae9db logged 13 -> 14 (NV WHITE PHOSPHOR).
- Real-data tour (fw, LV_MG_SAMPLE 0), each tap result seen:
  - still -> tap face = pager-mogotchibot-wake
  - right pin = mogosub-pin-down / mogosub-pin-up
  - SCAN row = mg-scan, and a Wi-Fi scan runs
  - left pin = backbot-mogosub
  - then the right pin on the still home = pager-pin-right (page 7)
- Host test tools/logsave/run.sh: PASS (0 fail). ceae9db: FAIL 3. Output in gate/logsave_host_test.txt.

## Not verified (needs the CYD)
- Touch feel of the MOGOTCHIbot termlist rows (the 10 px rows have widened bands) and the pin steps.
- Real AP counts feeding the pet.
- SAVE on the real SD card.
- RADARbot real-RSSI trend.
- The NVS 14 -> 17 rewrite on real flash (the boot path is not in the sim).
