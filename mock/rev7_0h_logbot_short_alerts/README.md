# rev7.0h MOCK: LOGbot log subscreen banner - short FLOCK / DRONE alert lines, HACK alert removed - MOCK ONLY, no bin, no flash

Mobandy (Dec 12 8:06 AM ET): "Lock it, but write short Flock/drone/hack alert lines like the deauth one."
Change (8:08 AM ET): REMOVE the HACK alert entirely. Only DEAUTH, FLOCK and DRONE alerts take over the banner.
Based on rev7.0g (352b758).

- FLOCK alert text, NEW string (not in v1.2.37): "FLOCK CAMERA? <ssid> <rssi>dBm CH<ch>" -> mock "FLOCK CAMERA? Flock-A7F21C -61dBm CH11"
- DRONE alert text, NEW string (not in v1.2.37): "DRONE NEARBY? <ssid> <rssi>dBm CH<ch>" -> mock "DRONE NEARBY? TELLO-5A21B3 -66dBm CH1"
- HACK: no alert. A HACK / OPEN-WEP match leaves the banner on the clear marquee "NO THREATS - TAP SCAN   SD OK 14.5G FREE   HEAP -- FREE".
  (The sim scan list has 3 OPEN/WEP finds, the count the dropped HACK line would have used.)
- Unchanged: alert look (firmware home alert banner), scroll rule (2 px / 30 ms), DEAUTH line "DEAUTH ATTACK? 20 DEAUTH/DISASSOC FRAMES SEEN", clear marquee.

Gates (gates/gate_rev70h.json), 3 themes, offsets 0/160/330/500:
- clear marquee (9 states + home): EXT and INT 0 px vs rev7.0g. DEAUTH alert: EXT and INT 0 px vs rev7.0g.
- FLOCK / DRONE alerts: everything outside the banner interior 0 px vs rev7.0g (alert look unchanged); INT 0 px; banner == home alert banner of the same type 0 px; interior text changed.
- former HACK case: EXT == clear marquee at the same offset, 0 px.
- 7 home pages compose + live 0 px, CONTROLbot p3 slots 27/38 0 px, G2 rev6.9c 0 px.
Sheet: sheets/alerts_4x_VAPOR_rev7.0g_vs_rev7.0h.png
