/* fw-3locks-1116 (Mobandy 2026-11-16 2:18 PM ET: "It's the new control bot ui ... The control panel operates and everything").
 * The CONTROLbot v6 control panel (x45..196, y220..290) drawn LIVE from its settings, with the SAME pipeline that made the locked v6 stills:
 *   - base art = render_security_color_themes_v2.py paint_v2() panel (v9c draw_theme_bar / draw_cycle_btn / draw_meter, LV_GLCD 5x7), RGB565;
 *   - re-ink = controlbot_colorui_reink.cpp roles 3/4/5/6/7 (label+frame / value+lit / unlit / white text / badge fill), copied below;
 *   - theme = the locked v6 ORDER (render_controlbot_colorui.py ORDER) for the current slot.
 * At the default settings (SCAN B.RAIN, SLEEP OFF, BRIGHT 80%, CHIME ON, TIME RTC, BAR HAZRD, TONE BEEP; speaker vol stays 40%) this reproduces the locked
 * stills' panel pixel for pixel (tools: docs/builds/fw-3locks-1116 proof). Settings persist in NVS ("botcorps": cbscan, cbvol, ...). */
#pragma once
/* ---- settings ---- */
struct LvCbSet { uint8_t scan, vol, bri, chime, time, bar, tone, sleep; };
static LvCbSet lv_cb_set = {0, 40, 80, 1, 0, 3, 0, 0};   /* v6 defaults; sleep 0=OFF (VOL slot) */
#define LV_CB_NSCAN 3
/* v1.2.12 (Mobandy 2026-11-20 11:03 AM ET "SCAN doesn't work well"): this control never touched scanning. It only sets the
 * GIBSON radar background: code rain on + drifting camera, code rain on + sweep line, or rain off. The panel now says that:
 * RADAR RAIN / SWEEP / OFF (was SCAN B.RAIN / S.RAIN / OFF). Same NVS key (cbscan), same values 0/1/2, same apply. */
static const char *const LV_CB_SCAN_NAME[LV_CB_NSCAN] = {"RAIN", "SWEEP", "OFF"};
#define LV_CB_SCAN_LABEL "RADAR"
static const char *const LV_CB_TIME_NAME[2] = {"RTC", "NTP"};
#define LV_CB_NBAR 5
static const char *const LV_CB_BAR_NAME[LV_CB_NBAR] = {"RAIN", "DECOD", "TICK", "HAZRD", "HUD"};
#define LV_CB_NTONE 3
static const char *const LV_CB_TONE_NAME[LV_CB_NTONE] = {"BEEP", "8BIT", "SIREN"};
#define LV_CB_NSLEEP 4
static const char *const LV_CB_SLEEP_NAME[LV_CB_NSLEEP] = {"OFF", "30S", "1M", "5M"};
static const uint32_t LV_CB_SLEEP_MS[LV_CB_NSLEEP] = {0, 30000, 60000, 300000};
static uint8_t lv_cb_slp;          /* 0 awake, 1 screen off, 2 eat this gesture's tap */
static uint32_t lv_cb_idle_t;
static void (*lv_cb_save_hook)(const LvCbSet &) = nullptr;   /* lv_ui.cpp: NVS */
static void (*lv_cb_bright_hook)(int pct) = nullptr;         /* lv_ui.cpp: backlight */
static void (*lv_cb_tone_hook)(int hz, int vol) = nullptr;   /* lv_ui.cpp: speaker (hz 0 = silent) */
static bool lv_cb_panel_dirty = true;
/* v1.2.12 (Mobandy 2026-11-20 11:03 AM ET): RECAL TOUCH / ROTATE / EXIT replace CHIME / TIME / TONE on the panel (same spots,
 * same button style). CHIME / TIME / TONE settings stay in NVS and in code (chime still sounds on alerts at its saved value). */
static int lv_cb_has_launcher = 0;               /* lv_ui.cpp at boot: 1 = a bmorcelli Launcher app sits in the test partition */
static void (*lv_cb_exit_hook)(void) = nullptr;  /* lv_ui.cpp: Launcher, else deep-sleep power off (touch IRQ GPIO36 wakes) */
static uint32_t lv_cb_exit_t = 0;                /* EXIT tapped: run the hook 250 ms later, after the press flash showed */
static void lv_cb_recal_go(void);                /* lv_core.h: open CALbot (saves c0..c7 + cv on success) */
static void lv_cb_rotate_go(void);               /* lv_core.h: flip 180 deg, persisted (lkrot), touch follows */
/* v1.2.32 (Mobandy 2026-11-29 2:23 PM ET, mocks out/cyd-controlbot-contrast, -exit-wide, -exit-confirm):
 *  - CONTRST OFF/ON chip in the top-left bar (was RADAR RAIN). A mode flag on this chip only: the panel is not restyled
 *    (as mocked). RADAR (cbscan) stays in NVS and keeps driving lv_rain / lv_rainmode at its saved value.
 *  - BAR chip gone; EXIT is one wide 80 x 34 chip over both old slots (BAR stays in NVS, unused on the panel).
 *  - EXIT tap opens ARE YOU SURE? [OFF] [LAUNCHER]; a tap anywhere else closes it. */
/* v1.2.36 (Mobandy 2026-12-02 9:24 AM ET "the contrast button doesnt show much difference"): CONTRST was only an ON/OFF label (it changed no pixel).
 * It now selects the ILI9341 gamma curve (GAMSET 0x26: 0x08 = G1.0, 0x02 = G1.8, 0x01 = G2.2 = the curve the panel boots with, 0x04 = G2.5), a
 * hardware setting: no pixel in any frame changes and there is no per-pixel cost. One tap steps MIN -> LOW -> OFF -> HIGH -> MIN. OFF (G2.2) is the
 * default and is exactly the look before this change. Saved in NVS "botcorps" key cbcon with the other CONTROLbot settings (lv_ui.cpp). */
#define LV_CB_NCON 4
static const char *const LV_CB_CON_NAME[LV_CB_NCON] = {"MIN", "LOW", "OFF", "HIGH"};
static const uint8_t LV_CB_CON_LIT[LV_CB_NCON] = {1, 1, 1, 8};          /* meter segments; OFF keeps its old 1 */
static const uint8_t LV_CB_CON_GAMSET[LV_CB_NCON] = {0x08, 0x02, 0x01, 0x04};
static uint8_t lv_cb_contrast = 2;               /* CONTRST step 0..3 (MIN LOW OFF HIGH), default 2 = OFF = G2.2 */
static void (*lv_cb_contrast_hook)(int step) = nullptr;       /* lv_ui.cpp: writes GAMSET to the panel */
static bool lv_cb_confirm = false;               /* the EXIT ARE YOU SURE? box is up */
static int lv_cb_exit_mode = 0;                  /* the choice in that box: 0 OFF (power off), 1 LAUNCHER; read by lv_cb_exit_hook */

/* ---- re-ink, copied from controlbot_colorui_reink.cpp (v6-cyd-matrix4/sim), g_t -> lv_cb_g_t ---- */
static int lv_cb_g_t;
static uint32_t lv_cb_th_panel_at(int x, int y) { return lv_cb_g_t < SEC_NTHEME ? sec_panel_at(lv_cb_g_t, x, y) : ext_theme_at(lv_cb_g_t - SEC_NTHEME, x, y); }
static uint16_t lv_cb_cyd_sentinel(int role, int x, int y)
{
    const int c = lv_cb_g_t - SEC_NTHEME; const bool multi = ext_multi(c); const uint32_t T = lv_cb_th_panel_at(x, y);
    if (role == 3) return lv_hex(sec_legible(multi ? sec_mix3(T, 0xffffff, 2, 5) : EXT_HDR[c]));
    if (role == 5) return lv_hex(multi ? sec_mix3(T, 0x000000, 59, 100) : EXT_ACCD[c]);
    return lv_hex(sec_legible(T));
}
static uint16_t lv_cb_reink(int role, uint16_t c, int x, int y, int sx, int sy)
{
    const int t = lv_cb_g_t; const bool sec = t < SEC_NTHEME;
    switch (role) {
    case 3: return sec ? sec_sentinel(t, lv_hex(SEC_HDR[t]), x, y) : lv_cb_cyd_sentinel(3, x, y);
    case 4: return sec ? sec_sentinel(t, lv_hex(SEC_ACC[t]), x, y) : lv_cb_cyd_sentinel(4, x, y);
    case 5: return sec ? sec_sentinel(t, lv_hex(SEC_ACCD[t]), x, y) : lv_cb_cyd_sentinel(5, x, y);
    case 6: return lv_hex(0x080808);
    case 7: return sec ? sec_sentinel(t, lv_hex(SEC_ACC[t]), sx, sy) : lv_cb_cyd_sentinel(4, sx, sy);
    default: return c;
    }
}
/* v6 slot -> re-ink theme index (render_controlbot_colorui.py ORDER) */
static const uint8_t LV_CB_REINK_T[48] = {23, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 25, 13, 14, 24, 16, 17, 18, 19, 20, 21, 22, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50};   /* v1.2.22: + SUNSET / TRON / ACID (EXT 16..18); split-themes mock: + the 6 splits (EXT 19..24) */

/* ---- panel canvas (heap, only while drawing) ---- */
#define LV_CB_PX0 45
#define LV_CB_PY0 220
#define LV_CB_PW 152
#define LV_CB_PH 71
static uint16_t *lv_cb_pan = nullptr;   /* final RGB565 of the panel, rebuilt when settings / theme change */
static int lv_cb_pan_slot = -1;
enum { CB_PLATE = 0x080808, CB_KEY = 0x9449ad, CB_VALUE = 0xde92ff, CB_SEGOFF = 0x210c31, CB_CAP = 0x8c9aa5, CB_WHITE = 0xffffff };
struct LvCbRect { int x0, y0, x1, y1; };   /* exclusive end */
static LvCbRect lv_cb_r7[5]; static int lv_cb_n7 = 0;   /* badge / value-box rects: role 4 -> 7, sampled at the centre */
/* v1.2.26 (Mobandy 2026-11-28): on the device the 21,584 B lv_cb_pan malloc can fail (HOME heap ~50 KB, fragmented:
 * c17 panel buffer + slide set1 + radio stacks), and then the locked v6 still's OLD SCAN/VOL/CHIME/TIME/TONE panel
 * showed. Fallback: paint the live panel straight into one 240 px scanline (no heap). */
static uint16_t *lv_cb_rowout = nullptr; static int lv_cb_rowy = -1;
static LvCbRect lv_cb_clip = {LV_CB_PX0, LV_CB_PY0, LV_CB_PX0 + LV_CB_PW, LV_CB_PY0 + LV_CB_PH};   /* v1.2.32: the EXIT confirm box draws outside the panel */
static void lv_cb_put(int x, int y, uint32_t rgb, bool txt)
{
    if (x < lv_cb_clip.x0 || x >= lv_cb_clip.x1 || y < lv_cb_clip.y0 || y >= lv_cb_clip.y1) return;
    if (lv_cb_rowout && y != lv_cb_rowy) return;
    const uint16_t c = lv_hex(rgb); int role = 0, sx = x, sy = y;
    if (txt && rgb == CB_WHITE) role = 6;                         /* TXT sentinel (v2 base_and_roles) */
    else if (rgb == CB_KEY) role = 3; else if (rgb == CB_VALUE) role = 4; else if (rgb == CB_SEGOFF) role = 5;
    if (role == 4) for (int k = 0; k < lv_cb_n7; ++k) { const LvCbRect &r = lv_cb_r7[k];
        if (x >= r.x0 && x < r.x1 && y >= r.y0 && y < r.y1) { role = 7; sx = (r.x0 + r.x1) / 2; sy = (r.y0 + r.y1) / 2; break; } }
    const uint16_t o = lv_cb_reink(role, c, x, y, sx, sy);
    if (lv_cb_rowout) lv_cb_rowout[x] = o; else lv_cb_pan[(y - LV_CB_PY0) * LV_CB_PW + (x - LV_CB_PX0)] = o;
}
/* v1.2.28 (CONTROLbot freeze, Mobandy 12:51 PM): in the no-heap scanline fallback every primitive used to walk its whole
 * rect and drop all but one row in lv_cb_put, so one 240 px row cost a full 152 x 71 panel draw (71 of them per panel
 * repaint, every 30 ms frame on the CONTROLbot screen). fill / text now clip to the one row being drawn: same pixels,
 * same order, about one panel draw per whole panel. */
static void lv_cb_fill(int x, int y, int w, int h, uint32_t c)
{
    int j0 = y, j1 = y + h;
    if (lv_cb_rowout) { if (lv_cb_rowy < j0 || lv_cb_rowy >= j1) return; j0 = lv_cb_rowy; j1 = j0 + 1; }
    for (int j = j0; j < j1; ++j) for (int i = x; i < x + w; ++i) lv_cb_put(i, j, c, false);
}
static void lv_cb_frame(int x, int y, int w, int h, uint32_t c) { lv_cb_fill(x, y, w, 1, c); lv_cb_fill(x, y + h - 1, w, 1, c); lv_cb_fill(x, y, 1, h, c); lv_cb_fill(x + w - 1, y, 1, h, c); }
static int lv_cb_tw(const char *s) { const int n = (int)strlen(s); return n ? 6 * n - 1 : 0; }
static void lv_cb_text(int x, int y, const char *s, uint32_t c)
{
#ifdef LV_LAND66
    if (lv_text_rec) lv_text_rec(x, y, s);
    if (lv_notext) return;
#endif
    if (lv_cb_rowout && (lv_cb_rowy < y || lv_cb_rowy >= y + 7)) return;   /* v1.2.28: scanline fallback, row not in this text */
    for (int i = 0; s[i]; ++i) { const int g = s[i] < 32 || s[i] > 126 ? 0 : s[i] - 32;
        for (int cx = 0; cx < 5; ++cx) { const uint8_t bits = LV_GLCD[g * 5 + cx]; for (int cy = 0; cy < 7; ++cy) if (bits >> cy & 1) lv_cb_put(x + 6 * i + cx, y + cy, c, true); } }
}
static void lv_cb_meter(int x, int y, int w, int h, int lit)
{
    lv_cb_fill(x, y, w, h, 0x000000); lv_cb_fill(x, y, 2, h, CB_CAP); lv_cb_fill(x + w - 2, y, 2, h, CB_CAP);
    const int ix = x + 3, iw = w - 6, sw = (iw - 7) / 8 > 2 ? (iw - 7) / 8 : 2;
    for (int i = 0; i < 8; ++i) lv_cb_fill(ix + i * (sw + 1), y, sw, h, i < lit ? CB_VALUE : CB_SEGOFF);
}
static void lv_cb_bar(int x, int y, const char *label, const char *value, int lit, bool box)
{
    const int w = 68, h = 22;
    lv_cb_fill(x, y, w, h, CB_PLATE); lv_cb_frame(x, y, w, h, CB_KEY);
    lv_cb_text(x + 3, y + 3, label, CB_KEY);
    const int vw = lv_cb_tw(value), vx = x + w - 3 - vw, ty = y + 3;
    if (box) { lv_cb_r7[lv_cb_n7++] = {vx - 1, ty - 1, vx + vw + 1, ty + 8}; lv_cb_fill(vx - 1, ty - 1, vw + 2, 9, CB_VALUE); lv_cb_text(vx, ty, value, CB_WHITE); }
    else lv_cb_text(vx, ty, value, CB_VALUE);
    lv_cb_meter(x + 3, y + 12, w - 6, 5, lit);
}
static void lv_cb_btn(int x, int y, const char *label, const char *value, bool on, int w = 39)   /* v1.2.32: w 80 = wide EXIT */
{
    const int h = 34;
    lv_cb_r7[lv_cb_n7++] = {x + 3, y + 12, x + w - 3, y + h - 3};
    lv_cb_fill(x, y, w, h, CB_PLATE); lv_cb_frame(x, y, w, h, CB_KEY);
    lv_cb_text(x + (w - lv_cb_tw(label)) / 2, y + 3, label, CB_KEY);
    const int by = y + 12, bh = h - 15, bx = x + 3, bw = w - 6;
    lv_cb_fill(bx, by, bw, bh, on ? 0xde92ff : 0x202020); lv_cb_frame(bx, by, bw, bh, on ? 0xffffff : 0x606060);
    lv_cb_text(bx + (bw - lv_cb_tw(value)) / 2, by + (bh - 7) / 2, value, on ? 0xffffff : 0xb0b0b0);
}
static int lv_cb_lit(int pct) { const int n = (8 * pct + 50) / 100; return n < 1 ? 1 : n; }
static void lv_cb_panel_draw(int slot)
{
    lv_cb_g_t = LV_CB_REINK_T[slot]; lv_cb_n7 = 0;
    const LvCbSet &s = lv_cb_set; char b[8];
    lv_cb_fill(LV_CB_PX0, LV_CB_PY0, LV_CB_PW, LV_CB_PH, CB_PLATE); lv_cb_frame(LV_CB_PX0, LV_CB_PY0, LV_CB_PW, LV_CB_PH, CB_KEY);
    lv_cb_bar(46, 221, "CONTRST", LV_CB_CON_NAME[lv_cb_contrast & 3], LV_CB_CON_LIT[lv_cb_contrast & 3], true);   /* v1.2.32: was RADAR */
    lv_cb_bar(46, 244, "SLEEP", LV_CB_SLEEP_NAME[s.sleep], s.sleep ? s.sleep * 2 + 1 : 1, false);
    snprintf(b, sizeof b, "%d%%", s.bri); lv_cb_bar(46, 267, "BRIGHT", b, lv_cb_lit(s.bri), false);
    lv_cb_btn(116, 221, "RECAL", "TOUCH", true);                    /* was CHIME */
    lv_cb_btn(157, 221, "ROTATE", LV_FLIP_NAME[lv_flip ? 1 : 0], true);   /* was TIME */
    lv_cb_btn(116, 256, "EXIT", lv_cb_has_launcher ? "LNCHR" : "OFF", true, 80);   /* v1.2.32: wide, over the old BAR + EXIT slots */
}
/* v1.2.32 EXIT confirm box (out/cyd-controlbot-exit-confirm): 184 x 66 over the face, same plate / key frame / value-box style */
static const LvRect LV_CB_CONF = {28, 110, 211, 175};
static const LvRect LV_CB_CONF_BTN[2] = {{36, 129, 115, 168}, {124, 129, 203, 168}};   /* OFF, LAUNCHER */
static void lv_cb_confirm_row(uint16_t *row, int y, int slot)   /* one scanline of the box into row[0..239] (scanline path, no heap) */
{
    if (y < LV_CB_CONF.y0 || y > LV_CB_CONF.y1) return;
    lv_cb_g_t = LV_CB_REINK_T[slot]; lv_cb_n7 = 0;
    const LvCbRect pc = lv_cb_clip; lv_cb_clip = {LV_CB_CONF.x0, LV_CB_CONF.y0, LV_CB_CONF.x1 + 1, LV_CB_CONF.y1 + 1};
    lv_cb_rowout = row; lv_cb_rowy = y;
    const int x = LV_CB_CONF.x0, w = LV_CB_CONF.x1 - x + 1;
    lv_cb_fill(x, LV_CB_CONF.y0, w, LV_CB_CONF.y1 - LV_CB_CONF.y0 + 1, CB_PLATE); lv_cb_frame(x, LV_CB_CONF.y0, w, LV_CB_CONF.y1 - LV_CB_CONF.y0 + 1, CB_KEY);
    lv_cb_text(x + (w - lv_cb_tw("ARE YOU SURE?")) / 2, LV_CB_CONF.y0 + 5, "ARE YOU SURE?", CB_KEY);
    static const char *const nm[2] = {"OFF", "LAUNCHER"};
    for (int k = 0; k < 2; ++k) {
        const LvRect &R = LV_CB_CONF_BTN[k]; const int bw = R.x1 - R.x0 + 1, bh = R.y1 - R.y0 + 1;
        lv_cb_fill(R.x0, R.y0, bw, bh, CB_PLATE); lv_cb_frame(R.x0, R.y0, bw, bh, CB_KEY);
        const int ix = R.x0 + 3, iy = R.y0 + 3, iw = bw - 6, ih = bh - 6;
        lv_cb_r7[lv_cb_n7++] = {ix, iy, ix + iw, iy + ih};
        lv_cb_fill(ix, iy, iw, ih, CB_VALUE); lv_cb_frame(ix, iy, iw, ih, CB_WHITE);
        lv_cb_text(ix + (iw - lv_cb_tw(nm[k])) / 2, iy + (ih - 7) / 2, nm[k], CB_WHITE);
    }
    lv_cb_rowout = nullptr; lv_cb_rowy = -1; lv_cb_clip = pc;
}
static int lv_cb_pan_fails = 0;
static bool lv_cb_panel_build(int slot)
{
#ifdef LV_SIM_CB_NOHEAP
    if (!lv_cb_pan && getenv("LV_SIM_CB_NOHEAP")) { ++lv_cb_pan_fails; return false; }   /* host: replay the device malloc failure */
#endif
    if (!lv_cb_pan && !lv_heap_hold) lv_cb_pan = (uint16_t *)malloc(LV_CB_PW * LV_CB_PH * 2);   /* v1.2.28: not while the radio inits */
    if (!lv_cb_pan) { ++lv_cb_pan_fails; return false; }
    lv_cb_panel_draw(slot);
    lv_cb_pan_slot = slot; lv_cb_panel_dirty = false;
    return true;
}
/* one scanline y (LV_CB_PY0..+PH) of the live panel into row[0..239]; ~1 full panel draw per row, used only without lv_cb_pan */
static void lv_cb_panel_row(uint16_t *row, int y, int slot)
{
    lv_cb_rowout = row; lv_cb_rowy = y;
    lv_cb_panel_draw(slot);
    lv_cb_rowout = nullptr; lv_cb_rowy = -1;
}
static void lv_cb_panel_free(void) { free(lv_cb_pan); lv_cb_pan = nullptr; lv_cb_pan_slot = -1; }

/* ---- sound: a tiny note sequencer (hardware hook in lv_ui.cpp; the sim logs it) ---- */
struct LvCbNote { uint16_t hz, ms; };
static const LvCbNote LV_CB_T_BEEP[] = {{2000, 80}, {0, 0}};
static const LvCbNote LV_CB_T_8BIT[] = {{1319, 60}, {1568, 60}, {2093, 90}, {0, 0}};
static const LvCbNote LV_CB_T_SIREN[] = {{800, 40}, {1000, 40}, {1200, 40}, {1400, 40}, {1600, 40}, {1400, 40}, {1200, 40}, {1000, 40}, {0, 0}};
static const LvCbNote *const LV_CB_TONES[LV_CB_NTONE] = {LV_CB_T_BEEP, LV_CB_T_8BIT, LV_CB_T_SIREN};
static const LvCbNote *lv_cb_snd = nullptr; static uint32_t lv_cb_snd_t = 0; static int lv_cb_snd_hz = -1;
static void lv_cb_out(int hz) { if (hz != lv_cb_snd_hz) { lv_cb_snd_hz = hz; if (lv_cb_tone_hook) lv_cb_tone_hook(hz, lv_cb_set.vol); } }
static void lv_cb_play(void) { if (!lv_cb_set.vol) return; lv_cb_snd = LV_CB_TONES[lv_cb_set.tone]; lv_cb_snd_t = lv_now; lv_cb_out(lv_cb_snd->hz); }
static void lv_cb_sound_tick(uint32_t now)
{
    if (!lv_cb_snd) return;
    while (lv_cb_snd->ms && (int32_t)(now - lv_cb_snd_t) >= lv_cb_snd->ms) { lv_cb_snd_t += lv_cb_snd->ms; ++lv_cb_snd; }
    if (!lv_cb_snd->ms) { lv_cb_snd = nullptr; lv_cb_out(0); return; }
    lv_cb_out(lv_cb_snd->hz);
}
static void lv_cb_alert_chime(void) { if (lv_cb_set.chime) lv_cb_play(); }   /* lv_event(alert): new alert find / attack */

/* ---- apply + save ---- */
static void lv_cb_apply(void)   /* push settings into the firmware state they drive */
{
    LvCbSet &s = lv_cb_set;
    if (s.scan >= LV_CB_NSCAN) s.scan = 0; if (s.vol > 100) s.vol = 40; s.vol -= s.vol % 10;
    if (s.bri < 10 || s.bri > 100) s.bri = 80; s.bri -= s.bri % 10; if (s.chime > 1) s.chime = 1; if (s.time > 1) s.time = 0;
    if (s.bar >= LV_CB_NBAR) s.bar = 3; if (s.tone >= LV_CB_NTONE) s.tone = 0; if (s.sleep >= LV_CB_NSLEEP) s.sleep = 0;
    lv_rain = s.scan != 2; lv_rainmode = s.scan == 1 ? 1 : 0;   /* SCAN: GIBSON radar code rain (old RAIN + RAIN MODE chips) */
    if (lv_cb_bright_hook) lv_cb_bright_hook(s.bri);
}
static void lv_cb_changed(void) { lv_cb_apply(); if (lv_cb_save_hook) lv_cb_save_hook(lv_cb_set); lv_cb_panel_dirty = true; }

/* SLEEP: GPIO21 off after the idle timeout; any touch wakes; first wake-tap is eaten. */
static void lv_cb_blset(int pct) { if (lv_cb_bright_hook) lv_cb_bright_hook(pct); }
static void lv_cb_finger(bool down)
{
    if (lv_cb_slp == 1 && down) { lv_cb_blset(lv_cb_set.bri); lv_cb_slp = 2; }
    if (down && !lv_cb_slp) lv_cb_idle_t = lv_now;
}
static bool lv_cb_eat(void)
{
    if (lv_cb_slp == 1) { lv_cb_blset(lv_cb_set.bri); lv_cb_slp = 2; }
    if (lv_cb_slp != 2) return false;
    lv_cb_slp = 0; lv_cb_idle_t = lv_now; return true;
}
static void lv_cb_idle_tick(uint32_t now)
{
    if (lv_cb_exit_t && (int32_t)(now - lv_cb_exit_t) >= 250) {
        lv_cb_exit_t = 0;
        if (lv_cb_exit_hook) lv_cb_exit_hook(); else lv_print("CONTROLbot EXIT -> %s (SIM: no hardware)", lv_cb_exit_mode && lv_cb_has_launcher ? "LAUNCHER" : "POWER OFF");
    }
    if (!lv_cb_idle_t) { lv_cb_idle_t = now ? now : 1; return; }
    const uint32_t ms = LV_CB_SLEEP_MS[lv_cb_set.sleep];
    if (ms && !lv_cb_slp && (int32_t)(now - lv_cb_idle_t) >= (int32_t)ms) { lv_cb_slp = 1; lv_cb_blset(0); }
}
