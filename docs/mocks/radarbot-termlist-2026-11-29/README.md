# RADARbot terminal ping list (MOCK ONLY, 2026-11-29)

This is a mock only. No bin was built, nothing is on the SD, nothing was flashed and nothing was merged. The build is ON HOLD.
Branch backup/cyd-radarbot-fix-2026-11-29, on top of 06f556a (the bigger, brighter pings over the rain).
Requests from Mobandy, 2026-11-29 (ET):
- 3:29 PM: "The bottom should be a terminal style list of the pings and the selected one glows green on the screen. And that's it."
- 3:31 PM: the RIGHT pin strip cycles the list. Tap its top half to go up and its bottom half to go down. The left strip stays Back.
- 3:31 PM: a trend arrow goes on the green selected row only, just after its dBm. Up means stronger and down means weaker. It compares the last two scans of that same device (by MAC/BSSID). The Wi-Fi and BLE halves of a scan never reset it. There is no arrow when the signal didn't change or there is no history yet.

## What changed
- Removed: the FIND, LIST and TRACK mode screens, their 4 chips, the status line, the EX.DATA tag (sample build only), the FIND trend and the TRACK sparkline code.
- Bottom panel (same plate, x 45..196, y 220..290): a terminal list with one row per ping on the radar, up to 8, strongest first. It uses the same pings and data as the radar.
  - Row format: `  W NAME.......   -52`. W = WIFI, B = BLE, the name is up to 11 characters, and the dBm is right-aligned.
  - Font: the CYD-17 terminal font and style (lv_c17_char 5x7, 6 px advance, x 52, BODY ink with T1 bloom, CRT odd-scanline dim).
  - Selected row: `> ` + terminal green #00FF41 (the green the pager already uses for TERMINALbot's rain), with the up or down arrow at the end when there is a trend.
  - No pings yet: one line, `> SCANNING...` / `> NO SIGNAL` / `> SCAN FAILED`.
- Tapping a row selects that ping. Tapping the selected row again clears the selection.
- RIGHT pin strip: it uses the same 3 hit zones and the same 280 ms guard as the pager pin-strip scroll. There is no glow and no new button.
  - The top half (y < 168) moves the selection up a row and the bottom half moves it down. It wraps around.
  - With nothing selected, down picks the top row and up picks the bottom row.
- The LEFT pin strip is still Back.
- The selected ping glows terminal green on the radar: green core lifted toward white, a green ring, and a soft green glow out to 4 px. It stays the same size, at full strength, and doesn't fade with age.
- The selection is held by MAC/BSSID (firmware path), so it survives re-sorts and new scans. If the device drops out of the top 8, nothing is highlighted, and the selection comes back when the device does. Opening the sub-screen starts with nothing selected.
- Trend (firmware path):
  - When a new result set of the selected device's own kind lands (lv_wifi_seq, or lv_scan_seq - lv_wifi_seq for BLE), its last reading moves to "previous" and the new one becomes "current".
  - The arrow shows current vs previous. When the device is picked, its current reading counts as 1 scan of history, so the arrow appears after the next scan of that kind.
- Unchanged: the radar, rain, pings, sweep, rings, bracket, the -dBm and M readouts, the banner, PCB shell, pins, pin-strip Back, the RADARbot main page and every other screen.

## Choices I made (not spelled out in the requests)
- Row pitch is 8 px. The typed panels use 10 px, but 8 rows only fit the 71 px plate at 8 px.
- The name is cut to 11 characters, which leaves room for the arrow column.
- Tapping the selected row again clears the selection, so "nothing selected" can be reached again.
- Each row is drawn settled. There is no typing animation (no extra effect added).
- Sample build only: the stand-in for "previous scan" is the dBm one sweep (2.6 s) earlier, because sample art has no scans.

## Files (@3x portrait 720x960, one screen each, exact 3x of the 240x320 sim frame, VAPOR GRID)
01 nothing selected, 02 a selected row with the green ping and up arrow, 03 right pin bottom half (moved down a row, down arrow), 04 right pin top half (moved up a row).
These 4 use sample data (LV_RS_SAMPLE 1, the locked mock's blips).
05 is the firmware real-scan code path (LV_RS_SAMPLE 0) fed by the sim's FAKE radio:
- Flock-A7F21 was selected at -61.
- `sig 2 -55` then made the next Wi-Fi scan report -55, so the row moved up and shows the up arrow.
- The frame is taken after the BLE half of that scan had already landed (t=35.9 s; dump at 38.1 s), and the arrow is still there.

## Gates (host sim, real C++ renderer). SIM ONLY, not a board pass.
- gate_fw_35themes_vs_06f556a.txt (fw flags, 35 themes x 18 screens):
  - Every non-RADARbot screen is 0 px, except logsub.
  - RADARbot main page is 0 px.
  - The RADARbot radar frame (nothing selected) differs ONLY inside the bottom panel: 0 px outside it.
  - rsfind / rslist / rstrack no longer exist. The gate's chip taps now land on list rows, so those frames are expected to differ.
- logsub is not from this change: gate_logsub_noise.txt shows 06f556a vs 06f556a differs in the same SD-free digit box (53..63, 47..53), from the host disk statvfs.
- gate_stills_vs_06f556a.txt: each still vs 06f556a running the same script (in the old build the row and pin taps land on nothing):
  - nothing selected: 0 px outside the bottom panel;
  - selected: outside the panel only a <= 19x20 px box around the green ping.
