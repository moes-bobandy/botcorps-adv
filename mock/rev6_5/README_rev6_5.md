# rev6.5 (MOCK ONLY, not firmware, no bin, no flash, no merge)

On top of the rev6.4 rollout `4f050254a2387a9bf04ccb76408a556c6015c07d`.

Change: for LOGbot, BOTpheus, GIBSONbot, TERMINALbot, HACKbot, MOGOTCHIbot the real face art is the 110x110 pager face rect (65,88)-(174,197)
(`LV_PG_FX_X0 65`, `LV_PG_FX_Y0 88`, `LV_PG_FX_S 110` in `pager/lv_pager_fx.h`; the gutter between it and the LV_CB_FACE rim is black in every real render).
It is scaled uniformly, nearest-neighbour, 148/110 = 1.345455 (source-index boundaries round(i*148/110)), into the 148px face window x86-233 y46-193. All six arts are square, so there is no shorter-side centring.
MOGOTCHIbot HUN/HS HUD labels: the text-free real sim render (LV_CB_NOTEXT) is scaled, and the two labels are pasted back at 1:1 at the scaled anchor (left edge bnd[x], vertical centre), pixel-checked.

Unchanged (byte-identical to the rollout): CONTROLbot EXT, all 7 INT panels, and everything outside the face window (banner, side pins, plate, 20 face leads, outer bezel, chip row).

Cosmetic: the 148px window x86-233 y46-193 contains, from the rollout, a 1px inner plate-colour rim on its left/top (x86, y46) and a 1px plate line + 1px bezel on its right/bottom (x232-233, y192-193).
Filling the whole window with the scaled art paints over those 879 px per bot, so the art now touches the outer bezel line directly (x85 left, y45 top, x234 right, y194 bottom; that outer bezel is outside the window and intact).

Files: ext_1x/ (7), int_1x/ (7 copies of rollout), frames/ (6 labeled frames of changed bots + contact sheet), report_rev6_5.json, src/build_rev6_5.py
