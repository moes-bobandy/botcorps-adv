# LOCKED: scan tower rev7.2d, INT hunt screen = variant B

Locked by Mobandy (relayed 2026-12-13 10:44 AM ET): "Lock rev7.2d with B."

- Locked variant: **B, signal history graph** (dB over time, newest on the right), for the INT hunt screen (240x135).
- EXT = rev7.2c (203deff), unchanged.
- Mock commit locked: 56b8328 (rev7.2d). Nothing was re-rendered for this lock note.
- Variants A (needle dial) and C (hot / cold rings) stay in this folder as rejected options.

Known cosmetic items, left as-is:
1. EXT hunt card shows the sim's real "-88 DBM STEADY" in every state (EXT is 0 px vs rev7.2c); INT carries the example mid / strong / alert values.
2. The TRACK ALERT name is cut to 13 characters ("CoffeeShop Gu"). The string is mocked.
3. "20 NODES DRIFT" stays at the old portrait edge.
4. The mid / strong / alert values and the graph history series are example data (only weak -88 dBm is the sim's real read).

MOCK ONLY: no flash, no merge, no bin.
