# rev6.6 (MOCK ONLY, not firmware, no bin, no flash, no merge)

On top of rev6.5 `c9c898cf21f6926c28ce3238848896674e1bc3a7`. Mobandy: rev6.5 "got rid of the black border around the bots face. Look at control bot."

## CONTROLbot face window, measured (EXT 320x240)
Face window x86-233 y46-193 (148x148). Outside it: outer bezel x85 / y45 (1 px) and x234 / y194 (1 px), then the 16 px plate band, then the face leads.
Inside the window:
- left:   inner rim x86 = 1 px plate (107,117,132); black x87-98 = 12 px
- right:  black x220-231 = 12 px; inner rim x232 = 1 px plate; bezel x233 = 1 px bezel (90,97,107)
- top:    inner rim y46 = 1 px plate; black y47-56 = 10 px
- bottom: black y178-191 = 14 px; inner rim y192 = 1 px plate; bezel y193 = 1 px bezel
- art interior box: x99-219 y57-177 = 121x121
The black border is symmetric left/right (12/12) but not top/bottom (10/14): it is the real portrait geometry (portrait black 11/11 left/right, 9/13 top/bottom) scaled by the 135->148 face-window scale.

## Change
For LOGbot, BOTpheus, GIBSONbot, TERMINALbot, HACKbot, MOGOTCHIbot: the face window is CONTROLbot's face window (pixel copy: rim + black border), and each bot's real 110px art (portrait (65,88)-(174,197)) is scaled nearest-neighbour with the same mapping CONTROLbot's art uses (face-window scale 148/135 = 1.096296, art offset x12 y10 inside the 135 window) into the 121x121 interior box x99-219 y57-177. Size ratio 121/110 = 1.1.
MOGOTCHIbot HUN/HS: text-free real sim art scaled, labels pasted back 1:1 at scaled anchors, pixel-checked.
Unchanged: everything outside the face window (= rev6.5), CONTROLbot EXT, all 7 INT.
