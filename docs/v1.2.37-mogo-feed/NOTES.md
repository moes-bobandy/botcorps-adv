# v1.2.37-mogo-feed: FEED chip + feed-time ticker (HOST SIM ONLY, no bin, not flashed, not tested on a CYD)

Base: backup/cyd-dojo-tower-fix-2026-12-02 @ d15945350356d4baa8636bf84b7346dd71323dbd (contains the v1.2.37-mogo chips @ c00a1e6 and the Dojo/GIBSON banner work).

Mobandy 2026-12-02 11:36 AM ET: "We have a log bot. What could the mogotchi do instead of log" then "Feed".
11:38 AM ET: "need an alert for feeding time on the banner anywhere in the firmware when he's ready to eat."

## FEED chip (replaces LOG only)

Same 2x2 layout, same rects. Bottom-left chip label is now FEED (was LOG). SCAN, STATS, HATCH, plate, home page, and banner chrome are unchanged.

Preferred SCAN / FEED split, using the existing pet food math (no new systems, no handshake feature):

- SCAN starts the existing Wi-Fi scan and collects whatever APs come back (this page or any other Wi-Fi scan) into a food bowl. It does not raise hunger or XP. The LCD banner says "n FOOD" (or "NO APS" if the scan found none). The FEED chip stays lit while the bowl has food and the pet is alive.
- FEED eats the bowl with the existing formula: +4 hunger per AP, cap +25 APs / 100 hunger in one meal, XP = full AP count, level = 1 + life_eaten/25 (max 9).
  - bowl empty: "NO FOOD" (fits the 11-glyph LCD well; "NO FOOD, SCAN FIRST" does not)
  - meal leaves hunger at 100, or he is already at 100: "FULL" (if already 100, the bowl is left for later)
  - otherwise: "ATE n"
  - dead pet: "RE-HATCH ME", no eating (HATCH still brings him back)
- The LOG face-window was only used by this chip; it is removed here. LOGbot's own source is untouched. The chips still use LOGbot's lv_lsb_btn painter.

SCAN behavior change vs v1.2.37-mogo / v1.2.36: a scan no longer auto-eats. Hunger no longer jumps on SCAN; FEED is the meal.

## Feed-time ticker (every non-locked screen)

When hunger is below the existing threshold (hun < 30) and the pet is not dead, the stock ticker prepends "FEED ME" (no food in the bowl) or "FEEDING TIME" (food waiting) to the current banner line. Same banner style and size, time-based scroll (v1.2.35) unchanged, not a red alert flash, not a chime. It is not drawn on CALbot (that path never paints this ticker, and is the locked screen). It is not drawn over the hunt bar, the INFO drop, or MOGOTCHIbot's own LCD banner (that banner already has NEED SCAN / FEED ME / the meal phrases). It clears once FEED brings hunger back to 30 or above.

Hunger now drains (and the bowl fills from any Wi-Fi scan) even while you are off the MOGOTCHIbot page, so the alert can appear on CONTROLbot home, the GIBSON pager page, Dojo, etc. That is the same lazy catch-up the pet already had, just started at boot so it can fire off-page.

## Verify (host sim, env cyd_livescan flags, tools/livescan/sim_live.cpp)

See tap-replay-and-diffs.txt. Scripts: tools/livescan/scripts/mogo_feed_stills.txt, mogo_feed_alert.txt, mogo_feed_chips.txt, mogo_feed_home.txt.
