# BOTpheus Dojo tower list (mock only, not in any bin)

2026-11-30. Built from firmware `0bbddcc` (`fw/cyd-v1.2.33-2026-11-29`).
Mobandy (10:00 AM ET): make the Dojo tower work like the Gibson scan tower —
a vertical list of the real scanned devices that you cycle with the same L/R
controls. Folders, pillar look, emblem, rain, shell, banner and pad stay as they are.

## What it is

When a Dojo pillar is close-up (after the push), the unreadable scrolling
`FILES` window on that pillar's front face is replaced by a clone of the
locked Gibson tower-forward typist list (`lv_rd_list_draw` / `lv_rd_list_fmt`
in `lv_term_ps.h`, v1.2.31):

- Header `T NN/MM` (shortened from Gibson `TOWER NN/MM` so the count fits
  the ~35 px face; same typist).
- Each row is a real find from `lv_f` (host canned EX.DATA in the sim):
  `>NN name` + `RSSI WIFI|BLE`. Hidden SSIDs use `<hidden>`; unnamed BLE
  uses the MAC (`lv_label`).
- G2 typist (theme-accent palette via `lv_tps2_init_pal`), reverse-video
  highlight, block cursor, scroll to keep the cursor in view.
- L/R on the Dojo pad (same hits as Gibson `lv_rd_pad_go`) wrap the
  highlight (`list-down` / `list-up`); the towers do not change.

Compile flag: `-DLV_MOCK_BOTPHEUS_LIST=1` (default 0). Mock only.

## Renders

- `dojo_tower_list@1x.png` / `@3x.png` — settled close-up, row 01 selected
- `dojo_tower_list@3x.mp4` — typist + 8× right + 2× left cycle, 266 frames,
  720×960 nearest-neighbor, h264 yuv420p

## Gate

See `GATE.txt`. Idle and push frames are 0 px vs `0bbddcc`. After the list
is on, every changed pixel is inside the file-window list region
(x=10..57, y=120..247). Pillar edges, emblem, folders, search bar, rain,
shell, banner and pad are untouched.
