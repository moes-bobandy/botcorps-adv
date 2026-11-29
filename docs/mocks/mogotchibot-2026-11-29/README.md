# MOCK ONLY - MOGOTCHIbot pet page (2026-11-29). Not in any bin, not on the SD, not flashed. No radio code. Layout and EX.DATA labels only.

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-mogotchibot, branch backup/cyd-mogotchibot-mock-2026-11-29 (never merge to fw/*).
Real C++ renderer (sim_live). -DLV_MOCK_MOGOTCHIBOT=1 (default 0 = pixel-identical to v1.2.31).

The pet is the locked home-board bot in its locked spot: the same 110x110 chip-plate art (blob 2, face window (65,88)-(174,197)). No new face was drawn. Come-to-life effects are layered on that art: live Color UI accent breathing glow, blinks and Wi-Fi-driven expression in the art's own square sockets (sad droop when there is no scan to eat, open/energized when Wi-Fi/HS is coming in), black code rain (same skip=1 recipe as TERMINALbot / GIBSONbot), and HUN / HS meters on the lower plate.

Banner uses the locked ticker rect {1,1,238,23} and the original diagonal stripe border (lv_cb_tint_colors, same treatment as the stock HOME ticker). Dialogue is a centered 5x7-x2 scoreboard line (the house GLCD font, not a foreign arcade face) that scan-grid materializes in place and does not scroll. Phrases: FED UP, NEED SCAN, CAUGHT HS, RE-HATCH ME. EX.DATA is stamped on the banner (3x5), the typist, and the plate.

Lower chip row (locked LOGbot chip rects): SCAN, STATS, HATCH, LOG.

Files: mogotchibot_1_fed, mogotchibot_2_hungry, mogotchibot_3_feeding, mogotchibot_4_dead (@1x + @3x), mogotchibot_walkthrough@3x.mp4, sim_script.txt, sim_video.txt, GATE.txt, SHA256SUMS.
