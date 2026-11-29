# MOCK ONLY - RADARbot (2026-11-29). Not in any bin, not on the SD, not flashed. No radio code.

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-radarbot, branch backup/cyd-radarbot-mock-2026-11-28 (never merge to fw/*).
Real C++ renderer. -DLV_MOCK_RADARBOT=1 (default 0 = byte-identical to v1.2.31).

Main page: flat Blaze Pink #FF1F8E face, purple code rain, typed "> RADARbot" panel.
Subscreen: mode chips RADAR/FIND/LIST/TRACK in the lower panel (LOGbot-style). The centre square
(65,88)-(174,197) never moves or resizes. Sweep beam, range rings and blips follow the live Color UI
accent (lv_theme_at), including multi-colour themes (PRISM). Purple rain stays. The top banner and the
back-arrow slot follow the same Color UI tint as the home pager (VAPOR / AMBER / ACID / PRISM proven).

Files: radarbot_modes@3x.mp4 (modes on VAPOR GRID, then the sweep on AMBER CRT, ACID GRID, PRISM),
radarbot_1_main@3x.png, radarbot_2_sweep@3x.png, radarbot_2_sweep_amber@3x.png,
radarbot_2_sweep_acid@3x.png, radarbot_2_sweep_prism@3x.png, radarbot_3_finder@3x.png,
radarbot_4_nearest@3x.png, radarbot_5_track@3x.png (+@1x), sim_script.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
