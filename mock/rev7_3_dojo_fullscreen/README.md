# rev7.3 - Dojo (LV_SC_MO, "MORPHEUSbot / BOTpheus Dojo Construct") full-screen subscreen, BOTcyd landscape Adv MOCK

MOCK ONLY (not a bin, nothing flashed). Example data: pillar names / threat / dBm are the sim's EX.DATA and live finds.

## Firmware (v1.2.37, commit 5049370)
LV_SC_MO lv_core.h:99-110 (enum), :1020/:1041/:1439-1443/:1494/:1550-1558; face tap pager/lv_pager.h:853; lv_inside_towers.h:7;
lv_morpheus_v13.h: mo11_layout :738, mo11_overlay :780, mo_strip :833, mo_strip_tap :900, itw_mo_scene :923, itw_mo_enter :938, itw_mo_frame :953, itw_mo_tap :1029,
mo_chrome :458, mo_panel :472, mo_terminal :489, mo11_horizon :336, mo11_tatami :316; botpheus/mo_mix.inc:679 mo_spoof_sheet; lv_radar.h skin-1 hooks (:29, :35, :1079-1086, :1196).

## What it is
EXT: itw_mo_scene (lv_scene_radar skin 1 + mo11 chrome/search/folders/option sheet) rendered natively by the real firmware code into ONE 320-wide band (x0=-40, w=320) at 1:1.
Centre 240 columns rows 24-239 are byte-identical to the firmware portrait frame (fidelity gate 0 px, 48/48). Banner rows 0-23 = lv_scene_ticker, unchanged.
Wings (40 px each side) are extended background: far wall, rafters, header bar, floor grid, code rain (LV_RD_LAND_RAINW), same method as rev7.2c.
Pillars spread x4/3 about the centre (LV_RD_LAND_SPREAD, sizes unchanged). Deck, strip, footer terminal, "< TOWERS" and all touch controls dropped (rows 24-239 only).
INT: no Dojo INT in firmware -> LOGbot rev7.0h terminal readout (as on scan tower). Dojo EXT palette is fixed: EXT is theme-independent, INT ink follows theme.
16 states x slots 0 (VAPOR), 27, 38 = 48 frames. Sheets: sheets/*.png (4x, EXT above INT). Frames: frames/*.png.

## Not held at 1:1 / gaps
- firmware rows 240-246 cut (bottom 1-5 px border/shadow of the 3rd scroll and the option sheet, floor); text inside is intact.
- Folders, option sheet, search bar, header-right text stay at portrait x (right ~45 px of EXT empty in open states); not stretched.
- Spread cuts the leftmost near pillar at the screen edge in the hall frame (LV_RD_LAND_SPREAD smaller avoids it).
- Scan-state words and L/R pick highlight lived only on the dropped deck: no on-screen indication on the Adv beyond pillar pulse/banner (firmware gap).
- rev7.2c/7.2d README claimed wing rain, but it is in the compiled-out lv_rd_bg (LV_BG_ENGINE=0): 0 rain px in the scan-tower wings (locked, left untouched). Dojo wings do have rain.
- /workspace/cyd-v1237-wt did not exist; refs taken from git archive 5049370 of /tmp/bcadv.

src/: radmock6.cpp (harness), run73.py (driver), sheet73.py, ve.py, patches vs tree74 (ifdef-only, off by default). gates/: logs.
