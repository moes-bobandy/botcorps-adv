# v1.2.32 CONTROLbot: 3 approved mocks ported (Mobandy 2026-11-29 2:23 PM ET)

Firmware commit 682a8bd on top of 3d7d548. Sources: out/cyd-controlbot-contrast, out/cyd-controlbot-exit-wide, out/cyd-controlbot-exit-confirm.
The scratch mock trees were gone (/tmp), so the chips and the box were rebuilt from the README specs and the stills, then matched to the stills pixel for pixel.

## Combined layout (what the mocks show together)
- Top-left bar: CONTRST OFF/ON (was RADAR RAIN). Flag only, the panel is not restyled (as mocked). RAM only, not saved.
  RADAR (cbscan) stays in NVS and still drives the radar rain at its saved value. It is no longer on the panel.
- BAR chip gone. EXIT is one 80x34 chip over the old BAR and EXIT slots. It shows OFF, or LNCHR when a Launcher is in the test partition.
- EXIT tap opens ARE YOU SURE? [OFF] [LAUNCHER] (184x66 at 28,110). OFF = deep-sleep power off (even with a Launcher). LAUNCHER = the Launcher wake
  (power off if there is none). Any other tap closes it. The box blocks pins/ticker while it is up, and leaving the page closes it.
- Conflict resolved: the wide-EXIT mock had "tap cycles OFF <-> LNCHR". The confirm mock has the choice in the box, so a tap opens the box and the chip value keeps
  the v1.2.31 meaning (LNCHR only when a Launcher is present).

## Gates (sim_live, fw flags, VAPOR GRID theme 22, page 3)
- gate_ctl.json: CONTRST chip vs the contrast mock (OFF and ON) 0 px, wide EXIT vs the exit-wide mock (OFF and LNCHR) 0 px, rest of the panel 0 px,
  ARE YOU SURE? box vs the confirm mock 0 px. The whole frame vs (3d7d548 render + mock panel/box) is 0 px.
  Raw whole-frame diffs vs the mock stills are only v1.2.32 changes that already shipped: 8 pips (was 6), no banner back, and ticker scroll timing.
- gate_all.txt: 29 themes x 18 screen kinds vs 3d7d548. Only CTL p3/p3b differ, all inside the panel rect. The LOGbot sub SD-free digit is the host disk (statvfs).
  A fixed-FS rerun (/dev/shm, sequential) gives 0 px on all 464 non-CTL screens.
- The no-heap scanline path (LV_SIM_CB_NOHEAP) gives the same bytes as the heap path for all 7 CTL states.
