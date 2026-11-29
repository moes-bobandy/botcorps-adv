# MOCK ONLY - ATTACKbot self-audit layout (2026-11-29). Not in any bin, not on the SD, not flashed. No radio code. Layout and EX.DATA labels only.

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-attackbot, branch backup/cyd-attackbot-mock-2026-11-29 (never merge to fw/*).
Real C++ renderer (sim_live). -DLV_MOCK_ATTACKBOT=1 (default 0 = pixel-identical to v1.2.31).

Subscreen (tap the stock chip-plate on the placeholder ATTACKbot page): RADARbot chrome (board shell, theme-tinted banner + Stripe-Slot back, lower-panel chips like LOGbot). The centre square (65,88)-(174,197) never moves.

Upper panel: a scrollable EX.DATA network list. Each row shows a name, an ID string, CH, signal bars, and a client count. One row is highlighted as selected. Tapping a line selects it.

Lower chip row (locked LOGbot/RADARbot chip rects, D-grey frame / theme-ink when selected): SCAN, TEST-A, TEST-B, LOG. Chip labels are 3x5 so TEST-A / TEST-B fit the locked 34 px width (5x7 at 6 px advance overflows by 1 px).

TEST-A / TEST-B open a confirmation overlay plate reading AUTHORIZED NETWORK ONLY with YES / NO buttons (45x40, inside the square). YES opens a labeled progress bar; when the bar fills, SAVED > /SD lights up. Every figure is stamped EX.DATA.

Main-page face is the stock chip-plate (blob 2) with a placeholder name "> ATTACKbot" / "[name tbd]". Placement is last in the pager (not decided). No new bot face was invented.

Files: attackbot_1_network_list, attackbot_2_confirm, attackbot_3_progress, attackbot_4_saved (@1x + @3x), sim_script.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
