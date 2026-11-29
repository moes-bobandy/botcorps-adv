# MOCK ONLY - RADARbot modes (2026-11-28). Not in any bin, not on the SD, not flashed. No radio code.

RADARbot = passive, receive-only signal-strength monitor. Every blip / dBm / distance / list row is generated sample art (EX.DATA).

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-radarbot, branch backup/cyd-radarbot-mock-2026-11-28 (never merge to fw/*).
Real C++ renderer (tools/livescan/sim_live.cpp). Flags = env:cyd_livescan sim flags + -DLV_MOCK_RADARBOT=1 (default 0 = byte-identical to v1.2.31).

Main page: locked board + standard typed panel ("> RADARbot ..."), chip face = house chip-plate art (eye sockets kept) painted ONE flat Blaze Pink #FF1F8E (no shading/gradient/shine), purple code rain (lv_pg_rain_row pattern) over it. Bezel/pins/ring stay grey.

Subscreen (tap the chip; banner back arrow returns, same as LOGbot):
- The centre square (65,88)-(174,197) never moves or resizes. It shows the selected mode, with purple rain behind it.
- The lower typed home description is replaced by LOGbot-style control chips (RADAR / FIND / LIST / TRACK) plus a short per-mode status line and an EX.DATA tag. Tapping a chip switches the mode; only the square content (and the lit chip / status) changes.

Modes:
- RADAR: live sweep, range rings, drifting blips, dBm / distance readout
- FIND: 14-band hot/cold thermometer, walk-toward-a-device meter (SAMPLE approach/recede), CLOSER/FARTHER
- LIST: nearest-device list ranked by RSSI, reverse-video highlight on the strongest (tap a row to set the TRACK lock)
- TRACK: one locked BLE tag (default JBL-FLIP), live dBm, sparkline, pulsing lock pip

Page placement: 7th (last) pager page — placement is NOT decided. Pager pips / pin-scroll are off on the sub, as on the LOGbot sub.

Files: radarbot_modes@3x.mp4 (main board, enter sub, cycle RADAR -> FIND -> LIST -> TRACK from the lower chips), radarbot_1_main@3x.png, radarbot_2_sweep@3x.png, radarbot_3_finder@3x.png, radarbot_4_nearest@3x.png, radarbot_5_track@3x.png (+@1x), sim_script.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
