# v1.2.37-dojo: Dojo / scan-tower behavior fixes + colored-tower look mock (HOST SIM ONLY, no bin built, not flashed, not tested on a CYD)

Base: backup/cyd-mogotchi-logbot-select-2026-12-02 @c00a1e637827cb781b7c789df7bf027041affcd6. Mobandy 2026-12-02: centered scan-tower banner name; Dojo Back goes up one level; direction cycles towers once inside; B stops a running Dojo scan and stays in the tower; drop the wood look on the tower scan-info / start-scan UI and let the colored tower change with scan state; text must not blend into the wood.

## In the committed C++ (behavior)

1. Scan-tower banner (src/live/lv_core.h): when the highlighted GIBSON device name is shown, it is centered in the ticker (after the Stripe Slot if that button is on; otherwise the full LV_R_TICK bar). Scale-2 width is 12*len-2. Previously pinned at x=72, so short names sat off-center.
2. Dojo spoof / folder Back (src/live/lv_morpheus_v13.h): B and the < TOWERS hit now go up one level (clear a selected option, then close the folder, then leave the tower). They no longer jump straight out to the Dojo from a subfolder.
3. Direction cycle while inside a tower: Dojo L/R switches to the next/previous pillar and stays in close-up (folders and scan reset). GIBSON L/R, when a tower is locked, now cycles to another tower and stays locked (the new tower pulls in on the existing camera law). It no longer only walks the list highlight.
4. Dojo B during a running scan: stops the scan (mo-scan-stop) and stays inside the tower. A on an open tower with no folder open starts the scan (mo-scan-start). After MO_SCAN_MS (2400 ms on the Dojo clock) a running scan settles to DONE if it was not stopped.

MOGOTCHIbot chip work from the base SHA is untouched. No bin, no flash, no SD upload, no merge.

## Look mock (MO_DOJO_TOWER_LOOK, default 1) — mock only, not in any bin yet

Open-tower pad: no wood. Dark plate mixed from the pillar's MO_EMB_COL, white name, high-contrast state word (IDLE / SCANNING / STOPPED / DONE). A reads START, B reads STOP while a scan runs and BACK otherwise. The open colored tower itself changes: pulse-bright while SCANNING, dimmer when STOPPED, green-mix when DONE; idle open keeps the existing device color. Spoof sheet: wood fill dropped so the folder look's own body/ink is used (look-2 dark text no longer sits on mid-brown wood).

Idle Dojo (no tower open) still uses the wood pad, so the idle still is 0 px vs the mogotchi baseline. Home pager pages are 0 px vs that baseline. Locked GIBSONbot scan-tower pixels are 0 px outside the banner; the only lock-view change is the centered name.

## Verify (host sim, env cyd_livescan -D flags, tools/livescan/sim_live.cpp)

See replay-and-pixel-diff.txt. Stills: /workspace/out/fw-bigbot-1117/v1.2.37-dojo/stills/ (1x + 3x nearest-neighbor, portrait, one screen per file). Mock look stills are prefixed mock_. Sim-only, not yet tested on the CYD.
