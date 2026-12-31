# PLASMAadv rev0.2 - cut-path trail (MOCK ONLY: render only, no bin, not flashed, not merged)

Base: rev0.1 (4b48539). Mobandy 2026-12-31: rev0.2 = add a cut-path trail behind the torch. Change ONLY that.

## Change
- Frames 10 (cutting) and 11 (stopped) only: a 2 px cut/kerf trail behind the torch, in the VAPOR theme accent ink (lv_ink(LV_ACC), re-inked by the firmware lv_theme_ink; reads purple/violet on VAPOR). Start point marked with 2 white px.
- EXAMPLE path: start (X14 Y12) -> +X to (X40 Y12) -> +Y to (X40 Y30) -> +X to the torch (X62.5 Y30).
- Drawn before the gantry, torch and overlays, so the torch, gantry, coord readout, big STOP and STOPPED banner stay exactly as rev0.1.
- On frame 11 the STOPPED banner covers the part of the trail nearest the torch; the rest of the trail stays visible below and left of the banner.

## Diff vs rev0.1 (native 240x135 frames)
See diff_vs_rev0.1.txt. Frames 1-9 and 12 are byte-identical PNG files. Frames 10 and 11 change only trail pixels (all changed pixels were bed / slat pixels in rev0.1).

## Build
Same as rev0.1: g++ ... tools/adv_plasma/plasmamock.cpp (this folder's src/plasmamock.cpp), ./plasmamock src/tour.txt OUT, python3 src/sheet.py FRAMES OUT.
