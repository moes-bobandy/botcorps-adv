# MOCK ONLY - FLOCKdrone mashup (2026-11-29). Not in any bin, not on the SD, not flashed. No radio code. Passive detect only.

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-flockdrone, branch backup/cyd-flockdrone-mock-2026-11-29 (never merge to fw/*).
Real C++ renderer (sim_live). -DLV_MOCK_FLOCKDRONE=1 (default 0 = pixel-identical to v1.2.31).

Hunt subscreen (tap the stock chip-plate on the placeholder F/D page): RADARbot chrome (board shell, theme-tinted banner + Stripe-Slot back, lower-panel chips like LOGbot). The centre square (65,88)-(174,197) never moves. Duck-hunt sky: detections fly across and are auto-captured the moment they are visible. No crosshair, no tap-to-capture, no transmit / spoof / deauth / jam / control.

Sprites: firmware LV_IC_DRONE 16x16 at 2x nearest-neighbor; Flock cams use LV_IC_CCTV (the same camera art the firmware already maps FLOCK to), also 2x. All figures are EX.DATA.

Lower panel: list of captured devices, newest first (ALL / DRONE / FLOCK / LOG chips filter). Tapping a list line expands that device's info in the bottom panel; tapping the panel again collapses it. The hunt sky always stays on top. There is no upper info view.

Main-page face is the stock chip-plate (blob 2) with a placeholder name "> F/D bot" / "[name tbd]". Placement is last in the pager (not decided). No new bot face was invented.

Files: flockdrone_1_empty_sky, flockdrone_2_drone_flyby, flockdrone_3_flock_flyby, flockdrone_4_drone_info, flockdrone_5_flock_info (@1x + @3x), flockdrone_flyby@3x.mp4 (empty sky, then a drone flyby that auto-fills the list), sim_script.txt, sim_video.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
