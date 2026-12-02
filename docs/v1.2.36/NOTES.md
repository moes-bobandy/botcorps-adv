# v1.2.36 notes (sim-only unless stated)
- Base v1.2.35 d37a1bc + Dojo stack (60751b8, 9261465, 09fc048, 8faa4c7, a6aa2a1 = old 1db487f..d2fb7f7) + RADARbot/SONARbot compiled out (platformio.ini flags removed; source kept in lv_pager_radar.h) + CONTRST gamma + Dojo wood perf.
- Page order (7): LOGbot, BOTpheus, GIBSONbot, CONTROLbot (boot page, LV_PG_DEFAULT), TERMINALbot, HACKbot, MOGOTCHIbot. Pager does not wrap (ends bounce, unchanged).
- Dojo perf (device-model ms, sim): idle v1.2.35 49.5 / stack before fix 63 / after 46.5; wood pad (8faa4c7) was the whole regression.
- CONTRST (CONTROLbot panel, lv_controlbot_panel.h / lv_controlbot_screen.h case 0 / lv_ui.cpp r_cb_contrast): ILI9341 GAMSET 0x26 steps MIN 0x08(G1.0) LOW 0x02(G1.8) OFF 0x01(G2.2, default = old look) HIGH 0x04(G2.5); NVS key cbcon.
- MOGOTCHIbot taps: all 4 rows + both right-pin halves + left-pin Back fire in the sim; no code change (could not reproduce).
