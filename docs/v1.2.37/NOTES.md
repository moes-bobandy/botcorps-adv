# v1.2.37 notes (not yet tested on the CYD)

- Base: backup/cyd-mogotchi-feed-2026-12-02 @ f60faae (contains Dojo branch d159453 and v1.2.36) + version-string bump 7041f9a. Same cyd_livescan flags as v1.2.36 (RADARbot/SONARbot compiled out; CONTROLbot is LV_PG_DEFAULT boot page).
- MOGOTCHIbot: own SCAN/STATS/FEED/HATCH chips (not the terminal list). SCAN fills a food bowl; FEED eats it (ATE n / FULL / NO FOOD). Dead pet: RE-HATCH ME / HATCH. FEED ME or FEEDING TIME on the banner of other screens when hunger < 30%.
- Dojo behavior (d159453): centered GIBSON highlighted-device banner name; Back goes up one folder level; L/R cycles towers while inside; B stops a running scan and stays in the tower.
- Dojo look: the no-wood colored-tower look (MO_DOJO_TOWER_LOOK default 1 in C++) IS in this bin. It was already committed on the source branch. This release did not add or remove it.
- Page order unchanged from v1.2.36 (7): LOGbot, BOTpheus, GIBSONbot, CONTROLbot (boot), TERMINALbot, HACKbot, MOGOTCHIbot.
- Not merged. Not uploaded to .132 in this job.
