# MOCK ONLY - MOGOTCHIbot pet page (2026-11-29). Not in any bin, not on the SD, not flashed. No radio code. Layout and EX.DATA labels only.

Base v1.2.31 (bcd9c72). Tree /workspace/cyd-mock-mogotchibot, branch backup/cyd-mogotchibot-mock-2026-11-29 (never merge to fw/*).
Real C++ renderer (sim_live). -DLV_MOCK_MOGOTCHIBOT=1 (default 0 = pixel-identical to v1.2.31).

This page takes the ATTACKbot pager slot (last, id 6; placement is not otherwise decided). When you land on it, the centre square (65,88)-(174,197) is the pet: one original square Gibson chip. The face fill is the live Color UI accent (lv_theme_at), never a hardcoded colour. Bezel, pins, and frame stay flat grey so the face glow reads. Eyes are simple square BOTcorps sockets (original, not Grok Bot, not Porkchop). Soft breathing face glow (variant C). Hunger and handshake meters sit in a recessed well on the package. Every figure is stamped EX.DATA.

Lower chip row (locked LOGbot chip rects): SCAN, STATS, HATCH, LOG.

States rendered: fed/happy, hungry, feeding-on-scan with a handshake just caught (SCAN lit, HS +1), dead/re-hatch (HATCH lit).

Files: mogotchibot_1_fed, mogotchibot_2_hungry, mogotchibot_3_feeding, mogotchibot_4_dead (@1x + @3x), sim_script.txt, GATE.txt, mock_patch.diff, SHA256SUMS.
