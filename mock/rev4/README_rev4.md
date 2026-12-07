# rev4 MOCK ONLY (not firmware, not a bin): CONTROLbot, panel moved to INT

EXT 320x240 is byte-identical to rev3 (d70839a1). Coil still off. No other EXT change.
INT 240x135 is the real CYD CONTROLbot control panel, moved as-is, 1:1, unscaled.

## Panel measurement (proof it fits)
Source: BOTcyd v1.2.37 commit 5049370, `src/live/controlbot/lv_controlbot_panel.h`:
  LV_CB_PX0=45, LV_CB_PY0=220, LV_CB_PW=152, LV_CB_PH=71
Portrait crop from the real renderer dump `native_portrait/05_pager3_CONTROLbot.png`: x45-196 y220-290 = **152x71**.
INT is 240x135. 152 <= 240 and 71 <= 135, so it fits at 1:1.
Leftover: 88 px horizontal, 64 px vertical.
Placement (centered, unchanged pixels): offset **(44, 32)**; on INT the panel occupies x44-195 y32-102.
The build asserts the INT crop equals the portrait panel crop pixel for pixel.
Background around the panel is empty black (0,0,0). No new chrome, frame, relabel, recolor, or button rearrange.

## EXT identity
Each `ext_1x/CONTROLbot_rev4_marqueeN_EXT320x240.png` is a byte-identical copy of the matching rev3 file (sha256 asserted in src/build_rev4_ctl.py).
