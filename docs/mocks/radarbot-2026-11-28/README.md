# MOCK ONLY - RADARbot (2026-11-28). Not in any bin, not on the SD, not flashed. No radio code.
RADARbot = passive, receive-only signal-strength monitor. This is screen artwork: every blip / dBm / distance is generated sample art.
Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-radarbot, branch backup/cyd-radarbot-mock-2026-11-28 (never merge to fw/*).
Real C++ renderer (tools/livescan/sim_live.cpp). Flags = env:cyd_livescan sim flags + -DLV_MOCK_RADARBOT=1 (default 0 = byte-identical to v1.2.31).
Main page: locked board + standard typed panel ("> RADARbot ..."), chip face = the house chip-plate art (eye sockets kept) painted ONE flat Blaze Pink #FF1F8E (my pick of hex; no shading/gradient/shine), purple code rain (lv_pg_rain_row pattern) over it. Bezel/pins/ring stay grey.
Subscreen: tap the chip (banner back arrow returns, same as LOGbot sub). Identical to main EXCEPT the centre square (65,88)-(174,197): purple rain behind, 3 range rings, crosshair, sweep + fading trail, 8 drifting blips (bright when swept, ping ring), pixel-font dBm/distance/DEV readout.
Page placement: 7th (last) pager page - placement NOT decided. Pager pips/pin-scroll are off on the sub, as on the LOGbot sub.
Files: radarbot_main_to_radar-sub@3x.mp4, radarbot_1_main@3x.png, radarbot_2_radar-sub@3x.png (+@1x), sim_script.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
