# rev7.0g MOCK: LOGbot log subscreen banner - detection readout (clear marquee / alert takeover) - MOCK ONLY, no bin, no flash

Mobandy (Dec 12 7:16 AM ET): "the banner still needs to always have a text with a readout of whether a deauth, flock, drone, or hack signal is being detected".
Pick: "Both: alert takes over when detected, otherwise status + SD + HEAP scroll". Based on rev7.0f (2c0cd21).

## What v1.2.37 already has (source lines)
- Alert banner look: lv_tk_alert -> lv_cb_tint_colors (controlbot/lv_controlbot_tint.h:17-20): bg 0x3a0000 / flash 0x6a0000 every 350 ms ((lv_now/350)&1),
  stripes 0xe00000|0xff2020 / 0xffb000, text white (lv_controlbot_tint.h:52 acc = 0xffffff when alert). Same for every alert type; no per-type colour.
- DEAUTH: lv_core.h:588 lv_event(true, "DEAUTH ATTACK? %lu DEAUTH/DISASSOC FRAMES SEEN", d) at the end of the 10 s deauth watch. (Also lv_core.h:589 non-alert "DEAUTH WATCH: NO DEAUTH FRAMES (%lu MGMT)".)
- FLOCK / DRONE / HACK: no dedicated banner string. f.alert is only set by a hunt match (lv_core.h:527), and hunts are no longer started (lv_core.h:624).
  Closest existing pattern, flagged NEW use: the alert find line lv_full_line (lv_core.h:489-501): "!! WIFI: <name>  CH..  ..dBm  <auth>  BSSID ..  TYPE ..  <HUNT> MATCH k/n  n SEEN !!".
  Mock: the sim's canned scan finds (Flock-A7F21C, TELLO-5A21B3, OPEN APs), matches by lv_hunt_match (lv_core.h:460-470), first match in lv_f order.
- All clear: "NO THREATS - TAP SCAN" (lv_core.h:365 default, lv_core.h:875 when there are no finds).
- Priority: lv_tk_next (lv_core.h:847-880): running job -> scanning line; else queued events (alerts are events); else find lines / all-clear.
  lv_event (lv_core.h:384): a new event cuts over now unless an alert is mid-scroll.

## rev7.0g, log subscreen only
- (a) no detection: rev7.0f marquee (same b_text_neon call, 2 px / 30 ms): "NO THREATS - TAP SCAN   SD OK 14.5G FREE   HEAP -- FREE" (no card: "SD NONE").
  w = 660 px, loop 980 px = 490 steps = 14.70 s.
- (b) detection: the firmware home alert banner for that type, rendered by the real lv_scene_ticker -> lv_scene_ticker_tint (home tint path), whole banner y1..23 incl. stripes, scrolling with the same rule.
- Mock states: clear (9 states + home) and DEAUTH / FLOCK / DRONE / HACK alerts, VAPOR + slots 27/38, offsets 0/160/330/500.
- The mock sets the alert state by hand; no live detection feed drives it (none exists in v1.2.37 for flock/drone/hack).

## Gates (gates/gate_rev70g.json)
clear: outside interior 0 px vs rev7.0f and rev7.0; INT 0; home 0. alerts: outside the whole banner (y0..23) 0 px vs rev7.0f/rev7.0; INT 0;
banner y0..23 == LOGbot home alert banner of the same type at the same clock and offset: 0 px (all 4 types, 3 themes, 4 offsets).
Alert stripes/bg are the firmware alert look, so they differ from the clear banner by design.
7 home pages compose+live 0 px, CONTROLbot p3 slots 27/38 0 px, G2 rev6.9c 0 px.
