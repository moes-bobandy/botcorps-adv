/* MOCK ONLY (2026-11-28, RADARbot, sim-only, NOT in any bin, no radio code): 7th pager page + mode subscreen.
 * Off by default: LV_MOCK_RADARBOT is 0, so firmware and v1.2.31 renders are byte-identical (every hook compiles away).
 * RADARbot is a PASSIVE, receive-only signal-strength monitor. This file only DRAWS: every blip, dBm figure, distance and
 * list row below is generated SAMPLE art (EX.DATA); nothing here reads or drives a radio.
 *
 * MAIN page: the locked pager board (pins, coil, bezel, banner, pips) + the standard CYD-17 typed panel ("> RADARbot ...").
 *   The chip face is the SAME 110x110 chip-plate art (blob 2) every bot uses, painted ONE flat solid Blaze Pink #FF1F8E
 *   (no shading, gradient or shine), the art's black eye sockets kept, with the same pager code rain (lv_pg_rain_row) in purple.
 *   Bezel / pins / ring stay grey.
 * SUBSCREEN (tap the chip): identical board; the centre square (65,88)-(174,197) never moves or resizes and is the radar sweep
 *   (rain, beam, rings, pings in the live Color UI ink). 2026-11-29 termlist: FIND / LIST / TRACK and the mode chips are gone; the
 *   lower panel is a terminal list of the pings (lv_rs_panel_render), a tapped / pin-stepped row selects that ping, which glows
 *   terminal green on the radar. LEFT pin strip = Back, RIGHT pin strip = list up (top half) / down (bottom half).
 * LV_MOCK_RADAR_CLEAR (mock only, 2026-11-30, not in any bin): no rain on the radar face; crisper rings / sweep / blips;
 *   a typist prompt cloned from MOGOTCHIbot F / control-A (same 5x7 termlist glyphs, selected row terminal green with '>',
 *   RIGHT pin steps, LEFT pin Back one level). PING LIST opens the existing termlist; RADAR STYLE cycles CLASSIC / SONAR / GRID.
 *   SIM_RADAR_UI=A|B|C picks a chrome variation (A clear PPI, B sonar well, C scope grid). Home page is untouched. */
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
#ifndef LV_MOCK_RADAR_CLEAR
#define LV_MOCK_RADAR_CLEAR 0   /* mock-only (2026-11-30): clearer radar + MOGOTCHIbot-style prompt. 0 = stock v1.2.33 path, byte-identical. */
#endif
static uint32_t lv_rs_t0 = 0, lv_rs_tap_t = 0; static int lv_rs_tapx = -1, lv_rs_tapy = -1;
/* 2026-11-29 termlist (Mobandy 3:29 PM ET): one selected ping, held by its MAC / BSSID (real) or its blip id (SAMPLE), never by row */
static bool lv_rs_sel_have = false; static uint8_t lv_rs_sel_mac[6]; static int lv_rs_sel_id = -1; static uint32_t lv_rs_seen_seq = 0;
/* trend arrow on the selected row (Mobandy 3:31 PM ET): last two scans OF THAT DEVICE'S OWN KIND (Wi-Fi or BLE), by MAC / BSSID.
 * A WIFI+BLE pass stores two result sets; only the set of the device's own kind is a new reading, so the other half never resets it. */
static bool lv_rs_sel_ble = false; static uint32_t lv_rs_sel_kseq = 0; static int lv_rs_sel_cur = -127, lv_rs_sel_prev = -127;
static int lv_rs_trend(void) { return (lv_rs_sel_cur > -127 && lv_rs_sel_prev > -127) ? lv_rs_sel_cur - lv_rs_sel_prev : 0; }
static inline bool lv_rs_active(void) { return lv_rs_on && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_RADAR; }
#if LV_MOCK_RADAR_CLEAR
/* Mock-only prompt + style state. The stock termlist / sweep stay the firmware path when this flag is 0. */
enum { LV_RS_V_RADAR = 0, LV_RS_V_PROMPT = 1, LV_RS_V_LIST = 2 };
enum { LV_RS_ST_CLASSIC = 0, LV_RS_ST_SONAR = 1, LV_RS_ST_GRID = 2, LV_RS_ST_N = 3 };
enum { LV_RS_M_LIST = 0, LV_RS_M_STYLE = 1, LV_RS_M_N = 2 };
static int lv_rs_ui = 0, lv_rs_style = 0, lv_rs_view = 0, lv_rs_menu = 0, lv_rs_cfg = 0;
static const char *const LV_RS_STNAME[LV_RS_ST_N] = { "CLASSIC", "SONAR", "GRID" };
static const char *const LV_RS_UINAME[4] = { "A", "B", "C", "D" };
#define LV_RS_SONAR_MS 2200
static void lv_rs_load(void)
{
    if (lv_rs_cfg) return;
    lv_rs_cfg = 1;
    lv_rs_ui = 3;   /* v1.2.34: SONARbot D is the firmware look (locked). Sim may override with SIM_RADAR_UI. */
    if (const char *s = getenv("SIM_RADAR_UI")) {
        if (s[0] == 'B' || s[0] == 'b') lv_rs_ui = 1;
        else if (s[0] == 'C' || s[0] == 'c') lv_rs_ui = 2;
        else if (s[0] == 'D' || s[0] == 'd') lv_rs_ui = 3;
        else if (s[0] == 'A' || s[0] == 'a') lv_rs_ui = 0;
        /* unknown / empty: keep D */
    }
    lv_rs_style = (lv_rs_ui >= 2) ? LV_RS_ST_GRID : lv_rs_ui;   /* A CLASSIC, B SONAR, C/D GRID */
    if (const char *s = getenv("SIM_RADAR_STYLE")) { int v = atoi(s); if (v >= 0 && v < LV_RS_ST_N) lv_rs_style = v; }
    if (const char *s = getenv("SIM_RADAR_VIEW")) { int v = atoi(s); if (v >= 0 && v <= 2) lv_rs_view = v; }
    if (const char *s = getenv("SIM_RADAR_MENU")) { int v = atoi(s); if (v >= 0 && v < LV_RS_M_N) lv_rs_menu = v; }
    if (const char *s = getenv("SIM_RADAR_SEL")) { lv_rs_sel_have = true; lv_rs_sel_id = atoi(s); }
}
static const char *lv_rs_back(void)
{
    lv_rs_load();
    if (lv_rs_view == LV_RS_V_LIST) { lv_rs_view = LV_RS_V_PROMPT; lv_c17_invalidate(); lv_pg_dirty = true; return "radarsub-back-prompt"; }
    if (lv_rs_view == LV_RS_V_PROMPT) { lv_rs_view = LV_RS_V_RADAR; lv_c17_invalidate(); lv_pg_dirty = true; return "radarsub-back-radar"; }
    return nullptr;
}
#else
static const char *lv_rs_back(void) { return nullptr; }
#endif

static void lv_rs_enter(void) {
    lv_rs_on = true; lv_rs_t0 = lv_now; lv_rs_sel_have = false; lv_rs_sel_id = -1; lv_rs_sel_cur = lv_rs_sel_prev = -127; lv_c17_invalidate(); lv_pg_dirty = true;
#if LV_MOCK_RADAR_CLEAR
    lv_rs_cfg = 0; lv_rs_view = LV_RS_V_RADAR; lv_rs_menu = 0; lv_rs_load();
#endif
}
static void lv_rs_leave(void) { lv_rs_on = false; lv_c17_invalidate(); lv_pg_dirty = true; }
#define LV_RS_BLAZE_PINK 0xFF1F8E   /* "Blaze Pink": one flat solid face colour (hot pink, the pink sibling of BLAZE ORANGE #FF6D00) */
#define LV_RS_SWEEP_MS 2600
#define LV_RS_GREEN 0x00FF41   /* termlist: the selected ping / row. The terminal (Matrix) green the pager already uses (lv_pager_fx.h TERMINALbot rain) */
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
static const float LV_RS_2PI = 6.2831853f;
struct LvRsFrame { uint32_t key; int nb; char nm[LV_RS_NB][14]; uint8_t ble[LV_RS_NB]; uint8_t mac[LV_RS_NB][6]; float sw; float bx[LV_RS_NB], by[LV_RS_NB], ba[LV_RS_NB], br[LV_RS_NB]; float since[LV_RS_NB]; int dbm[LV_RS_NB]; int near; int ord[LV_RS_NB]; int sel; };   /* sel: frame index of the selected ping, -1 none */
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
    int best = 0, bestd = -999, sel = -1;
    for (int k = 0; k < n; ++k) {
        const LvFind &f = lv_f[pick[k]];
        if (f.name[0]) snprintf(lv_rs_f.nm[k], sizeof lv_rs_f.nm[k], "%.13s", f.name);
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
        if (lv_rs_sel_have && !memcmp(f.mac, lv_rs_sel_mac, 6)) sel = k;   /* the selection follows the device (MAC / BSSID), not the row */
    }
    lv_rs_f.near = best;
    lv_rs_f.sel = sel;   /* -1: nothing selected, or the selected device is not one of this frame's pings (it stays selected and returns when heard) */
    if (lv_scan_seq != lv_rs_seen_seq) { lv_rs_seen_seq = lv_scan_seq; lv_pg_dirty = true; }   /* a scan landed */
    if (lv_rs_sel_have) {   /* trend: a new result set of the selected device's kind landed -> shift its reading (if it was heard) */
        const uint32_t kseq = lv_rs_sel_ble ? lv_scan_seq - lv_wifi_seq : lv_wifi_seq;
        if (kseq != lv_rs_sel_kseq) {
            lv_rs_sel_kseq = kseq;
            for (int i = 0; i < lv_nf; ++i) if (!memcmp(lv_f[i].mac, lv_rs_sel_mac, 6)) { lv_rs_sel_prev = lv_rs_sel_cur; lv_rs_sel_cur = lv_f[i].rssi; break; }
        }
    }
}
#endif
#if LV_MOCK_RADAR_CLEAR
static float lv_rs_pulse_rmax(void) { return lv_rs_ui == 3 ? 78.f : (LV_RS_R + 2.f); }   /* D: pulse reaches the square corners */
static void lv_rs_since_sonar(uint32_t t)
{
    if (lv_rs_style != LV_RS_ST_SONAR && lv_rs_ui != 3) return;
    const float Rmax = lv_rs_pulse_rmax();
    const float pr = (float)(t % LV_RS_SONAR_MS) * Rmax / (float)LV_RS_SONAR_MS;
    for (int i = 0; i < lv_rs_f.nb; ++i) {
        const float br = lv_rs_f.br[i] * LV_RS_R;
        float ago = pr - br; if (ago < 0.f) ago += Rmax;
        lv_rs_f.since[i] = ago / Rmax * LV_RS_2PI;
    }
}
#endif
static void lv_rs_calc(void)
{

#if LV_MOCK_RADAR_CLEAR
    lv_rs_load();
#endif
    const uint32_t t = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    if (lv_rs_f.key == t + 1u) return;
    lv_rs_f.key = t + 1u;
    const float ts = (float)t * 0.001f;
    lv_rs_f.sw = fmodf((float)(t % LV_RS_SWEEP_MS) * (LV_RS_2PI / (float)LV_RS_SWEEP_MS), LV_RS_2PI);
#if !LV_RS_SAMPLE
    lv_rs_calc_real(t);
#if LV_MOCK_RADAR_CLEAR
    lv_rs_since_sonar(t);
#endif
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
    lv_rs_f.sel = lv_rs_sel_have ? lv_rs_sel_id : -1;   /* SAMPLE: the blip id is the device identity */
    if (lv_rs_f.sel >= 0) {   /* SAMPLE trend: this dBm vs one sweep (2.6 s, a stand-in for "the last scan") ago */
        const LvRsBlip &b = LV_RS_B[lv_rs_f.sel]; const float tp = ts - (float)LV_RS_SWEEP_MS * 0.001f;
        float r = b.r0 + b.rv * sinf(tp * b.rk + b.ph); if (r < 0.08f) r = 0.08f; if (r > 0.96f) r = 0.96f;
        lv_rs_sel_prev = tp >= 0.f ? -(35 + (int)(r / 0.92f * 58.f)) : -127; lv_rs_sel_cur = lv_rs_f.dbm[lv_rs_f.sel];
    }
#if LV_MOCK_RADAR_CLEAR
    lv_rs_since_sonar(t);
#endif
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
#if LV_MOCK_RADAR_CLEAR
/* Short blip labels (SAMPLE). Real names are truncated in lv_rs_short(). */
static const char *const LV_RS_SHORT[LV_RS_NB] = { "CAFE", "XFIN", "LOBY", "PRN", "NETG", "JBL", "ATT", "SAMS" };
static void lv_rs_short(int i, char *o, int n)
{
    if (i < 0 || i >= lv_rs_f.nb || n < 2) { if (n > 0) o[0] = 0; return; }
#if LV_RS_SAMPLE
    snprintf(o, n, "%s", LV_RS_SHORT[i]);
#else
    snprintf(o, n, "%.5s", lv_rs_f.nm[i]);
#endif
}
static int lv_rs_lab_on(int i)
{
    if (i == lv_rs_f.sel || i == lv_rs_f.near) return 1;
    if (lv_rs_ui == 1) {   /* B: also label the next two strongest */
        int k = 0; for (int r = 0; r < lv_rs_f.nb && k < 3; ++r, ++k) if (lv_rs_f.ord[r] == i) return 1;
    }
    return 0;
}
/* Clearer radar face (no rain). Chrome follows SIM_RADAR_UI (A/B/C); the scan follows lv_rs_style. */
static void lv_rs_clear_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const float cy = 54.5f, R = LV_RS_R, sw = lv_rs_f.sw;
    const int ui = lv_rs_ui, st = lv_rs_style;
    const int is_d = (ui == 3);
    const int want_grid = (st == LV_RS_ST_GRID) || (ui == 2) || is_d;
    const int want_sweep = !is_d && ((st == LV_RS_ST_CLASSIC) || (st == LV_RS_ST_GRID));
    const int want_sonar = (st == LV_RS_ST_SONAR) || is_d;   /* D: B's expanding pulse on the square grid, no static rings */
    const uint32_t td = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    const float Rmax = is_d ? 78.f : (R + 2.f);
    const float pr = (float)(td % LV_RS_SONAR_MS) * Rmax / (float)LV_RS_SONAR_MS;
    const float trail = ui == 2 ? 0.52f : (ui == 1 ? 0.88f : 0.68f);
    const int trail_pk = ui == 1 ? 13 : (ui == 2 ? 10 : 11);
    for (int lx = 2; lx < LV_PG_FX_S - 2; ++lx) {
        const int x = X0 + lx;
        const float dx = (float)lx - 54.5f, dy = (float)ly - cy, d = sqrtf(dx * dx + dy * dy);
        if (!is_d && d > R + 0.5f) continue;   /* D fills the square edge to edge */
        const uint16_t inkH = lv_rs_ink(C17_HOT, x, y), inkM = lv_rs_ink(C17_MID, x, y), inkL = lv_rs_ink(C17_LEAD, x, y);
        float ang = atan2f(dx, -dy); if (ang < 0.f) ang += LV_RS_2PI;
        /* Grid: solid 1 px lines through the centre every 10 px, clipped to the disc. C always; GRID style on A/B. */
        if (want_grid) {
            const int on_v = ((lx - 54) % 10 == 0) || ((lx - 55) % 10 == 0 && lx >= 55);
            const int on_h = ((ly - 54) % 10 == 0) || ((ly - 55) % 10 == 0 && ly >= 55);
            /* only the exact centre pair (54/55) plus ±10,20,30,40 */
            const int gmax = is_d ? 50 : 40;
            auto on10 = [gmax](int p) {
                int a = p - 54, b = p - 55;
                if (a < 0) a = -a; if (b < 0) b = -b;
                int m = a < b ? a : b; return m % 10 == 0 && m <= gmax;
            };
            if ((on10(lx) || on10(ly)) && (is_d || d < R - 0.5f)) row[x] = lv_mix(row[x], inkM, (ui >= 2) ? 7 : 5, 16);
            (void)on_v; (void)on_h;
        }
        /* Range rings + circular compass ticks: never on D (full square grid, no radar circles). */
        if (!is_d) {
            const float rings[3] = { 17.f, 34.f, 50.f };
            for (int k = 0; k < 3; ++k) {
                const float rd = fabsf(d - rings[k]);
                const int outer = (k == 2);
                if (outer && ui == 1 && rd < 1.2f) row[x] = lv_mix(row[x], inkH, rd < 0.55f ? 16 : 10, 16);
                else if (rd < 0.55f) row[x] = lv_mix(row[x], inkH, outer ? 16 : 14, 16);
            }
            float deg = ang * (180.f / 3.14159265f); if (deg < 0.f) deg += 360.f;
            const int id = (int)(deg + 0.5f) % 360;
            const int wrap = id < 2 || id > 358 || (id % 10 <= 1) || (id % 10 >= 9);
            if (wrap && d <= R + 0.2f) {
                const int major = (id <= 1 || id >= 359 || (id >= 89 && id <= 91) || (id >= 179 && id <= 181) || (id >= 269 && id <= 271));
                const int mid = (id % 30 <= 1 || id % 30 >= 29);
                const float len = major ? 6.5f : (mid ? 4.5f : 2.5f);
                if (d >= R - len) row[x] = lv_mix(row[x], major ? inkL : inkH, major ? 16 : (mid ? 13 : 9), 16);
            }
        }
        /* Classic / grid sweep: thin bright leading edge + short tight trail. */
        if (want_sweep) {
            float dl = sw - ang; dl = fmodf(dl + 4.f * LV_RS_2PI, LV_RS_2PI);
            const float bw = 0.032f + 0.35f / (d + 6.f);
            if (dl < trail && d < R) {
                const float k = 1.f - dl / trail; const int a = (int)(k * k * (float)trail_pk);
                if (a > 0) row[x] = lv_mix(row[x], inkM, a, 16);
            }
            if (dl < bw && d < R) row[x] = lv_mix(inkL, lv_hex(0xFFFFFF), 3, 16);
            else if (dl > LV_RS_2PI - 0.018f && d < R) row[x] = inkL;
        }
        /* Sonar: expanding pulse + two fading residuals, thin wash behind the leading ring. */
        if (want_sonar && (is_d || d < R + 0.5f)) {
            auto pulse = [&](float rr, int a0, int a1, float w) {
                if (rr <= 0.f || rr > Rmax) return;
                const float rd = fabsf(d - rr);
                if (rd < w) row[x] = lv_mix(row[x], inkL, rd < w * 0.45f ? a0 : a1, 16);
            };
            pulse(pr, 16, 10, is_d ? 1.35f : 1.15f);
            pulse(pr - Rmax, 8, 4, 1.0f);
            pulse(pr - 2.f * Rmax, 4, 2, 0.8f);
            const float wash = (ui == 1 || is_d) ? 10.f : 7.f;
            if (d < pr && pr - d < wash && pr < Rmax) {
                const float k = 1.f - (pr - d) / wash;
                row[x] = lv_mix(row[x], inkM, 1 + (int)(k * k * (is_d ? 6.f : 5.f)), 16);
            }
        }
        /* Sharper crosshair: 2-on 2-off dashes, a 5 px gap at the centre so the pip stays clear. */
        if ((lx == 54 || lx == 55 || ly == 54 || ly == 55) && d > 5.f && (is_d || d < R - 1.f)) {
            const int along = (lx == 54 || lx == 55) ? ly : lx;
            if ((along & 3) < 2) row[x] = lv_mix(row[x], inkM, 12, 16);
        }
        /* Centre pip: small square on D (no circle), disc pip on A/B/C. */
        if (is_d) { if (fabsf(dx) <= 1.f && fabsf(dy) <= 1.f) row[x] = inkL; }
        else if (d <= 1.6f) row[x] = lv_mix(row[x], inkL, d <= 0.8f ? 16 : 10, 16);
    }
    /* Blips on top: opaque cores, thin rings, selected green glow (cloned law), C uses Wi-Fi square / BLE diamond. */
    for (int pass = 0; pass < 2; ++pass)
    for (int i = 0; i < lv_rs_f.nb; ++i) {
        const float bx = lv_rs_f.bx[i], by = lv_rs_f.by[i], since = lv_rs_f.since[i];
        const float dyb = (float)ly - by; if (dyb < -12.f || dyb > 12.f) continue;
        const float rb = lv_rs_f.dbm[i] > -52 ? 3.4f : (lv_rs_f.dbm[i] > -68 ? 2.8f : 2.2f);
        const float fade = 1.f - since / LV_RS_2PI * 0.88f;
        const int a = 13 + (int)(fade * 3.f + 0.5f);   /* 13..16: stay brighter than stock so they never sink into the face */
        const int wk = since < 1.0f ? (int)((1.f - since) * 8.f) + 5 : 5;
        const float ringr = since < 1.0f ? 2.f + since * 9.f : -1.f;
        const int shape = (ui >= 2);   /* C/D: IFF marks (Wi-Fi square, BLE diamond) */
        for (int lx = (int)bx - 12; lx <= (int)bx + 12; ++lx) {
            if (lx < 2 || lx >= LV_PG_FX_S - 2) continue;
            const float dx = (float)lx - bx;
            float d = sqrtf(dx * dx + dyb * dyb);
            if (shape) {
                if (lv_rs_f.ble[i]) d = fabsf(dx) + fabsf(dyb);            /* diamond */
                else d = fabsf(dx) > fabsf(dyb) ? fabsf(dx) : fabsf(dyb);  /* square */
            }
            const int x = X0 + lx;
            const float cr = sqrtf((lx - 54.5f) * (lx - 54.5f) + (ly - cy) * (ly - cy)); if (!is_d && cr > R + 0.5f) continue;
            if (pass == 0) { if (d <= rb + 2.2f) row[x] = lv_mix(row[x], lv_rgb(0, 0, 0), 15, 16); continue; }
            const uint16_t bg = lv_rgb(0, 0, 0);
            if (i == lv_rs_f.sel) {
                const uint16_t G = lv_hex(LV_RS_GREEN);
                if (d <= rb) row[x] = lv_mix(G, lv_hex(0xFFFFFF), wk, 16);
                else if (d <= rb + 1.0f) row[x] = G;
                else if (d <= rb + 4.0f) row[x] = lv_mix(row[x], G, 2 + (int)((rb + 4.0f - d) * 3.f), 16);
                continue;
            }
            if (d <= rb) row[x] = lv_mix(bg, lv_mix(lv_rs_ink(C17_LEAD, x, y), lv_hex(0xFFFFFF), wk, 16), a, 16);
            else if (d <= rb + 1.0f) row[x] = lv_mix(bg, lv_rs_ink(C17_HOT, x, y), a, 16);
            else if (ringr > 0.f && fabsf(d - ringr - rb) < 0.7f) row[x] = lv_mix(row[x], lv_rs_ink(C17_LEAD, x, y), 6 + (int)((1.f - since) * 10.f), 16);
        }
        if (pass == 0) continue;
        if (i == lv_rs_f.near) {
            const int ix = (int)(bx + 0.5f), iy = (int)(by + 0.5f), h = 6, ry = ly - iy;
            if (ry == -h || ry == h) { for (int k = 0; k < 3; ++k) { const int xs[2] = { ix - h + k, ix + h - k }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); } }
            else if (ry > -h && ry < h && (ry <= -h + 2 || ry >= h - 2)) { const int xs[2] = { ix - h, ix + h }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); }
        }
    }
    /* Blip labels (3x5, black keyline) — selected + nearest always; B also the next strongest. */
    for (int i = 0; i < lv_rs_f.nb; ++i) if (lv_rs_lab_on(i)) {
        char lab[8]; lv_rs_short(i, lab, sizeof lab);
        const float bx = lv_rs_f.bx[i], byv = lv_rs_f.by[i];
        const float rb = lv_rs_f.dbm[i] > -52 ? 3.4f : (lv_rs_f.dbm[i] > -68 ? 2.8f : 2.2f);
        int tx = (int)(bx + rb + 3.f + 0.5f);
        int ty = (int)(byv - 2.f + 0.5f);
        const int tw = (int)strlen(lab) * 4;
        if (tx + tw > LV_PG_FX_S - 4) tx = (int)(bx - rb - 2.f - tw);
        if (tx < 3) tx = 3;
        if (ty < 8) ty = (int)(byv + rb + 2.f);
        if (ty > LV_PG_FX_S - 10) ty = (int)(byv - rb - 7.f);
        if (ty < 4) ty = 4;
        const uint16_t c = (i == lv_rs_f.sel) ? lv_hex(LV_RS_GREEN) : lv_rs_ink(C17_LEAD, X0 + tx, y);
        lv_rs_text35(row, y, X0 + tx, LV_PG_FX_Y0 + ty, lab, c);
    }
    /* HUD: device count, nearest dBm / range, style / variant mark, C bearing of the selection. Theme ink, not a hardcoded hue. */
    char t[16];
    snprintf(t, sizeof t, "%d DEV", lv_rs_f.nb);
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 4, t, lv_rs_ink(C17_TAG, X0 + 4, y));
    snprintf(t, sizeof t, "%s", LV_RS_UINAME[ui]);
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 8, LV_PG_FX_Y0 + 4, t, lv_rs_ink(C17_TAG, X0 + 100, y));
    /* Cardinal N (C, and B): just under the top of the rim, centred. */
    if (ui >= 1) lv_rs_text35(row, y, X0 + 54 - 1, LV_PG_FX_Y0 + 8, "N", lv_rs_ink(C17_TAG, X0 + 54, y));
    if (ui >= 2) {
        lv_rs_text35(row, y, X0 + LV_PG_FX_S - 10, LV_PG_FX_Y0 + 54 - 2, "E", lv_rs_ink(C17_TAG, X0 + 100, y));
        lv_rs_text35(row, y, X0 + 54 - 1, LV_PG_FX_Y0 + LV_PG_FX_S - 14, "S", lv_rs_ink(C17_TAG, X0 + 54, y));
        lv_rs_text35(row, y, X0 + 6, LV_PG_FX_Y0 + 54 - 2, "W", lv_rs_ink(C17_TAG, X0 + 8, y));
        if (lv_rs_f.sel >= 0) {
            int brg = (int)(lv_rs_f.ba[lv_rs_f.sel] * (180.f / 3.14159265f) + 0.5f); if (brg < 0) brg += 360; if (brg >= 360) brg -= 360;
            snprintf(t, sizeof t, "BRG %03d", brg);
            lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(t), LV_PG_FX_Y0 + 12, t, lv_rs_ink(C17_LEAD, X0 + 70, y));
        }
    }
    const int dbm = lv_rs_f.nb ? lv_rs_f.dbm[lv_rs_f.near] : 0;
    if (lv_rs_f.nb) snprintf(t, sizeof t, "%d DBM", dbm); else snprintf(t, sizeof t, "-- DBM");
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 4, y));
    if (lv_rs_f.nb) snprintf(t, sizeof t, "%d M", lv_rs_dist_m(dbm)); else snprintf(t, sizeof t, "-- M");
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(t), LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 90, y));
    /* B: range numerals 1/2/3 at 3 o'clock on the rings. */
    if (ui == 1) {
        lv_rs_text35(row, y, X0 + 54 + 17 - 1, LV_PG_FX_Y0 + 54 - 2, "1", lv_rs_ink(C17_TAG, X0 + 70, y));
        lv_rs_text35(row, y, X0 + 54 + 34 - 1, LV_PG_FX_Y0 + 54 - 2, "2", lv_rs_ink(C17_TAG, X0 + 86, y));
    }
}

static void lv_rs_gchar(int x, int y, char ch, uint16_t fg, uint16_t bloom);   /* defined with the stock termlist */
/* Prompt typist (cloned from MOGOTCHIbot F / RADARbot termlist: same plate, 5x7 GLCD, CRT scanline, '>' + terminal green). */
static void lv_rs_prompt_render(void)
{
    for (int by = 0; by < LV_CB_PH; ++by) {
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    char line[32];
    if (lv_rs_view == LV_RS_V_RADAR) {
        snprintf(line, sizeof line, "> %s  %s", lv_rs_ui == 3 ? "SONARbot" : "RADARbot", LV_RS_UINAME[lv_rs_ui]);
        for (int i = 0; line[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 224, line[i], C17_TAG, C17_T1, C17_NONE);
        snprintf(line, sizeof line, "  %s  %d DEV", LV_RS_STNAME[lv_rs_style], lv_rs_f.nb);
        for (int i = 0; line[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 236, line[i], C17_BODY, C17_T1, C17_NONE);
        const char *hint = "  TAP FOR MENU";
        for (int i = 0; hint[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 248, hint[i], C17_BODY, C17_T1, C17_NONE);
#if LV_RS_SAMPLE
        const char *EX = "EX.DATA";
        for (const char *p = EX; *p; ++p) lv_c17_char(LV_CB_PX0 + 104 + (int)(p - EX) * 6, 276, *p, C17_MID, C17_NONE, C17_NONE);
#endif
        return;
    }
    /* PROMPT: header + two command rows (PING LIST, RADAR STYLE). */
    if (lv_rs_ui == 3) snprintf(line, sizeof line, "SONARbot  %s", LV_RS_STNAME[lv_rs_style]);
    else snprintf(line, sizeof line, "%s  %s", LV_RS_UINAME[lv_rs_ui], LV_RS_STNAME[lv_rs_style]);
    for (int i = 0; line[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 224, line[i], C17_TAG, C17_T1, C17_NONE);
#if LV_RS_SAMPLE
    const char *EX = "EX.DATA";
    for (const char *p = EX; *p; ++p) lv_c17_char(LV_CB_PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
#endif
    const char *labs[2] = { "PING LIST", "RADAR STYLE" };
    const uint16_t G = lv_hex(LV_RS_GREEN), Gb = lv_hex(0x003A12);
    for (int i = 0; i < LV_RS_M_N; ++i) {
        const int sel = (lv_rs_menu == i);
        snprintf(line, sizeof line, "%c %s", sel ? '>' : ' ', labs[i]);
        const int yy = 236 + i * 12;
        for (int k = 0; line[k]; ++k) {
            if (sel) lv_rs_gchar(LV_C17_X + k * 6, yy, line[k], G, Gb);
            else lv_c17_char(LV_C17_X + k * 6, yy, line[k], C17_BODY, C17_T1, C17_NONE);
        }
    }
    snprintf(line, sizeof line, "  %d DEV", lv_rs_f.nb);
    for (int i = 0; line[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 264, line[i], C17_BODY, C17_T1, C17_NONE);
}
static int lv_rs_menu_row_at(int x, int y)
{
    if (x < LV_CB_PX0 || x >= LV_CB_PX0 + LV_CB_PW || y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH) return -1;
    /* two bands over the 71 px typist (36 + 35), header is not a separate hit */
    return (y < 256) ? 0 : 1;
}
#endif

/* shared: fill + purple rain + a slight darken. The square size/position never changes. Rim + tabs are painted last. */
static void lv_rs_bg_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0;
#if LV_MOCK_RADAR_CLEAR
    /* no rain on the radar face (Mobandy 2026-11-30: clear the scanner up) */
    const int ly = y - LV_PG_FX_Y0;
    const uint16_t fill = lv_rs_ui == 1 ? lv_rgb(1, 3, 7) : lv_rgb(2, 4, 8);
    const int is_d = (lv_rs_ui == 3);
    for (int lx = 0; lx < LV_PG_FX_S; ++lx) {
        const float dx = (float)lx - 54.5f, dy = (float)ly - 54.5f, d = sqrtf(dx * dx + dy * dy);
        uint16_t c = fill;
        const int in_well = is_d || d <= LV_RS_R + 0.5f;   /* D: the well is the whole square */
        if (in_well) {
            const float den = is_d ? 78.f : (LV_RS_R + 0.5f);
            const float v = 1.f - (d / den); const float vv = v < 0.f ? 0.f : v;
            const int k = lv_rs_ui == 1 ? 5 : (lv_rs_ui >= 2 ? 2 : 3);
            const int a = (int)(vv * vv * (float)k + 0.5f);
            if (a > 0) c = lv_mix(c, lv_rs_ink(C17_MID, X0 + lx, y), a, 16);
        }
        row[X0 + lx] = c;
    }
    return;
#else
    const uint16_t fill = lv_rgb(3, 5, 9);
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = fill;
    const uint16_t pal[3] = { lv_hex(0xE9C6FF), lv_hex(0xA24BFF), lv_hex(0x3B0C78) };
    lv_pg_rain_row(row, y, pal, 0, LV_PG_RADAR);
    /* radar keeps more rain (8/16); typography modes darken it further so the meter / list / sparkline read */
    const int k = 8;
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) if (row[x] != fill) row[x] = lv_mix(fill, row[x], k, 16);
#endif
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
/* 2026-11-29 termlist (Mobandy 3:29 PM ET: "The bottom should be a terminal style list of the pings and the selected one glows
 * green on the screen. And that's it."): the lower panel is a terminal list, one row per ping on the radar, strongest first.
 * Same plate, same 5x7 GLCD terminal font, 6 px advance and x 52 as the CYD-17 typed panels (lv_c17_char), body rows in the
 * theme BODY ink with the T1 bloom. Row pitch is 8 (the typed panels use 10) so all 8 pings fit the 71 px plate.
 * Row: "  W NAME.......   -52" (W = WIFI, B = BLE, name up to 11, dBm right-aligned at col 20). The selected row is "> " + terminal
 * green, and only it carries the trend arrow at col 22 (up = stronger, down = weaker vs that device's previous scan; none = no change / no history).
 * The RIGHT pin strip steps the selection: top half = up a row, bottom half = down a row, wrapping (lv_rs_step). */
#define LV_RS_ROW_Y0 224
#define LV_RS_ROW_P 8
static void lv_rs_gput(uint16_t c, int px, int py)   /* lv_c17_put with a fixed colour (the green row) */
{
    const int bx = px - LV_CB_PX0, by = py - LV_CB_PY0;
    if (bx < 2 || bx > LV_CB_PW - 3 || by < 2 || by > LV_CB_PH - 3) return;
    if (py & 1) c = lv_dim(c, 7, 8);   /* same CRT odd-scanline modulation as the terminal panels */
    lv_c17_buf[by][bx] = lv_c17_maxc(lv_c17_buf[by][bx], c);
}
static void lv_rs_gchar(int x, int y, char ch, uint16_t fg, uint16_t bloom)
{
    static const uint8_t UP[5] = { 0x20, 0x38, 0x3E, 0x38, 0x20 }, DN[5] = { 0x02, 0x0E, 0x3E, 0x0E, 0x02 };   /* 5x7 trend arrows */
    const unsigned uc = (unsigned char)ch;
    if (uc != 1 && uc != 2 && (uc <= 32 || uc > 126)) return;
    const uint8_t *col5 = uc == 1 ? UP : uc == 2 ? DN : &LV_GLCD[(uc - 32) * 5];
    for (int pass = 1; pass < 3; ++pass)
        for (int c = 0; c < 5; ++c) for (int r = 0; r < 7; ++r) if (col5[c] >> r & 1) {
            const int px = x + c, py = y + r;
            if (pass == 1) { lv_rs_gput(bloom, px - 1, py); lv_rs_gput(bloom, px + 1, py); lv_rs_gput(bloom, px, py - 1); lv_rs_gput(bloom, px, py + 1); }
            else lv_rs_gput(fg, px, py);
        }
}
static void lv_rs_panel_render(void)
{
    lv_rs_calc();
#if LV_MOCK_RADAR_CLEAR
    if (lv_rs_view != LV_RS_V_LIST) { lv_rs_prompt_render(); return; }
#endif
    for (int by = 0; by < LV_CB_PH; ++by) {   /* same accent plate frame the typist panel uses, so the chrome stays */
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    char line[32];
    if (!lv_rs_f.nb) {   /* nothing heard yet: one terminal status line */
        snprintf(line, sizeof line, "> %s", lv_job != LV_J_NONE ? "SCANNING..." : (lv_scan_failed ? "SCAN FAILED" : "NO SIGNAL"));
        for (int i = 0; line[i]; ++i) lv_c17_char(LV_C17_X + i * 6, LV_RS_ROW_Y0, line[i], C17_TAG, C17_T1, C17_NONE);
        return;
    }
    const uint16_t G = lv_hex(LV_RS_GREEN), Gb = lv_hex(0x003A12);
    for (int r = 0; r < lv_rs_f.nb; ++r) {
        const int id = lv_rs_f.ord[r], sel = (id == lv_rs_f.sel);
        snprintf(line, sizeof line, "%c %c %-11.11s%6d", sel ? '>' : ' ', lv_rs_f.ble[id] ? 'B' : 'W', lv_rs_f.nm[id], lv_rs_f.dbm[id]);
        if (sel) { const int tr = lv_rs_trend(); if (tr) { line[21] = ' '; line[22] = tr > 0 ? 1 : 2; line[23] = 0; } }   /* \x01 up / \x02 down */
        const int y = LV_RS_ROW_Y0 + r * LV_RS_ROW_P;
        for (int i = 0; line[i] && i < 23; ++i) {
            if (sel) lv_rs_gchar(LV_C17_X + i * 6, y, line[i], G, Gb);
            else lv_c17_char(LV_C17_X + i * 6, y, line[i], C17_BODY, C17_T1, C17_NONE);
        }
    }
}
static void lv_rs_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH) return;
    if (!lv_c17_bind(LV_PG_RADAR)) return;
    if (y == LV_CB_PY0) lv_rs_panel_render();   /* rebuild once per frame, on the first panel row */
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
static void lv_rs_radar_row(uint16_t *row, int y)
{
#if LV_MOCK_RADAR_CLEAR
    lv_rs_clear_row(row, y);
    return;
#endif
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
            if (i == lv_rs_f.sel) {   /* termlist: the selected ping glows terminal green (same size; full strength, never ages) */
                const uint16_t G = lv_hex(LV_RS_GREEN);
                if (d <= rb) row[x] = lv_mix(G, lv_hex(0xFFFFFF), wk, 16);
                else if (d <= rb + 1.0f) row[x] = G;
                else if (d <= rb + 4.0f) row[x] = lv_mix(row[x], G, 2 + (int)((rb + 4.0f - d) * 3.f), 16);   /* soft green glow over the keyline */
                continue;
            }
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
static void lv_rs_mode_row(uint16_t *row, int y)   /* termlist: the radar is the only view (FIND / LIST / TRACK removed) */
{
    lv_rs_calc();
    lv_rs_bg_row(row, y);
    lv_rs_radar_row(row, y);
    lv_rs_rim_row(row, y);   /* rim last: the square's edge */
}
static void lv_rs_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (lv_rs_active()) lv_rs_mode_row(row, y); else lv_rs_flat_face_row(row, y, fr);
}
static void lv_rs_sel_pick(int id)   /* frame index now selected (-1 none): restart the trend history for the new device */
{
    lv_rs_f.sel = id; lv_rs_f.key = 0xFFFFFFFFu; lv_pg_dirty = true;
    lv_rs_sel_prev = -127; lv_rs_sel_cur = id >= 0 ? lv_rs_f.dbm[id] : -127;   /* its reading now = 1 scan of history; the arrow needs the next */
    lv_rs_sel_ble = id >= 0 && lv_rs_f.ble[id];
    lv_rs_sel_kseq = lv_rs_sel_ble ? lv_scan_seq - lv_wifi_seq : lv_wifi_seq;
}
static const char *lv_rs_tap(int x, int y)
{
#if LV_MOCK_RADAR_CLEAR
    lv_rs_load();
    if (lv_rs_view == LV_RS_V_RADAR) {
        if (lv_in(LV_CB_FACE, x, y) || (x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH)) {
            lv_rs_view = LV_RS_V_PROMPT; lv_c17_invalidate(); lv_pg_dirty = true; return "radarsub-prompt";
        }
        return "radarsub-none";
    }
    if (lv_rs_view == LV_RS_V_PROMPT) {
        const int i = lv_rs_menu_row_at(x, y);
        if (i < 0) return "radarsub-none";
        lv_rs_menu = i; lv_c17_invalidate(); lv_pg_dirty = true;
        if (i == LV_RS_M_LIST) { lv_rs_view = LV_RS_V_LIST; return "radarsub-pinglist"; }
        if (lv_rs_ui == 3) return "radarsub-style";   /* D locked: face stays full grid + sonar pulse */
        lv_rs_style = (lv_rs_style + 1) % LV_RS_ST_N; lv_rs_f.key = 0xFFFFFFFFu; return "radarsub-style";
    }
    /* LIST: fall through to the existing termlist tap */
#endif
    /* termlist: tap a terminal row to select that ping (tap the selected row again to clear). Rows are the ones on screen now
     * (lv_rs_f is the last drawn frame); the pick is stored as the device (MAC / BSSID), so re-sorts and new scans keep it. */
    if (x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH && lv_rs_f.nb > 0) {
        int r = (y - (LV_RS_ROW_Y0 - 1)) / LV_RS_ROW_P; if (y < LV_RS_ROW_Y0 - 1) r = 0;
        if (r >= lv_rs_f.nb) return "radarsub-none";
        const int id = lv_rs_f.ord[r];
        const bool same = (id == lv_rs_f.sel);
        lv_rs_sel_have = !same;
#if LV_RS_SAMPLE
        lv_rs_sel_id = same ? -1 : id;
#else
        memcpy(lv_rs_sel_mac, lv_rs_f.mac[id], 6);
#endif
        lv_rs_sel_pick(same ? -1 : id);
        return same ? "radarsub-unselect" : "radarsub-select";
    }
    return "radarsub-none";
}
/* RIGHT pin strip (lv_pager.h): dir -1 = top half = up a row, +1 = bottom half = down a row, wrapping through the list.
 * Nothing selected: down picks the top row, up picks the bottom row. */
static const char *lv_rs_step(int dir)
{
    lv_rs_calc();
#if LV_MOCK_RADAR_CLEAR
    if (lv_rs_view == LV_RS_V_RADAR) {
        lv_rs_view = LV_RS_V_PROMPT;
        lv_rs_menu = dir > 0 ? 0 : LV_RS_M_N - 1;
        lv_c17_invalidate(); lv_pg_dirty = true;
        return dir < 0 ? "radarsub-pin-up" : "radarsub-pin-down";
    }
    if (lv_rs_view == LV_RS_V_PROMPT) {
        if (lv_rs_menu < 0) lv_rs_menu = dir > 0 ? 0 : LV_RS_M_N - 1;
        else lv_rs_menu = ((lv_rs_menu + dir) % LV_RS_M_N + LV_RS_M_N) % LV_RS_M_N;
        lv_c17_invalidate(); lv_pg_dirty = true;
        return dir < 0 ? "radarsub-pin-up" : "radarsub-pin-down";
    }
    /* LIST: existing ping-list step */
#endif
    const int n = lv_rs_f.nb; if (n <= 0) return "radarsub-pin-none";
    int r = -1; for (int k = 0; k < n; ++k) if (lv_rs_f.ord[k] == lv_rs_f.sel) r = k;
    r = r < 0 ? (dir > 0 ? 0 : n - 1) : (r + dir + n) % n;
    const int id = lv_rs_f.ord[r];
    lv_rs_sel_have = true;
#if LV_RS_SAMPLE
    lv_rs_sel_id = id;
#else
    memcpy(lv_rs_sel_mac, lv_rs_f.mac[id], 6);
#endif
    lv_rs_sel_pick(id);
    return dir < 0 ? "radarsub-pin-up" : "radarsub-pin-down";
}
#else
#define lv_rs_active() false
#endif
