# PLASMAadv rev0.3 - key map boxes fit their labels (MOCK ONLY)

Base: rev0.2 (4e9f327). Mobandy correction: on frame 12 the key labels ENTER / SPACE spilled onto their key box borders.
Change ONLY that: keycap width = label width + 4 (1 px border + 1 px pad each side), never below the rev0.2 width of 30.
ENTER / SPACE boxes grow 30 -> 33 px to the right (x 116..148); the description text stays at x 150 (1 px gap). ESC already had side padding.
Frames 1-11 are byte-identical to rev0.2 (diff_vs_rev0.2.txt).
Known: vertically the 5x7 label glyphs sit directly against the top and bottom inner edges of the 9 px boxes (0 px vertical pad). Adding 1 px vertical pad needs 11 px boxes; 8 rows do not fit the legend area without moving rows.
