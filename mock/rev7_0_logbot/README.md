# rev7.0 MOCK: LOGbot subscreen, landscape Adv — MOCK ONLY, no bin, no flash

Built on the locked rev6.6 layout / rev6.8 compositor (`lv_land66.h`, `lv_land68_chrome.h`, UNCHANGED; the firmware tree `src/` is byte-identical to fw-rev6.8 213e73b).
The REAL v1.2.37 host sim (`sim_live.cpp`: `lv_core.h`, `pager/lv_pager_logsub.h`, `lv_log.h`) runs the tour. Original `/workspace/cyd-v1237-wt` (5049370) was only read.

## LOGbot subscreen inventory (v1.2.37, `/workspace/cyd-v1237-wt/src/live`)
There is ONE LOGbot subscreen: **L1 "live log + device health strip" (variant B)**. L0 (the LOGbot pager home: SCAN|SYS tabs, EX.DATA) is the locked home page, not a subscreen.
- Enter: `pager/lv_pager.h:876` (tap the LOGbot face, `LV_CB_FACE`) -> `lv_ls_enter()` (`pager/lv_pager_logsub.h:50`). Back: `lv_core.h:1488` -> `lv_ls_leave()` (`logsub.h:57`, banner back).
- Face window = log: `lv_lsb_face_row` (+ `lv_lsb_layout`, `lv_lsb_wrap`, `lv_lsb_put35`, `lv_lsb_text35`, ring `lv_log.h`). 3x5 font, 25 cols x 14 lines, `MM:SS` stamp + word-wrapped body (max 3 lines), newest line highlighted.
- Health strip (replaces the coil band y34-69): `lv_ls_strip_row` / `lv_ls_cell_text`: SD / TOUCH / HEAP / UPTIME (called from `lv_pager.h:482`).
- Panel chips: `lv_lsb_panel` / `lv_lsb_btn`; taps `lv_lsb_tap` (`lv_pager.h:833`); SD read `lv_lsb_tick`.
Inner states (all mocked, 9 per theme): filter ALL / WIFI / BLE / SYS (`logsub-filt-*`), PAUSE (LIVE<->PAUSE, view frozen), CLEAR (empty "CLEARED"), SAVE -> SAVED / EMPTY (after CLEAR) / SD ERR (no card). (`lv_ls_rows` / `lv_ls_arrivals` is the older variant A, compiled out by LV_CYD27_LOGSUB_B.)

## What is drawn
- Log window and strip: the v1.2.37 drawers with the window rect / col / line counts as parameters (`src/logmock.cpp`). Same code with the CYD parameters == the sim frame, 0 px in all 27 frames.
- INT 240x135: the REAL chip panel (`lv_lsb_btn`) through the l66 INT path; labels 1:1, centred in the scaled chip with the `l66_layout_ctl` rule incl. the rev6.8b `dt==3 -> +2` offset (no-op for centred chip labels).
- **Mock A (gated)**: locked EXT chrome (pins, banner, 148 face window, 16 px plate, art box x99-219 y57-177); the log window is drawn NATIVE 1:1 in the 121x121 art box: 28 cols x 16 lines (CYD: 25 x 14). Health strip not on EXT (see choices).
- **Mock B (G2 precedent)**: full-width readout on the whole EXT 320x240: health strip across the top (4 cells x 80 px, y2-37), log window x0-319 y40-237: 78 cols x 27 lines. No chrome.
- Sim data is EX.DATA: scan rows are the sim's fake scan list; SD free = fixed stand-in 14.5G; HEAP "--" (no host heap hook, as in the CYD sim); banner = the home banner bin of the same theme.

## Gates (`gates/`)
- 7 rev6.8 home pages 0 px, compose + live (slot 0, gate68 vs mock ref): `home_compose_s00.log`, `home_live_s00.log`; slots 27, 38 page 3: `*_p3.log`.
- rev6.9c G2 0 px: re-rendered from this tree vs the committed frames, 3 themes x 13 frames (`gate_g2_regress.json`).
- Mock A: 0 px outside the art box vs the LOGbot home EXT, 9 states x 3 themes (`gate_logmock.json`); slot-0 home render == locked rev6.8 f00_p0 (RGB565), 0 px.
- Fidelity: CYD-parameter log window + strip == sim frame, 0 px, 27 frames.
Reproduce: see `src/` (`run_logmock.py`, `gate_logmock.py`, `gate_g2_regress.py`, `sheets_logmock.py`); build line in `logmock.cpp`.

## Frames / sheets
`frames/LOGbot_logsub_<state>_rev7.0_s<slot>_{CYD240x320,A_EXT320x240,B_EXT320x240,INT240x135}.png` (one image per screen, unlabelled).
`sheets/`: `sbs_CYD_vs_Adv_<theme>_g{1,2,3}.png` (CYD original vs Adv A / B / INT), `extint_A_<theme>.png` (all 9 states, A EXT over INT), `ext_B_<theme>.png`. Every frame carries a label strip: bot / subscreen / screen / rev / theme.
(The fleet LESSONS.md prefers one image per screen; the side-by-side sheets were asked for explicitly, the single frames are kept as well.)
Themes: VAPOR (slot 0), 27 PINK BLUE SPLIT, 38 NEBULA.
