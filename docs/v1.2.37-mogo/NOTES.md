# v1.2.37-mogo: MOGOTCHIbot sub-screen gets its own buttons (HOST SIM ONLY, no bin built, not flashed, not tested on a CYD)
Base: backup/cyd-v1.2.36-dojo-2026-12-02 @8808318. Mobandy 2026-12-02: "change it back to how log bot is", "button selection", "different buttons than the terminal menu".

Cause (v1.2.36): the awake screen was a terminal-style list (SCAN / STATS / HATCH / LOG as text rows). Taps reached the handlers (the sim reproduces the device log exactly), but STATS and LOG only
"selected" (no pane, no action), SCAN gave no visible response, and the right pin strip stepped a hidden cursor. No coordinate mismatch: y up to 261 is inside the 240x320 portrait panel; the real-path
replay (raw -> CALbot cal -> rot 2) lands the logged taps on the same handlers as the device.

Change (src/live/pager/lv_pager_mogotchibot.h, 3 lines in lv_pager.h, 1 decl removed in lv_pager_fx.h):
- awake plate: four LOGbot-style chips (lv_lsb_btn: D-grey frame, black well, theme-ink label, open chip lit), 2 x 2, 70 x 28, drawn rect == tap rect, 160 ms press flash.
- SCAN = the existing Wi-Fi scan feed (label reads SCANNING and the chip stays lit while the scan runs; pet shown). Dead pet: shows RE-HATCH ME, HATCH chip lit.
- STATS = face window shows the pet's real numbers (level, state, hunger %, APs eaten, APs to next level, HS). Tap again closes.
- LOG = face window shows LOGbot's own log window code on the Wi-Fi lines of the lv_log ring. Tap again closes.
- HATCH = the existing re-hatch (only when dead). Alive: banner line STILL ALIVE (the old list did nothing silently).
- right pin strip no longer steps a list (mogosub-none, like LOGbot); left pin strip = Back, unchanged. Still home page, banner, rain, face: untouched. E's LCD banner stays sub-screen only.
Not touched: pager home page (0 px diff pages 0-6), LOGbot sub-screen (0 px diff incl. after a MOGOTCHI visit).
Features with no backing code: none added. Not backed: HS (always 0, no handshake capture in this firmware, shown as 0); HATCH while alive does nothing but say so.
Pre-existing, not changed: the awake pet face shows black code rain glyphs over the face (v1.2.33 look).
Verify: tap-replay-and-home-diff.txt, stills/, tools/livescan/scripts/mogo_sub_stills.txt, mogo_sub_rtap.txt. Sim build: g++ with the cyd_livescan -D flags (platformio.ini) on tools/livescan/sim_live.cpp.
