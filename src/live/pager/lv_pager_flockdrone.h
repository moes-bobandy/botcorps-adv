/* MOCK ONLY (2026-11-29, FLOCKdrone mashup, sim-only, NOT in any bin, no radio code):
 * 7th pager page + hunt subscreen. Off by default: LV_MOCK_FLOCKDRONE is 0, so firmware and
 * v1.2.31 renders are byte-identical (every hook compiles away).
 *
 * PASSIVE detect only. This file only DRAWS: every flyer, serial, RSSI, match and coordinate
 * below is generated SAMPLE art (EX.DATA). Nothing here reads, transmits, jams, spoofs or
 * drives a radio. Capture means "the newest detection is added to the list." A target is
 * captured automatically the moment it is visible in the square. There is no crosshair and
 * no tap-to-capture.
 *
 * MAIN page: locked pager board + stock chip-plate face (blob 2, no new bot face) + typed
 * panel (name is a placeholder). Placement is last in the pager (not decided).
 * SUBSCREEN (tap the chip; theme-tinted Stripe-Slot back, same idea as RADARbot):
 *   Upper square (65,88)-(174,197) never moves or resizes: duck-hunt sky. Drones use the
 *   firmware LV_IC_DRONE 16x16 art at 2x nearest-neighbor; Flock cams use LV_IC_CCTV
 *   (the same camera sprite the firmware already maps FLOCK to), also 2x.
 *   Lower panel: list of captured devices (newest first). Tapping a list line expands that
 *   device's info in the bottom panel; tapping the panel again collapses back to the list.
 *   The hunt sky always stays on top. Mode chips ALL / DRONE / FLOCK / LOG (LOGbot style).
 *   Ink follows the live Color UI accent (lv_theme_at). */
#pragma once
#if LV_MOCK_FLOCKDRONE
#include <math.h>
#include <stdio.h>
static uint32_t lv_fd_t0 = 0;
static int lv_fd_flash_id = -1; static uint32_t lv_fd_flash_t = 0;
enum { LV_FD_ALL = 0, LV_FD_DRONE, LV_FD_FLOCK, LV_FD_LOG, LV_FD_NMODE };
static int lv_fd_mode = LV_FD_ALL;
static int lv_fd_expand = -1;   /* -1 = list in the bottom panel; >=0 = that capture's info expanded */
enum { LV_FD_KIND_DRONE = 0, LV_FD_KIND_FLOCK = 1 };
enum { LV_FD_MAXCAP = 6 };
struct LvFdCap {
    int kind;
    int rssi;
    uint32_t first_ms, last_ms;
    const char *shortn, *rid, *maker, *model, *ssid, *ble, *lat, *lon;
    const char *ftype, *match;
};
static LvFdCap lv_fd_cap[LV_FD_MAXCAP];
static int lv_fd_ncap = 0;
static const char *const LV_FD_MLAB[LV_FD_NMODE] = { "ALL", "DRONE", "FLOCK", "LOG" };
/* mode chips: same x as LOGbot / RADARbot 4-chip row, 36 px tall so the list can sit above them. */
static const LvRect LV_FD_TAB[LV_FD_NMODE] = {
    { 49, 254,  82, 289 }, { 86, 254, 119, 289 }, { 123, 254, 156, 289 }, { 160, 254, 193, 289 }
};
/* list area above the chips, inside the plate */
#define LV_FD_LIST_Y0 222
#define LV_FD_LIST_Y1 253
static inline bool lv_fd_active(void) { return lv_fd_on && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_FLOCKDRONE; }
static void lv_fd_enter(void)
{
    lv_fd_on = true; lv_fd_t0 = lv_now; lv_fd_mode = LV_FD_ALL; lv_fd_expand = -1;
    lv_fd_ncap = 0; lv_fd_flash_id = -1; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true;
}
static void lv_fd_leave(void) { lv_fd_on = false; lv_fd_expand = -1; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true; }

/* Scripted SAMPLE flybys (EX.DATA). Times are ms after entering the hunt sub. */
struct LvFdFly { int kind; int t0, dur; float y0, bob, ph; int dir; int rssi;
    const char *shortn, *rid, *maker, *model, *ssid, *ble, *lat, *lon, *ftype, *match; };
static const LvFdFly LV_FD_FLY[2] = {
    { LV_FD_KIND_DRONE, 2400, 2800, 36.f, 3.2f, 0.4f, +1, -47,
      "DJI-MINI3", "1581F6Q8C241E00E", "DJI", "MINI 3", "MINI3-RID", "RID-B",
      "40.7128 N", "74.0060 W", "", "" },
    { LV_FD_KIND_FLOCK, 6000, 2800, 58.f, 2.4f, 1.7f, -1, -62,
      "FLOCK ALPR", "", "", "", "FLOCK_CAM", "FS-BATT",
      "", "", "FLOCK ALPR", "OUI" },
};
#define LV_FD_NFLY 2

struct LvFdVis { int on; int cx, cy; int icon; };
static LvFdVis lv_fd_vis[LV_FD_NFLY];
static uint32_t lv_fd_fkey = 0xFFFFFFFFu;
static uint32_t lv_fd_elapsed(void) { return lv_fd_active() ? (uint32_t)(lv_now - lv_fd_t0) : 0; }
static int lv_fd_icon_of(int kind) { return kind == LV_FD_KIND_DRONE ? LV_IC_DRONE : LV_IC_CCTV; }
static bool lv_fd_mode_shows(int kind)
{
    if (lv_fd_mode == LV_FD_DRONE) return kind == LV_FD_KIND_DRONE;
    if (lv_fd_mode == LV_FD_FLOCK) return kind == LV_FD_KIND_FLOCK;
    return true;   /* ALL and LOG */
}
static void lv_fd_capture(const LvFdFly &f, uint32_t t)
{
    for (int i = 0; i < lv_fd_ncap; ++i) {
        if (lv_fd_cap[i].shortn == f.shortn) { lv_fd_cap[i].last_ms = t; lv_fd_cap[i].rssi = f.rssi; return; }
    }
    if (lv_fd_ncap >= LV_FD_MAXCAP) return;
    LvFdCap &c = lv_fd_cap[lv_fd_ncap++];
    c.kind = f.kind; c.rssi = f.rssi; c.first_ms = t; c.last_ms = t;
    c.shortn = f.shortn; c.rid = f.rid; c.maker = f.maker; c.model = f.model;
    c.ssid = f.ssid; c.ble = f.ble; c.lat = f.lat; c.lon = f.lon; c.ftype = f.ftype; c.match = f.match;
}
static void lv_fd_calc(void)
{
    const uint32_t t = lv_fd_elapsed();
    if (lv_fd_fkey == t + 1u) return;
    lv_fd_fkey = t + 1u;
    for (int i = 0; i < LV_FD_NFLY; ++i) {
        const LvFdFly &f = LV_FD_FLY[i];
        LvFdVis &v = lv_fd_vis[i];
        v.on = 0;
        if (!lv_fd_mode_shows(f.kind)) continue;
        if ((int)t < f.t0 || (int)t > f.t0 + f.dur) continue;
        const float u = (float)((int)t - f.t0) / (float)f.dur;
        const float span = (float)(LV_PG_FX_S + 32);
        const float cx = (f.dir > 0) ? (-16.f + span * u) : ((float)LV_PG_FX_S + 16.f - span * u);
        const float cy = f.y0 + f.bob * sinf(u * 6.2831853f * 1.2f + f.ph);
        v.cx = (int)lroundf(cx); v.cy = (int)lroundf(cy);
        v.icon = lv_fd_icon_of(f.kind);
        /* visible if the 32x32 sprite overlaps the square */
        if (v.cx + 16 > 0 && v.cx - 16 < LV_PG_FX_S && v.cy + 16 > 0 && v.cy - 16 < LV_PG_FX_S) {
            v.on = 1;
            lv_fd_capture(f, t);   /* auto-capture the moment it is detected */
        }
    }
}
static inline uint16_t lv_fd_ink(int role, int x, int y)
{
    return lv_c17_role_px(role, lv_theme_at(lv_theme, x, y));
}
/* stock chip-plate on the MAIN page (no new face colour, no invented bot). */
static void lv_fd_flat_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (fr) memcpy(row + LV_PG_FX_X0, fr, LV_PG_FACE_S * 2);
}
static void lv_fd_icon2x_row(uint16_t *row, int y, int id, int x0, int y0)
{
    if (y < y0 || y >= y0 + 32 || id < 0 || id >= LV_IC_N) return;
    const int r = (y - y0) / 2;
    const int X0 = LV_PG_FX_X0, xlo = X0 + 2, xhi = X0 + LV_PG_FX_S - 3;
    for (int k = 0; k < 16; ++k) {
        const char ch = LV_ICON_ART[id][r][k];
        if (ch == '.') continue;
        const uint16_t c = lv_icon_ink(id, ch);
        for (int s = 0; s < 2; ++s) {
            const int x = x0 + k * 2 + s;
            if (x >= xlo && x <= xhi) row[x] = c;
        }
    }
}
static void lv_fd_sky_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const uint32_t t = lv_fd_elapsed();
    /* duck-hunt sky: deep navy falling to a low horizon, faint ground. Theme ink on the horizon and a slow scan. */
    for (int lx = 0; lx < LV_PG_FX_S; ++lx) {
        const int x = X0 + lx;
        uint16_t c;
        if (ly >= 98) {
            const int g = 8 + (ly - 98) * 2 + ((lx + ly) & 1);
            c = lv_rgb((uint8_t)(g + 4), (uint8_t)(g + 10), (uint8_t)(g + 2));
        } else {
            const int k = ly;
            const int r = 2 + k / 12, g = 6 + k / 8, b = 14 + k / 5;
            c = lv_rgb((uint8_t)r, (uint8_t)g, (uint8_t)(b > 40 ? 40 : b));
            /* sparse stars */
            const uint32_t h = (uint32_t)(lx * 73 + ly * 191 + (t / 400));
            if (ly < 90 && (h & 0x7F) == 0) c = lv_mix(c, lv_hex(0xC8D0E0), 10, 16);
        }
        row[x] = c;
    }
    if (ly == 96 || ly == 97) {
        const uint16_t hz = lv_fd_ink(C17_MID, X0, y);
        for (int lx = 2; lx < LV_PG_FX_S - 2; ++lx) row[X0 + lx] = lv_mix(row[X0 + lx], hz, ly == 96 ? 12 : 6, 16);
    }
    /* slow descending scan line (theme accent) so an empty sky still has motion */
    {
        const int sy = (int)((t / 40u) % (uint32_t)(96));
        if (ly == sy || ly == sy + 1) {
            const uint16_t sc = lv_fd_ink(C17_HOT, X0, y);
            for (int lx = 2; lx < LV_PG_FX_S - 2; ++lx)
                row[X0 + lx] = lv_mix(row[X0 + lx], sc, ly == sy ? 7 : 3, 16);
        }
    }
}
static void lv_fd_rim_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    if (ly < 2 || ly > LV_PG_FX_S - 3) {
        for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = lv_fd_ink((ly == 0 || ly == LV_PG_FX_S - 1) ? C17_T1 : C17_MID, x, y);
    } else {
        row[X0] = row[X0 + LV_PG_FX_S - 1] = lv_fd_ink(C17_T1, X0, y);
        row[X0 + 1] = row[X0 + LV_PG_FX_S - 2] = lv_fd_ink(C17_MID, X0 + 1, y);
    }
}
static void lv_fd_hunt_row(uint16_t *row, int y)
{
    lv_fd_calc();
    lv_fd_sky_row(row, y);
    for (int i = 0; i < LV_FD_NFLY; ++i) if (lv_fd_vis[i].on) {
        const int x0 = LV_PG_FX_X0 + lv_fd_vis[i].cx - 16;
        const int y0 = LV_PG_FX_Y0 + lv_fd_vis[i].cy - 16;
        lv_fd_icon2x_row(row, y, lv_fd_vis[i].icon, x0, y0);
    }
    lv_fd_rim_row(row, y);
}
static void lv_fd_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (lv_fd_active()) lv_fd_hunt_row(row, y); else lv_fd_flat_face_row(row, y, fr);
}
/* lower-panel chips: same recipe as LOGbot / RADARbot (D-grey frame, black well, theme-ink when selected, flash). */
static void lv_fd_btn(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash)
{
    const uint16_t fr = lv_rgb(41, 52, 66);
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        const int o = (x == x0 || x == x1 || y == y0 || y == y1);
        uint16_t c = o ? fr : lv_rgb(0, 0, 0);
        if (lit && o) c = lv_fd_ink(C17_HOT, x, y);
        else if (lit && !o) c = lv_fd_ink(C17_T1, x, y);
        if (flash) c = lv_hi(c);
        const int bx = x - LV_CB_PX0, by = y - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
    if (!lab) return;
    const int lw = (int)strlen(lab) * 6 - 1, cx = (x0 + x1 - lw) / 2, cy = (y0 + y1 - 6) / 2;
    for (const char *p = lab; *p; ++p) lv_c17_char(cx + (int)(p - lab) * 6, cy, *p, lit ? C17_LEAD : C17_BODY, lit ? C17_T1 : C17_NONE, C17_NONE);
}
static int lv_fd_list_n(void)
{
    int n = 0;
    for (int i = 0; i < lv_fd_ncap; ++i) if (lv_fd_mode_shows(lv_fd_cap[i].kind)) ++n;
    return n;
}
/* visible list rows, newest first. Returns capture index for visual row r, or -1. */
static int lv_fd_list_ix(int r)
{
    int k = 0;
    for (int i = lv_fd_ncap - 1; i >= 0; --i) {
        if (!lv_fd_mode_shows(lv_fd_cap[i].kind)) continue;
        if (k == r) return i;
        ++k;
    }
    return -1;
}
static int lv_fd_list_rows_vis(void)
{
    int n = lv_fd_list_n();
    if (n > 2) n = 2;
    return n;
}
/* status strip uses 222-228; list rows live in 229-253 so they never cover EX.DATA */
#define LV_FD_ROW_Y0 229
static void lv_fd_list_geom(int nvis, int r, int *y0, int *y1)
{
    if (nvis <= 1) { *y0 = LV_FD_ROW_Y0; *y1 = LV_FD_LIST_Y1; return; }
    const int mid = (LV_FD_ROW_Y0 + LV_FD_LIST_Y1) / 2;
    if (r == 0) { *y0 = LV_FD_ROW_Y0; *y1 = mid; }
    else { *y0 = mid + 1; *y1 = LV_FD_LIST_Y1; }
}
static void lv_fd_text_line(int x, int y, const char *s, int fg, int g1)
{
    for (int i = 0; s[i]; ++i) lv_c17_char(x + i * 6, y, s[i], fg, g1, C17_NONE);
}
static void lv_fd_ms_mmss(char *out, int n, uint32_t ms)
{
    uint32_t s = ms / 1000u;
    snprintf(out, (size_t)n, "%02u:%02u", (unsigned)((s / 60u) % 100u), (unsigned)(s % 60u));
}
static void lv_fd_panel_list(void)
{
    const int PX0 = LV_CB_PX0;
    char st[24];
    const int n = lv_fd_list_n();
    if (n <= 0) snprintf(st, sizeof st, "SCAN  0 CAP");
    else snprintf(st, sizeof st, "%d CAP", n);
    /* EX.DATA starts at PX0+104, same as RADARbot; status left of it. */
    st[16] = 0;
    lv_fd_text_line(PX0 + 6, 223, st, C17_TAG, C17_T1);
    const char *EX = "EX.DATA";
    lv_fd_text_line(PX0 + 104, 223, EX, C17_MID, C17_NONE);
    const int nvis = lv_fd_list_rows_vis();
    if (nvis <= 0) {
        lv_fd_text_line(PX0 + 6, 236, "NO TGT", C17_BODY, C17_NONE);
        return;
    }
    /* when there is at least one capture, the status line shares the first row's top; names go under it if 1 row, or split if 2. */
    for (int r = 0; r < nvis; ++r) {
        const int ix = lv_fd_list_ix(r);
        if (ix < 0) continue;
        const LvFdCap &c = lv_fd_cap[ix];
        int y0, y1; lv_fd_list_geom(nvis, r, &y0, &y1);
        /* one-row layout: status already at 223; name at 236. two-row: each row is a name, status stays on top of row 0. */
        const int ty = (y0 + y1 - 6) / 2;
        char line[24];
        const char tag = (c.kind == LV_FD_KIND_DRONE) ? 'D' : 'F';
        snprintf(line, sizeof line, "%c %s  %d", tag, c.shortn, c.rssi);
        line[22] = 0;
        lv_fd_text_line(PX0 + 6, ty, line, C17_LEAD, C17_T1);
    }
}
static void lv_fd_panel_info(void)
{
    if (lv_fd_expand < 0 || lv_fd_expand >= lv_fd_ncap) return;
    const LvFdCap &c = lv_fd_cap[lv_fd_expand];
    const int PX0 = LV_CB_PX0;
    const char *EX = "EX.DATA";
    lv_fd_text_line(PX0 + 104, 222, EX, C17_MID, C17_NONE);
    char line[24];
    int y = 222;
    if (c.kind == LV_FD_KIND_DRONE) {
        lv_fd_text_line(PX0 + 6, y, "DRONE", C17_LEAD, C17_T1); y += 8;
        snprintf(line, sizeof line, "RID %s", c.rid); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "%s  %s", c.maker, c.model); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_TAG, C17_T1); y += 8;
        snprintf(line, sizeof line, "RSSI %d", c.rssi); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "SSID %s", c.ssid); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "BLE %s", c.ble); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "LAT %s", c.lat); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "LON %s", c.lon); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE);
    } else {
        lv_fd_text_line(PX0 + 6, y, "FLOCK", C17_LEAD, C17_T1); y += 8;
        snprintf(line, sizeof line, "TYPE %s", c.ftype); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_TAG, C17_T1); y += 8;
        snprintf(line, sizeof line, "MATCH %s", c.match); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "RSSI %d", c.rssi); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        char a[8], b[8]; lv_fd_ms_mmss(a, 8, c.first_ms); lv_fd_ms_mmss(b, 8, c.last_ms);
        snprintf(line, sizeof line, "FIRST %s", a); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        snprintf(line, sizeof line, "LAST %s", b); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8;
        if (c.ssid && c.ssid[0]) { snprintf(line, sizeof line, "SSID %s", c.ssid); line[22] = 0; lv_fd_text_line(PX0 + 6, y, line, C17_BODY, C17_NONE); y += 8; }
        lv_fd_text_line(PX0 + 6, y, "TAP: LIST", C17_MID, C17_NONE);
    }
}
static void lv_fd_panel_render(void)
{
    lv_fd_calc();
    for (int by = 0; by < LV_CB_PH; ++by) {
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    if (lv_fd_expand >= 0) {
        lv_fd_panel_info();
        return;
    }
    lv_fd_panel_list();
    for (int i = 0; i < LV_FD_NMODE; ++i) {
        const int flash = (lv_fd_flash_id == i && (int32_t)(lv_fd_flash_t - lv_now) > 0);
        lv_fd_btn(LV_FD_TAB[i].x0, LV_FD_TAB[i].y0, LV_FD_TAB[i].x1, LV_FD_TAB[i].y1, LV_FD_MLAB[i], lv_fd_mode == i, flash);
    }
}
static void lv_fd_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH || !lv_c17_bufp) return;
    if (y == LV_CB_PY0) lv_fd_panel_render();
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
static const char *lv_fd_tap(int x, int y)
{
    if (lv_fd_expand >= 0) {
        if (x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH) {
            lv_fd_expand = -1; lv_pg_dirty = true; return "fdsub-collapse";
        }
        return "fdsub-none";   /* hunt stays on top; a tap in the sky does not open an upper info view */
    }
    for (int i = 0; i < LV_FD_NMODE; ++i) if (lv_in(LV_FD_TAB[i], x, y)) {
        lv_fd_mode = i; lv_fd_flash_id = i; lv_fd_flash_t = lv_now + 160; lv_pg_dirty = true;
        return i == 0 ? "fdsub-all" : i == 1 ? "fdsub-drone" : i == 2 ? "fdsub-flock" : "fdsub-log";
    }
    const int nvis = lv_fd_list_rows_vis();
    if (nvis > 0 && x >= LV_CB_PX0 + 4 && x <= LV_CB_PX0 + LV_CB_PW - 5 && y >= LV_FD_LIST_Y0 && y <= LV_FD_LIST_Y1) {
        for (int r = 0; r < nvis; ++r) {
            int y0, y1; lv_fd_list_geom(nvis, r, &y0, &y1);
            if (y >= y0 && y <= y1) {
                const int ix = lv_fd_list_ix(r);
                if (ix >= 0) { lv_fd_expand = ix; lv_pg_dirty = true; return "fdsub-expand"; }
            }
        }
    }
    return "fdsub-none";
}
#else
#define lv_fd_active() false
#endif
