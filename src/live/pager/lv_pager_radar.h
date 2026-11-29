/* MOCK ONLY (2026-11-28, RADARbot, sim-only, NOT in any bin, no radio code): 7th pager page + mode subscreen.
 * Off by default: LV_MOCK_RADARBOT is 0, so firmware and v1.2.31 renders are byte-identical (every hook compiles away).
 * RADARbot is a PASSIVE, receive-only signal-strength monitor. This file only DRAWS: every blip, dBm figure, distance and
 * list row below is generated SAMPLE art (EX.DATA); nothing here reads or drives a radio.
 *
 * MAIN page: the locked pager board (pins, coil, bezel, banner, pips) + the standard CYD-17 typed panel ("> RADARbot ...").
 *   The chip face is the SAME 110x110 chip-plate art (blob 2) every bot uses, painted ONE flat solid Blaze Pink #FF1F8E
 *   (no shading, gradient or shine), the art's black eye sockets kept, with the same pager code rain (lv_pg_rain_row) in purple.
 *   Bezel / pins / ring stay grey.
 * SUBSCREEN (tap the chip; the banner Stripe-Slot back returns, same as LOGbot's subscreen): identical board; the centre
 *   square (65,88)-(174,197) never moves or resizes and shows the selected mode (sweep / Finder / nearest list / BLE track)
 *   with purple rain behind it. The sweep beam, range rings and blips use the live Color UI accent
 *   (lv_theme_at / lv_rs_ink) and recolour on every theme, including multi-colour ones; nothing in the sweep is hardcoded. The lower typed home panel is replaced by LOGbot-style control chips (RADAR / FIND / LIST /
 *   TRACK) plus a short per-mode status line and an EX.DATA tag. Tapping a chip switches the mode; only the square content
 *   changes. Ink is the live theme (lv_theme_at). Host float trig (a firmware port would use the existing LUTs). */
#pragma once
/* v1.2.32 firmware port: LV_RS_SAMPLE 0 (firmware) = blips, list, Finder and TRACK read the REAL Wi-Fi + BLE scan results (lv_f[],
 * RSSI from the radio's passive/active scan; up to 8 strongest), the sub auto-scans while it is open (same 8 s / 20 s law as LOGbot),
 * and no EX.DATA tag is drawn. LV_RS_SAMPLE 1 (host sim gate only) = the locked mock's sample art, pixel-for-pixel. Receive-only:
 * nothing here transmits anything beyond the normal scan the rest of the firmware already runs. */
#if LV_MOCK_RADARBOT
#include <math.h>
#ifndef LV_RS_SAMPLE
#define LV_RS_SAMPLE 0
#endif
static uint32_t lv_rs_t0 = 0, lv_rs_tap_t = 0; static int lv_rs_tapx = -1, lv_rs_tapy = -1;
enum { LV_RS_RADAR = 0, LV_RS_FIND, LV_RS_LIST, LV_RS_TRACK, LV_RS_NMODE };
static int lv_rs_mode = LV_RS_RADAR;
static uint32_t lv_rs_flash_t = 0; static int lv_rs_flash_id = -1;
static int lv_rs_lock = LV_RS_SAMPLE ? 5 : 0;   /* SAMPLE: default tracked tag = JBL-FLIP; real: index into this frame (from lv_rs_lock_mac) */
static uint8_t lv_rs_lock_mac[6]; static bool lv_rs_lock_have = false;   /* real: the device picked in LIST (by MAC, survives re-sorts) */
static int lv_rs_prev_dbm = -127, lv_rs_trend = 0; static uint32_t lv_rs_seen_seq = 0;   /* real: Finder CLOSER / FARTHER from the last two scans */
#define LV_RS_HIST 48
static int8_t lv_rs_hist[LV_RS_HIST]; static int lv_rs_hist_i = 0, lv_rs_hist_n = 0; static uint32_t lv_rs_hist_t = 0;
static inline bool lv_rs_active(void) { return lv_rs_on && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_RADAR; }
static void lv_rs_enter(void) { lv_rs_on = true; lv_rs_t0 = lv_now; lv_rs_mode = LV_RS_RADAR; lv_rs_flash_id = -1; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true; }
static void lv_rs_leave(void) { lv_rs_on = false; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true; }

#define LV_RS_BLAZE_PINK 0xFF1F8E   /* "Blaze Pink": one flat solid face colour (hot pink, the pink sibling of BLAZE ORANGE #FF6D00) */
#define LV_RS_SWEEP_MS 2600
#define LV_RS_R 50.f                /* full face: the mode chips now live in the lower panel, so the square can use all 110 px */
#define LV_RS_NB 8
struct LvRsBlip { float a0, r0, w, rv, rk, ph; };
static const LvRsBlip LV_RS_B[LV_RS_NB] = {
    { 0.55f, 0.30f,  0.030f, 0.030f, 0.9f, 0.0f }, { 1.70f, 0.52f, -0.045f, 0.040f, 0.7f, 1.3f },
    { 2.60f, 0.78f,  0.020f, 0.050f, 0.5f, 2.1f }, { 3.55f, 0.40f,  0.060f, 0.030f, 1.1f, 0.7f },
    { 4.30f, 0.66f, -0.025f, 0.045f, 0.8f, 3.0f }, { 5.20f, 0.22f, -0.070f, 0.020f, 1.3f, 4.1f },
    { 5.95f, 0.88f,  0.015f, 0.040f, 0.6f, 5.0f }, { 1.05f, 0.92f, -0.020f, 0.030f, 0.4f, 2.7f },
};
static const char *const LV_RS_NM[LV_RS_NB] = { "CAFE-5G", "XFINITY", "LOBBY-AP", "HP-PRINT", "NETGEAR", "JBL-FLIP", "ATT-X2", "SAMSUNG" };
static const int LV_RS_BLE[LV_RS_NB] = { 0, 0, 0, 0, 0, 1, 0, 1 };   /* SAMPLE kinds */
static const char *const LV_RS_MLAB[LV_RS_NMODE] = { "RADAR", "FIND", "LIST", "TRACK" };
/* mode chips live in the LOWER panel, same x as LOGbot's 4 filter chips, taller. Drawn rects == tap rects. */
static const LvRect LV_RS_TAB[LV_RS_NMODE] = {
    { 49, 240,  82, 285 }, { 86, 240, 119, 285 }, { 123, 240, 156, 285 }, { 160, 240, 193, 285 }
};
static const float LV_RS_2PI = 6.2831853f;
struct LvRsFrame { uint32_t key; int nb; char nm[LV_RS_NB][9]; uint8_t ble[LV_RS_NB]; uint8_t mac[LV_RS_NB][6]; float sw; float bx[LV_RS_NB], by[LV_RS_NB], ba[LV_RS_NB], br[LV_RS_NB]; float since[LV_RS_NB]; int dbm[LV_RS_NB]; int near; int ord[LV_RS_NB]; int walk; };
static LvRsFrame lv_rs_f = { 0xFFFFFFFFu, 0 };
static int lv_rs_dist_m(int dbm)
{
    int m = (int)(powf(10.f, (float)(-40 - dbm) / 25.f) + 0.5f);
    if (m < 1) m = 1; if (m > 99) m = 99; return m;
}
#if !LV_RS_SAMPLE
/* v1.2.32: one frame from the REAL scan results. Bearing is not measurable with one antenna, so each device keeps a fixed
 * bearing from its MAC (stable across scans); range ring = its live RSSI (same dBm law the mock used, inverted). */
static void lv_rs_calc_real(uint32_t t)
{
    (void)t;
    int pick[LV_RS_NB]; int n = 0;
    for (int i = 0; i < lv_nf; ++i) {   /* strongest LV_RS_NB finds, any kind */
        int j = n < LV_RS_NB ? n++ : LV_RS_NB;
        if (j == LV_RS_NB) { if (lv_f[i].rssi <= lv_f[pick[LV_RS_NB - 1]].rssi) continue; j = LV_RS_NB - 1; }
        while (j > 0 && lv_f[pick[j - 1]].rssi < lv_f[i].rssi) { pick[j] = pick[j - 1]; --j; }
        pick[j] = i;
    }
    lv_rs_f.nb = n;
    int best = 0, bestd = -999, lock = -1;
    for (int k = 0; k < n; ++k) {
        const LvFind &f = lv_f[pick[k]];
        if (f.name[0]) snprintf(lv_rs_f.nm[k], sizeof lv_rs_f.nm[k], "%.8s", f.name);
        else snprintf(lv_rs_f.nm[k], sizeof lv_rs_f.nm[k], "%02X%02X%02X", f.mac[3], f.mac[4], f.mac[5]);
        lv_rs_f.ble[k] = f.kind == LV_K_BLE; memcpy(lv_rs_f.mac[k], f.mac, 6);
        uint32_t h = 2166136261u; for (int b = 0; b < 6; ++b) h = (h ^ f.mac[b]) * 16777619u;
        const float a = (float)(h % 6283u) * 0.001f;
        int dbm = f.rssi; if (dbm > -30) dbm = -30; if (dbm < -95) dbm = -95;
        float r = (float)(-dbm - 35) * 0.92f / 58.f; if (r < 0.08f) r = 0.08f; if (r > 0.96f) r = 0.96f;
        lv_rs_f.ba[k] = a; lv_rs_f.br[k] = r;
        lv_rs_f.bx[k] = 54.5f + LV_RS_R * r * sinf(a); lv_rs_f.by[k] = 54.5f - LV_RS_R * r * cosf(a);
        float d = lv_rs_f.sw - a; d = fmodf(d + 4.f * LV_RS_2PI, LV_RS_2PI);
        lv_rs_f.since[k] = d;
        lv_rs_f.dbm[k] = f.rssi;
        if (f.rssi > bestd) { bestd = f.rssi; best = k; }
        lv_rs_f.ord[k] = k;   /* pick[] is already strongest first */
        if (lv_rs_lock_have && !memcmp(f.mac, lv_rs_lock_mac, 6)) lock = k;
    }
    lv_rs_f.near = best;
    lv_rs_lock = lock >= 0 ? lock : best;   /* nothing picked (or it went away): follow the strongest */
    lv_rs_f.walk = n ? lv_rs_f.dbm[lv_rs_lock] : -127;
    if (lv_scan_seq != lv_rs_seen_seq) {   /* a scan landed: trend for CLOSER / FARTHER */
        lv_rs_seen_seq = lv_scan_seq;
        if (n && lv_rs_prev_dbm > -127) lv_rs_trend = lv_rs_f.walk - lv_rs_prev_dbm;
        lv_rs_prev_dbm = lv_rs_f.walk;
        lv_pg_dirty = true;
    }
    if (n && (t - lv_rs_hist_t >= 80u || lv_rs_hist_n == 0)) {   /* TRACK sparkline: the picked device's live RSSI */
        lv_rs_hist_t = t;
        int dbm = lv_rs_f.walk; if (dbm > -30) dbm = -30; if (dbm < -95) dbm = -95;
        lv_rs_hist[lv_rs_hist_i] = (int8_t)dbm;
        lv_rs_hist_i = (lv_rs_hist_i + 1) % LV_RS_HIST;
        if (lv_rs_hist_n < LV_RS_HIST) ++lv_rs_hist_n;
    }
}
#endif
static void lv_rs_calc(void)
{
    const uint32_t t = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    if (lv_rs_f.key == t + 1u) return;
    lv_rs_f.key = t + 1u;
    const float ts = (float)t * 0.001f;
    lv_rs_f.sw = fmodf((float)(t % LV_RS_SWEEP_MS) * (LV_RS_2PI / (float)LV_RS_SWEEP_MS), LV_RS_2PI);
#if !LV_RS_SAMPLE
    lv_rs_calc_real(t);
    return;
#endif
    lv_rs_f.nb = LV_RS_NB;
    for (int i = 0; i < LV_RS_NB; ++i) { snprintf(lv_rs_f.nm[i], sizeof lv_rs_f.nm[i], "%s", LV_RS_NM[i]); lv_rs_f.ble[i] = (uint8_t)LV_RS_BLE[i]; }
    int best = 0, bestd = -999;
    for (int i = 0; i < LV_RS_NB; ++i) {
        const LvRsBlip &b = LV_RS_B[i];
        float a = fmodf(b.a0 + b.w * ts + 40.f * LV_RS_2PI, LV_RS_2PI);
        float r = b.r0 + b.rv * sinf(ts * b.rk + b.ph); if (r < 0.08f) r = 0.08f; if (r > 0.96f) r = 0.96f;
        lv_rs_f.ba[i] = a; lv_rs_f.br[i] = r;
        lv_rs_f.bx[i] = 54.5f + LV_RS_R * r * sinf(a); lv_rs_f.by[i] = 54.5f - LV_RS_R * r * cosf(a);
        float d = lv_rs_f.sw - a; d = fmodf(d + 4.f * LV_RS_2PI, LV_RS_2PI);
        lv_rs_f.since[i] = d;
        lv_rs_f.dbm[i] = -(35 + (int)(r / 0.92f * 58.f));
        if (lv_rs_f.dbm[i] > bestd) { bestd = lv_rs_f.dbm[i]; best = i; }
        lv_rs_f.ord[i] = i;
    }
    lv_rs_f.near = best;
    for (int i = 1; i < LV_RS_NB; ++i) {   /* nearest list: strongest first */
        int v = lv_rs_f.ord[i], j = i;
        while (j > 0 && lv_rs_f.dbm[lv_rs_f.ord[j - 1]] < lv_rs_f.dbm[v]) { lv_rs_f.ord[j] = lv_rs_f.ord[j - 1]; --j; }
        lv_rs_f.ord[j] = v;
    }
    /* Finder walk: an 8 s approach / recede, plus a little noise — SAMPLE "walking toward a device", not a live reading */
    {
        const float ph = fmodf(ts, 8.f);
        const float walk = ph < 4.f ? ph * 0.25f : 1.f - (ph - 4.f) * 0.25f;
        int dbm = (int)lroundf(-90.f + walk * 55.f + 2.5f * sinf(ts * 3.1f));
        if (dbm > -32) dbm = -32; if (dbm < -95) dbm = -95;
        lv_rs_f.walk = dbm;
    }
    if (t - lv_rs_hist_t >= 80u || lv_rs_hist_n == 0) {
        lv_rs_hist_t = t;
        const float hts = (float)t * 0.001f;
        int dbm = lv_rs_f.dbm[lv_rs_lock] + (int)lroundf(6.f * sinf(hts * 0.9f) + 2.5f * sinf(hts * 2.3f));
        if (dbm > -30) dbm = -30; if (dbm < -95) dbm = -95;
        lv_rs_hist[lv_rs_hist_i] = (int8_t)dbm;
        lv_rs_hist_i = (lv_rs_hist_i + 1) % LV_RS_HIST;
        if (lv_rs_hist_n < LV_RS_HIST) ++lv_rs_hist_n;
    }
}
static inline uint16_t lv_rs_ink(int role, int x, int y)
{
    return lv_c17_role_px(role, lv_theme_at(lv_theme, x, y));
}
static void lv_rs_text35(uint16_t *row, int y, int x, int gy, const char *s, uint16_t c)
{
    if (y < gy - 1 || y > gy + 5) return;
    /* skip the black keyline when the ink itself is black (reverse-video list row): the halo smeared the glyphs */
    for (int pass = (c == 0 ? 1 : 0); pass < 2; ++pass)
        for (int i = 0; s[i]; ++i) {
            int uc = (unsigned char)s[i]; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) continue;
            const uint16_t g = LV_F35[uc - 32];
            for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
                const int px = x + i * 4 + cc, py = gy + bb;
                if (pass == 0) { if (y >= py - 1 && y <= py + 1) { for (int ox = -1; ox <= 1; ++ox) { const int qx = px + ox; if (qx >= LV_PG_FX_X0 + 2 && qx < LV_PG_FX_X0 + LV_PG_FX_S - 2 && (ox == 0 || y == py)) row[qx] = 0; } } }
                else if (y == py) row[px] = c;
            }
        }
}
static void lv_rs_flat_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    const int X0 = LV_PG_FX_X0;
    if (fr) memcpy(row + X0, fr, LV_PG_FACE_S * 2);
    const uint16_t pink = lv_hex(LV_RS_BLAZE_PINK);
    for (int lx = 0; lx < LV_PG_FACE_S; ++lx) if (row[X0 + lx] != 0) row[X0 + lx] = pink;
    const uint16_t pal[3] = { lv_hex(0xE9C6FF), lv_hex(0xA24BFF), lv_hex(0x3B0C78) };
    lv_pg_rain_row(row, y, pal, 1, LV_PG_RADAR);
}
/* shared: fill + purple rain + a slight darken. The square size/position never changes. Rim + tabs are painted last. */
static void lv_rs_bg_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0;
    const uint16_t fill = lv_rgb(3, 5, 9);
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = fill;
    const uint16_t pal[3] = { lv_hex(0xE9C6FF), lv_hex(0xA24BFF), lv_hex(0x3B0C78) };
    lv_pg_rain_row(row, y, pal, 0, LV_PG_RADAR);
    /* radar keeps more rain (8/16); typography modes darken it further so the meter / list / sparkline read */
    const int k = (lv_rs_mode == LV_RS_RADAR) ? 8 : 5;
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) if (row[x] != fill) row[x] = lv_mix(fill, row[x], k, 16);
}
static void lv_rs_rim_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    if (ly < 2 || ly > LV_PG_FX_S - 3) {
        for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = lv_rs_ink((ly == 0 || ly == LV_PG_FX_S - 1) ? C17_T1 : C17_MID, x, y);
    } else {
        row[X0] = row[X0 + LV_PG_FX_S - 1] = lv_rs_ink(C17_T1, X0, y);
        row[X0 + 1] = row[X0 + LV_PG_FX_S - 2] = lv_rs_ink(C17_MID, X0 + 1, y);
    }
}
/* lower-panel chips: same recipe as LOGbot (D-grey frame, black well, theme-ink when selected, 160 ms invert flash). */
static void lv_rs_btn(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash)
{
    const uint16_t fr = lv_rgb(41, 52, 66);
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        const int o = (x == x0 || x == x1 || y == y0 || y == y1);
        uint16_t c = o ? fr : lv_rgb(0, 0, 0);
        if (lit && o) c = lv_rs_ink(C17_HOT, x, y);
        else if (lit && !o) c = lv_rs_ink(C17_T1, x, y);
        if (flash) c = lv_hi(c);
        const int bx = x - LV_CB_PX0, by = y - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
    if (!lab) return;
    const int lw = (int)strlen(lab) * 6 - 1, cx = (x0 + x1 - lw) / 2, cy = (y0 + y1 - 6) / 2;
    for (const char *p = lab; *p; ++p) lv_c17_char(cx + (int)(p - lab) * 6, cy, *p, lit ? C17_LEAD : C17_BODY, lit ? C17_T1 : C17_NONE, C17_NONE);
}
static int lv_rs_track_dbm(void)
{
    const uint32_t t = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    const float ts = (float)t * 0.001f;
#if !LV_RS_SAMPLE
    (void)ts; return lv_rs_f.nb ? lv_rs_f.dbm[lv_rs_lock] : -127;   /* real: the live reading, no wobble */
#endif
    int dbm = lv_rs_f.dbm[lv_rs_lock] + (int)lroundf(6.f * sinf(ts * 0.9f) + 2.5f * sinf(ts * 2.3f));
    if (dbm > -30) dbm = -30; if (dbm < -95) dbm = -95; return dbm;
}
static void lv_rs_panel_render(void)
{
    lv_rs_calc();
    for (int by = 0; by < LV_CB_PH; ++by) {   /* same accent plate frame the typist panel uses, so the chrome stays */
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    const int PX0 = LV_CB_PX0;
    char st[28] = "";
    /* 16 glyphs max: EX.DATA starts at PX0+104, status at PX0+6, 6 px advance. Mode name is already on the lit chip. */
    if (!lv_rs_f.nb) snprintf(st, sizeof st, "%s", lv_job != LV_J_NONE ? "SCANNING" : (lv_scan_failed ? "SCAN FAILED" : "NO SIGNAL"));   /* real: nothing heard yet */
    else if (lv_rs_mode == LV_RS_FIND) snprintf(st, sizeof st, "%s  %d", lv_rs_f.nm[lv_rs_lock], lv_rs_f.walk);
    else if (lv_rs_mode == LV_RS_LIST) { const int id = lv_rs_f.ord[0]; snprintf(st, sizeof st, "%s  %d", lv_rs_f.nm[id], lv_rs_f.dbm[id]); }
    else if (lv_rs_mode == LV_RS_TRACK) snprintf(st, sizeof st, "%s  %d", lv_rs_f.nm[lv_rs_lock], lv_rs_track_dbm());
    else snprintf(st, sizeof st, "%d DEV  %d DBM", lv_rs_f.nb, lv_rs_f.dbm[lv_rs_f.near]);
    st[16] = 0;
    for (int i = 0; st[i]; ++i) lv_c17_char(PX0 + 6 + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
#if LV_RS_SAMPLE
    const char *EX = "EX.DATA";   /* sample art only: real readings carry no EX.DATA tag */
    for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
#endif
    for (int i = 0; i < LV_RS_NMODE; ++i) {
        const int flash = (lv_rs_flash_id == i && (int32_t)(lv_rs_flash_t - lv_now) > 0);
        lv_rs_btn(LV_RS_TAB[i].x0, LV_RS_TAB[i].y0, LV_RS_TAB[i].x1, LV_RS_TAB[i].y1, LV_RS_MLAB[i], lv_rs_mode == i, flash);
    }
}
static void lv_rs_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH || !lv_c17_bufp) return;
    if (y == LV_CB_PY0) lv_rs_panel_render();   /* rebuild once per frame, on the first panel row */
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
static void lv_rs_radar_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const float cy = 54.5f, sw = lv_rs_f.sw;
    for (int lx = 2; lx < LV_PG_FX_S - 2; ++lx) {
        const int x = X0 + lx;
        const float dx = (float)lx - 54.5f, dy = (float)ly - cy, d = sqrtf(dx * dx + dy * dy);
        if (d > LV_RS_R + 0.5f) continue;
        const uint16_t inkH = lv_rs_ink(C17_HOT, x, y), inkM = lv_rs_ink(C17_MID, x, y);
        float ang = atan2f(dx, -dy); if (ang < 0.f) ang += LV_RS_2PI;
        float dl = sw - ang; dl = fmodf(dl + 4.f * LV_RS_2PI, LV_RS_2PI);
        if (dl < 2.2f && d < LV_RS_R) {
            const float k = 1.f - dl / 2.2f; const int a = (int)(k * k * 9.f);
            if (a > 0) row[x] = lv_mix(row[x], inkM, a, 16);
        }
        if (dl < 0.045f + 0.5f / (d + 6.f) && d < LV_RS_R) row[x] = lv_rs_ink(C17_LEAD, x, y);   /* beam: live theme, never a hardcoded colour */
        else if (dl > 6.283f - 0.02f) row[x] = lv_rs_ink(C17_LEAD, x, y);
        const int rd = (int)(d + 0.5f);
        if (rd == 50) row[x] = lv_mix(row[x], inkH, 15, 16);
        else if ((rd == 34 || rd == 17) && ((lx + ly) & 1) == 0) row[x] = lv_mix(row[x], inkH, 14, 16);
        if ((lx == 54 || lx == 55 || ly == 54 || ly == 55) && ((lx + ly) & 3) < 2 && d < 49.5f && dl > 0.06f) row[x] = lv_mix(row[x], inkM, 10, 16);
    }
    /* v1.2.32 fix (Mobandy 2026-11-29 3:09 PM ET: "hard to track the pings"): pings are BIGGER (core radius 2.6/1.9/1.3 -> 3.4/2.8/2.2, ring 1 px, so the NEAREST bracket (h 5) still sits clear)
     * and BRIGHTER (core is the theme LEAD ink lifted toward white, never below 11/16 strength as it ages, was 5/16), and they sit
     * ON TOP of the rain: pass 0 cuts a 1.5 px dark keyline around every ping so the rain glyphs never show through it, pass 1 paints
     * ring + core opaque over that. Rain, sweep, rings, brackets and text are unchanged. */
    for (int pass = 0; pass < 2; ++pass)
    for (int i = 0; i < lv_rs_f.nb; ++i) {
        const float bx = lv_rs_f.bx[i], by = lv_rs_f.by[i], since = lv_rs_f.since[i];
        const float dyb = (float)ly - by; if (dyb < -10.f || dyb > 10.f) continue;
        const float rb = lv_rs_f.dbm[i] > -52 ? 3.4f : (lv_rs_f.dbm[i] > -68 ? 2.8f : 2.2f);
        const float fade = 1.f - since / LV_RS_2PI * 0.88f;
        const int a = 11 + (int)(fade * 5.f + 0.5f);              /* 11..16 of 16: an old ping dims a little, never into the rain */
        const int wk = since < 1.0f ? (int)((1.f - since) * 8.f) + 4 : 4;   /* white lift: a fresh hit flares, then holds at 4/16 */
        const float ringr = since < 1.0f ? 2.f + since * 9.f : -1.f;
        for (int lx = (int)bx - 11; lx <= (int)bx + 11; ++lx) {
            if (lx < 2 || lx >= LV_PG_FX_S - 2) continue;
            const float dx = (float)lx - bx, d = sqrtf(dx * dx + dyb * dyb);
            const int x = X0 + lx;
            const float cr = sqrtf((lx - 54.5f) * (lx - 54.5f) + (ly - cy) * (ly - cy)); if (cr > LV_RS_R + 0.5f) continue;
            if (pass == 0) { if (d <= rb + 2.5f) row[x] = lv_mix(row[x], lv_rgb(0, 0, 0), 14, 16); continue; }
            const uint16_t bg = lv_rgb(0, 0, 0);
            if (d <= rb) row[x] = lv_mix(bg, lv_mix(lv_rs_ink(C17_LEAD, x, y), lv_hex(0xFFFFFF), wk, 16), a, 16);
            else if (d <= rb + 1.0f) row[x] = lv_mix(bg, lv_rs_ink(C17_HOT, x, y), a, 16);
            else if (ringr > 0.f && fabsf(d - ringr - rb) < 0.7f) row[x] = lv_mix(row[x], lv_rs_ink(C17_LEAD, x, y), 6 + (int)((1.f - since) * 10.f), 16);
        }
        if (pass == 0) continue;
        if (i == lv_rs_f.near) {
            const int ix = (int)(bx + 0.5f), iy = (int)(by + 0.5f), h = 5, ry = ly - iy;
            if (ry == -h || ry == h) { for (int k = 0; k < 3; ++k) { const int xs[2] = { ix - h + k, ix + h - k }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); } }
            else if (ry > -h && ry < h && (ry <= -h + 2 || ry >= h - 2)) { const int xs[2] = { ix - h, ix + h }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); }
        }
    }
    char t[16]; const int dbm = lv_rs_f.dbm[lv_rs_f.near];
    if (lv_rs_f.nb) snprintf(t, sizeof t, "%d DBM", dbm); else snprintf(t, sizeof t, "-- DBM");
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 4, y));
    if (lv_rs_f.nb) snprintf(t, sizeof t, "%d M", lv_rs_dist_m(dbm)); else snprintf(t, sizeof t, "-- M");
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(t), LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 90, y));
    snprintf(t, sizeof t, "%d DEV", lv_rs_f.nb);
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 4, t, lv_rs_ink(C17_TAG, X0 + 4, y));
}
/* Finder: a 14-band hot/cold thermometer that climbs as you "walk" toward the sample target. */
static void lv_rs_find_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const int dbm = lv_rs_f.walk;
    const char *band = dbm > -55 ? "HOT" : (dbm > -75 ? "WARM" : "COLD");
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 5, "FINDER", lv_rs_ink(C17_TAG, X0 + 4, y));
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(band), LV_PG_FX_Y0 + 5, band, dbm > -55 ? lv_hex(LV_RS_BLAZE_PINK) : lv_rs_ink(C17_LEAD, X0 + 80, y));
    const bool have = lv_rs_f.nb > 0;
    lv_rs_text35(row, y, X0 + 46, LV_PG_FX_Y0 + 18, have ? lv_rs_f.nm[lv_rs_lock] : "--", lv_rs_ink(C17_LEAD, X0 + 46, y));
    char t[16]; if (have) snprintf(t, sizeof t, "%d DBM", dbm); else snprintf(t, sizeof t, "-- DBM");
    lv_rs_text35(row, y, X0 + 46, LV_PG_FX_Y0 + 28, t, lv_rs_ink(C17_HOT, X0 + 46, y));
    if (have) snprintf(t, sizeof t, "%d M", lv_rs_dist_m(dbm)); else snprintf(t, sizeof t, "-- M");
    lv_rs_text35(row, y, X0 + 46, LV_PG_FX_Y0 + 38, t, lv_rs_ink(C17_TAG, X0 + 46, y));
    if (have) {
#if LV_RS_SAMPLE
        const uint32_t tt = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
        const int up = ((tt / 1000u) % 8u) < 4u;
#else
        const int up = lv_rs_trend >= 0;   /* real: the last two scans of the picked device */
#endif
        lv_rs_text35(row, y, X0 + 46, LV_PG_FX_Y0 + 86, up ? "CLOSER" : "FARTHER", up ? lv_rs_ink(C17_LEAD, X0 + 46, y) : lv_rs_ink(C17_MID, X0 + 46, y));
    }
    /* 14-band thermometer, left of the readout. Band 13 (top) = HOT. No labels on the bar (they collided with the header). */
    const int nfill = (int)lroundf(((float)(dbm + 95) / 63.f) * 14.f);  /* -95..-32 -> 0..14 */
    const int bx0 = 8, bx1 = 38, by0 = 16, cell = 6;
    if (ly >= by0 && ly < by0 + 14 * cell) {
        const int bi = 13 - (ly - by0) / cell;
        const int in_gap = ((ly - by0) % cell) == (cell - 1);
        if (!in_gap) {
            const int lit = (bi < nfill);
            /* cold (bi 0) = deep purple, mid = magenta, hot (bi 13) = Blaze Pink then white */
            const uint16_t cold = lv_hex(0x3B0C78), mid = lv_hex(0xA24BFF), hot = lv_hex(LV_RS_BLAZE_PINK), wh = lv_hex(0xFFFFFF);
            uint16_t ramp = bi < 7 ? lv_mix(cold, mid, bi, 7) : (bi < 12 ? lv_mix(mid, hot, bi - 7, 5) : lv_mix(hot, wh, bi - 12, 2));
            for (int x = X0 + bx0; x <= X0 + bx1; ++x) {
                if (x == X0 + bx0 || x == X0 + bx1) row[x] = lv_rs_ink(C17_MID, x, y);
                else row[x] = lit ? ramp : lv_mix(row[x], lv_rgb(0, 0, 0), 12, 16);
            }
        }
    }
}
/* Nearest-device list: 8 SAMPLE rows, strongest at the top, reverse-video highlight on row 0. */
static void lv_rs_list_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 5, "NEAREST", lv_rs_ink(C17_TAG, X0 + 4, y));
    lv_rs_text35(row, y, X0 + 76, LV_PG_FX_Y0 + 5, "RSSI", lv_rs_ink(C17_MID, X0 + 76, y));
    const int y0 = 16, pitch = 10;
    if (ly < y0 || ly >= y0 + lv_rs_f.nb * pitch) return;
    const int ri = (ly - y0) / pitch;
    const int gy = LV_PG_FX_Y0 + y0 + ri * pitch + 1;
    const int id = lv_rs_f.ord[ri], hi = (ri == 0);
    if (hi && ly >= y0 + ri * pitch && ly < y0 + (ri + 1) * pitch - 1)
        for (int x = X0 + 3; x <= X0 + LV_PG_FX_S - 4; ++x) row[x] = lv_rs_ink(C17_HOT, x, y);
    char line[20];
    snprintf(line, sizeof line, "%c %-8s", lv_rs_f.ble[id] ? 'B' : 'W', lv_rs_f.nm[id]);
    lv_rs_text35(row, y, X0 + 4, gy, line, hi ? lv_hex(0x000000) : lv_rs_ink(ri < 3 ? C17_LEAD : C17_BODY, X0 + 4, y));
    snprintf(line, sizeof line, "%d", lv_rs_f.dbm[id]);
    const int tx = X0 + LV_PG_FX_S - 6 - 4 * (int)strlen(line);
    lv_rs_text35(row, y, tx, gy, line, hi ? lv_hex(0x000000) : lv_rs_ink(C17_TAG, tx, y));
}
/* BLE tag track: one locked SAMPLE target, live dBm, sparkline of the last ~4 s, pulsing lock ring. */
static void lv_rs_track_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const int id = lv_rs_lock;
    const uint32_t tt = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    const float ts = (float)tt * 0.001f;
#if LV_RS_SAMPLE
    int dbm = lv_rs_f.dbm[id] + (int)lroundf(6.f * sinf(ts * 0.9f) + 2.5f * sinf(ts * 2.3f));
    if (dbm > -30) dbm = -30; if (dbm < -95) dbm = -95;
#else
    (void)ts; const int dbm = lv_rs_track_dbm();   /* real: the picked device's live RSSI */
#endif
    const bool have = lv_rs_f.nb > 0;
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 5, "LOCKED", lv_rs_ink(C17_LEAD, X0 + 4, y));
    lv_rs_text35(row, y, X0 + 56, LV_PG_FX_Y0 + 5, have ? lv_rs_f.nm[id] : "--", lv_rs_ink(C17_HOT, X0 + 56, y));
    char t[16]; if (have) snprintf(t, sizeof t, "%d", dbm); else snprintf(t, sizeof t, "--");
    /* big dBm: draw the 3x5 glyphs twice as wide/tall by stamping them and a 1 px neighbour — keep it a 3x5, just centred */
    const int lw = (int)strlen(t) * 4 - 1;
    lv_rs_text35(row, y, X0 + (LV_PG_FX_S - lw) / 2, LV_PG_FX_Y0 + 22, t, lv_hex(0xFFFFFF));
    lv_rs_text35(row, y, X0 + (LV_PG_FX_S - 15) / 2, LV_PG_FX_Y0 + 32, "DBM", lv_rs_ink(C17_TAG, X0 + 40, y));
    if (have) snprintf(t, sizeof t, "%d M", lv_rs_dist_m(dbm)); else snprintf(t, sizeof t, "-- M");
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 44, t, lv_rs_ink(C17_LEAD, X0 + 4, y));
    lv_rs_text35(row, y, X0 + 70, LV_PG_FX_Y0 + 44, (!have || lv_rs_f.ble[id]) ? "BLE TAG" : "WIFI AP", lv_rs_ink(C17_MID, X0 + 70, y));
    /* sparkline, ly 54..78, x 8..101, dbm -30 (top) .. -95 (bottom) */
    const int sy0 = 60, sy1 = 90, sx0 = 8, sx1 = 101;
    if (ly >= sy0 && ly <= sy1) {
        for (int lx = sx0; lx <= sx1; ++lx) {
            if (ly == sy0 || ly == sy1 || lx == sx0 || lx == sx1) row[X0 + lx] = lv_rs_ink(C17_MID, X0 + lx, y);
            else row[X0 + lx] = lv_rgb(0, 0, 0);
        }
        if (ly > sy0 && ly < sy1 && lv_rs_hist_n > 1) {
            const int span = sx1 - sx0 - 1;
            int prevy = 0;
            for (int s = 0; s < lv_rs_hist_n; ++s) {
                const int idx = (lv_rs_hist_i - lv_rs_hist_n + s + LV_RS_HIST * 2) % LV_RS_HIST;
                int v = lv_rs_hist[idx]; if (v > -30) v = -30; if (v < -95) v = -95;
                const int py = sy1 - 1 - (int)((float)(v + 95) / 65.f * (float)(sy1 - sy0 - 2) + 0.5f);
                const int px = sx0 + 1 + s * span / (lv_rs_hist_n > 1 ? lv_rs_hist_n - 1 : 1);
                if (s > 0) {
                    const int y0 = prevy < py ? prevy : py, y1 = prevy < py ? py : prevy;
                    if (ly >= y0 && ly <= y1) row[X0 + px] = lv_rs_ink(C17_LEAD, X0 + px, y);
                }
                if (ly == py) row[X0 + px] = lv_hex(0xFFFFFF);
                prevy = py;
            }
        }
    }
    /* pulsing lock pip under the sparkline, at local (54, 100) */
    {
        const float pulse = 0.5f + 0.5f * sinf((float)(lv_now % 1200u) * (LV_RS_2PI / 1200.f));
        const int pr = 2 + (int)(pulse * 3.f), cx = 54, cy = 100;
        for (int lx = cx - 6; lx <= cx + 6; ++lx) {
            if (lx < 3 || lx > LV_PG_FX_S - 4) continue;
            const float d = sqrtf((float)((lx - cx) * (lx - cx) + (ly - cy) * (ly - cy)));
            if (d <= 1.4f) row[X0 + lx] = lv_hex(LV_RS_BLAZE_PINK);
            else if (fabsf(d - (float)pr) < 0.7f) row[X0 + lx] = lv_mix(row[X0 + lx], lv_hex(LV_RS_BLAZE_PINK), (int)(pulse * 14.f) + 2, 16);
        }
    }
}
static void lv_rs_mode_row(uint16_t *row, int y)
{
    lv_rs_calc();
    lv_rs_bg_row(row, y);
    switch (lv_rs_mode) {
    case LV_RS_FIND:  lv_rs_find_row(row, y); break;
    case LV_RS_LIST:  lv_rs_list_row(row, y); break;
    case LV_RS_TRACK: lv_rs_track_row(row, y); break;
    default:          lv_rs_radar_row(row, y); break;
    }
    lv_rs_rim_row(row, y);   /* rim last: the square's edge is identical in every mode */
}
static void lv_rs_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (lv_rs_active()) lv_rs_mode_row(row, y); else lv_rs_flat_face_row(row, y, fr);
}
static const char *lv_rs_tap(int x, int y)
{
    for (int i = 0; i < LV_RS_NMODE; ++i) if (lv_in(LV_RS_TAB[i], x, y)) {
        lv_rs_mode = i; lv_rs_flash_id = i; lv_rs_flash_t = lv_now + 160; lv_pg_dirty = true;
        return i == 0 ? "radarsub-radar" : i == 1 ? "radarsub-find" : i == 2 ? "radarsub-list" : "radarsub-track";
    }
    /* LIST: tap a row to lock that device (TRACK then follows it). FIND / TRACK keep the same lock. */
    if (lv_rs_mode == LV_RS_LIST) {
        const int ly = y - (LV_PG_FX_Y0 + 16);
        if (ly >= 0 && ly < lv_rs_f.nb * 10 && x >= LV_PG_FX_X0 + 3 && x <= LV_PG_FX_X0 + LV_PG_FX_S - 4) {
            lv_rs_lock = lv_rs_f.ord[ly / 10];
#if !LV_RS_SAMPLE
            memcpy(lv_rs_lock_mac, lv_rs_f.mac[lv_rs_lock], 6); lv_rs_lock_have = true;   /* remember the device itself (MAC), not its row */
#endif
            lv_pg_dirty = true; return "radarsub-lock";
        }
    }
    return "radarsub-none";
}
#else
#define lv_rs_active() false
#endif
