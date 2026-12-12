/* rev7.0b: INT = health strip (real lv_ls_strip_row, 1:1) above the 7 chips; chips re-laid by the real lv_lsb_btn in the panel, scaled by l66.
 * MOCK (rev7.0 LOGbot subscreen, landscape Adv). NOT firmware. Built on the rev6.8 tree (lv_land66.h / lv_land68_chrome.h UNCHANGED).
 * The REAL sim_live (v1.2.37 lv_core.h, lv_pager_logsub.h, lv_log.h) runs the tour: tap the LOGbot face -> LOGbot subscreen
 * (lv_ls_enter, variant B) -> chip taps (lv_lsb_tap). Then:
 *   cyd   : the portrait frame the sim drew (CYD original), 240x320
 *   extraw: rev6.8 compositor EXT 320x240 as is (log window = face art scaled to the 121 px box) - reference only
 *   extA  : MOCK A  = locked EXT chrome (pins, banner, 148 face window, plate, art box x99-219 y57-177) with the log window drawn
 *                     NATIVE 1:1 in the art box (121 x 121: 28 cols x 15 lines)
 *   extB  : MOCK B  = full-width readout on a 320x240 band (G2 precedent): health strip across the top, log window below
 *                     (78 cols x 26 lines), no chrome
 *   int   : INT 240x135 = the REAL panel (filter + action chips) through the l66 INT path; chip labels 1:1, centred in the scaled
 *           chip with the l66_layout_ctl rule (incl. the rev6.8b `dt == 3 -> +2` label offset)
 * The log window / strip drawers below are the v1.2.37 lv_lsb_face_row / lv_lsb_layout / lv_ls_strip_row bodies with the window
 * rect and the column / line counts as parameters. Fidelity gate: the same code with the CYD parameters must equal the sim frame.
 * Build: g++ -O1 -std=c++17 $(cat mock/tour/sim_flags.txt) -DLV_LAND66=1 -w tools/adv_land66/logmock.cpp -o logmock -lz */
#include <stdint.h>
#include <vector>
#include <string>
static void ls_tick(void);
#define SIM_TICK_HOOK ls_tick
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "../../src/live/lv_land66.h"
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
/* sim stand-ins: SD free space is a FIXED host stand-in (the sim's own hook reads the host disk, which changes every run);
 * LS_NOSD=1 = no card: the sd hook reports 0 and the save hook is removed, so SAVE takes the real path (lv_lsb_save_ok = -1 -> "SD ERR"). */
static bool ls_hooked = false;
static void ls_tick(void)
{
    if (!ls_hooked && lv_log_sd_hook) {
        ls_hooked = true;
        if (getenv("LS_NOSD")) { lv_log_sd_hook = [](uint32_t *, uint32_t *) -> int { return 0; }; lv_log_save_hook = nullptr; }   /* no card: SD cell NONE, SAVE -> SD ERR */
        else lv_log_sd_hook = [](uint32_t *fr, uint32_t *sz) -> int { *fr = 14900; *sz = 30436; return 1; };
    }
}
/* ---- window geometry ---- */
struct LsW { int X, Y, W, H; int x0() const { return X + 4; } int x1() const { return X + W - 5; } int y0() const { return Y + 3; } int y1() const { return Y + H - 4; }
             int cols() const { return (x1() - x0() + 1) / 4; } int nl() const { return (y1() - y0() + 1 - 3) / LV_LSB_PITCH; } };
static void ls_put35(uint16_t *row, const LsW &w, int x, int y, int gy, char ch, int role)
{
    const int bit = y - gy;
    if (bit < 0 || bit > 4 || y < w.y0() || y > w.y1()) return;
    int uc = (unsigned char)ch; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) return;
    const uint16_t g = LV_F35[uc - 32];
    for (int c = 0; c < 3; ++c) if (g >> (14 - (bit * 3 + c)) & 1) { const int px = x + c; if (px >= w.x0() && px <= w.x1()) row[px] = lv_lb_ink(role, px, y); }
}
static void ls_text35(uint16_t *row, const LsW &w, int y, int x, int gy, const char *s, int n, int role) { for (int i = 0; i < n && s[i]; ++i) ls_put35(row, w, x + i * 4, y, gy, s[i], role); }
struct LsLay { int n; uint32_t seq[64]; int line0[64], nl[64]; };
static void ls_layout(const LsW &w, LsLay &L)
{
    const int NL = w.nl(); const uint32_t end = lv_lsb_end();
    uint32_t sq[64]; int nlx[64]; int ne = 0, used = 0;
    uint32_t lo = lv_log_first(); if (lo < lv_lsb_from) lo = lv_lsb_from;
    for (uint32_t s = end; s > lo && ne < NL; ) {
        --s; const LvLogE *e = lv_log_at(s); if (!e || !lv_lsb_match(*e)) continue;
        int st[LV_LSB_MAXL], ln[LV_LSB_MAXL]; const int Ln = lv_lsb_wrap(e->t, w.cols() - LV_LSB_IND, st, ln);
        if (used + Ln > NL) break;
        sq[ne] = s; nlx[ne] = Ln; used += Ln; ++ne;
    }
    int line = NL - used; L.n = ne;
    for (int i = 0; i < ne; ++i) { const int j = ne - 1 - i; L.seq[i] = sq[j]; L.nl[i] = nlx[j]; L.line0[i] = line; line += nlx[j]; }
}
static void ls_win_row(uint16_t *row, int y, const LsW &w, const LsLay &L)
{
    if (y < w.Y || y > w.Y + w.H - 1) return;
    const uint16_t fill = lv_rgb(3, 5, 9); const int XE = w.X + w.W - 1, YE = w.Y + w.H - 1;
    for (int x = w.X; x <= XE; ++x) row[x] = fill;
    if (y == w.Y || y == YE || y == w.Y + 1 || y == YE - 1) { for (int x = w.X; x <= XE; ++x) row[x] = lv_lb_ink((y == w.Y || y == YE) ? C17_T1 : C17_MID, x, y); return; }
    row[w.X] = row[XE] = lv_lb_ink(C17_T1, w.X, y);
    row[w.X + 1] = row[XE - 1] = lv_lb_ink(C17_MID, w.X + 1, y);
    if (y < w.y0() || y > w.y1()) return;
    const int gy0 = w.y0() + 3; const int li = (y - gy0) / LV_LSB_PITCH; if (y < gy0 || li >= w.nl()) return;
    const int gy = gy0 + li * LV_LSB_PITCH;
    if (L.n == 0) {
        if (li == w.nl() / 2 - 1) {
            const char *m = lv_lsb_from ? "CLEARED" : (lv_lsb_filt == LV_LSB_ALL ? "NO LOG YET" : "NO LINES");
            const int mw = (int)strlen(m) * 4 - 1; ls_text35(row, w, y, w.X + (w.W - mw) / 2, gy, m, 24, C17_MID);
        }
        return;
    }
    for (int i = 0; i < L.n; ++i) {
        const int l0 = L.line0[i]; if (li < l0 || li >= l0 + L.nl[i]) continue;
        const LvLogE *e = lv_log_at(L.seq[i]); if (!e) return;
        const bool newest = (i == L.n - 1);
        const bool flare = newest && !lv_lsb_paused && (int32_t)(lv_now - e->ms) < 400;
        int st[LV_LSB_MAXL], ln[LV_LSB_MAXL]; lv_lsb_wrap(e->t, w.cols() - LV_LSB_IND, st, ln);
        const int k = li - l0;
        if (newest) for (int x = w.x0() - 1; x <= w.x1() + 1; ++x) if (y >= gy - 1 && y <= gy + 5) row[x] = lv_mix(row[x], lv_lb_ink(C17_T1, x, y), 3, 8);
        if (k == 0) { char ts[8]; lv_log_stamp(e->ms, ts); ls_text35(row, w, y, w.x0(), gy, ts, 5, newest ? C17_HOT : C17_MID); }
        const int age = L.n - 1 - i;
        const int role = newest ? (flare ? C17_HOT : C17_LEAD) : (age <= 2 ? C17_TAG : C17_BODY);
        ls_text35(row, w, y, w.x0() + LV_LSB_IND * 4 + 1, gy, e->t + st[k], ln[k], role);
        return;
    }
}
/* health strip (lv_ls_strip_row body): 4 cells SX0 + i*SW, rows top..top+35 (CYD: x34, 43 wide, top 34) */
struct LsS { int SX0, SW, top; };
static void ls_cell(uint16_t *row, int y, const LsS &S, int ci, int gy, const char *s, int role)
{
    const int w = (int)strlen(s) * 6 - 1, x0 = S.SX0 + ci * S.SW + (S.SW - w) / 2;
    lv_lb_gl_row(row, y, x0, gy, s, role, S.SX0, S.SX0 + 4 * S.SW - 1);
}
static void ls_strip_row(uint16_t *row, int y, const LsS &S)
{
    if (y < S.top || y > S.top + 35) return;
    const uint16_t fill = lv_rgb(24, 24, 24);
    for (int x = S.SX0; x < S.SX0 + 4 * S.SW; ++x) row[x] = fill;
    if (y >= S.top + 4 && y <= S.top + 30) for (int i = 1; i < 4; ++i) row[S.SX0 + i * S.SW - 1] = lv_lb_ink(C17_T1, S.SX0 + i * S.SW, y);
    const uint32_t sec = lv_now / 1000u;
    char up[12]; snprintf(up, sizeof up, "%u:%02u:%02u", (unsigned)(sec / 3600), (unsigned)(sec / 60 % 60), (unsigned)(sec % 60));
    char hp[12]; if (lv_log_heap_hook) { const uint32_t hb = lv_log_heap_hook(); snprintf(hp, sizeof hp, "%u.%uK", (unsigned)(hb / 1024u), (unsigned)(hb % 1024u * 10u / 1024u)); } else snprintf(hp, sizeof hp, "--");
    char tp[12]; if (lv_ls_tx >= 0) snprintf(tp, sizeof tp, "%d/%d", lv_ls_tx, lv_ls_ty); else snprintf(tp, sizeof tp, "NO TAP");
    char ta[12]; if (lv_ls_tx >= 0) { const uint32_t ag = (lv_now - lv_lsb_tap_t) / 1000u; if (ag < 60) snprintf(ta, sizeof ta, "%us AGO", (unsigned)ag); else snprintf(ta, sizeof ta, "%um AGO", (unsigned)(ag / 60 > 99 ? 99 : ag / 60)); } else snprintf(ta, sizeof ta, "--");
    char sd0[8], sd1[12];
    if (lv_lsb_sd == 1) { snprintf(sd0, sizeof sd0, "SD OK"); if (lv_lsb_sd_free >= 10240u) snprintf(sd1, sizeof sd1, "%u.%uG", (unsigned)(lv_lsb_sd_free / 1024u), (unsigned)(lv_lsb_sd_free % 1024u * 10u / 1024u)); else snprintf(sd1, sizeof sd1, "%uM", (unsigned)lv_lsb_sd_free); }
    else if (lv_lsb_sd == 0) { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, "NONE"); }
    else if (lv_lsb_sd == -2) { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, ".."); }
    else { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, "--"); }
    const int g0 = S.top + 3, g1 = S.top + 13, g2 = S.top + 23;
    ls_cell(row, y, S, 0, g0, sd0, C17_MID);      ls_cell(row, y, S, 0, g1, sd1, C17_LEAD);   ls_cell(row, y, S, 0, g2, lv_lsb_sd == 1 ? "FREE" : "", C17_MID);
    ls_cell(row, y, S, 1, g0, "TOUCH", C17_MID);  ls_cell(row, y, S, 1, g1, tp, C17_LEAD);    ls_cell(row, y, S, 1, g2, ta, C17_MID);
    ls_cell(row, y, S, 2, g0, "HEAP", C17_MID);   ls_cell(row, y, S, 2, g1, hp, C17_LEAD);    ls_cell(row, y, S, 2, g2, "FREE", C17_MID);
    ls_cell(row, y, S, 3, g0, "UPTIME", C17_MID); ls_cell(row, y, S, 3, g1, up, C17_LEAD);    ls_cell(row, y, S, 3, g2, "H:M:S", C17_MID);
}
/* ---- INT labels: the chips are drawn by the real lv_lsb_btn into the panel; labels are pasted 1:1, centred in the scaled chip ---- */
static void ls_int_labels(void)
{
    l66_nilab = 0;
    const bool sv = (int32_t)(lv_now - lv_lsb_save_t) < 1200 && lv_lsb_save_t;
    const char *lab[7] = { "ALL", "WIFI", "BLE", "SYS", lv_lsb_paused ? "PAUSE" : "LIVE", "CLEAR",
                           sv ? (lv_lsb_save_ok > 0 ? "SAVED" : lv_lsb_save_ok == 0 ? "EMPTY" : "SD ERR") : "SAVE" };
    for (int i = 0; i < 7; ++i) {
        const LvRect r = i < 4 ? LV_LSB_F[i] : LV_LSB_A[i - 4];
        const int lw = (int)strlen(lab[i]) * 6 - 1, cx = (r.x0 + r.x1 - lw) / 2, cy = (r.y0 + r.y1 - 6) / 2;   /* lv_lsb_btn's own placement */
        const int cx0 = r.x0 - L66_PX, cy0 = r.y0 - L66_PY, cx1 = r.x1 - L66_PX, cy1 = r.y1 - L66_PY;       /* chip cell, panel coords */
        const int rx = cx - L66_PX, ry = cy - L66_PY, w = lw, h = 7;
        const int dl = rx - cx0, dr = cx1 - (rx + w - 1), dt = ry - cy0, db = cy1 - (ry + h - 1);
        int DX0, DX1, DY0, DY1; l66_dspan(L66_I240, L66_IW, cx0, cx1, &DX0, &DX1); l66_dspan(L66_I135, L66_IH, cy0, cy1, &DY0, &DY1);
        int px, py;
        if (abs(dl - dr) <= 1) px = (DX0 + DX1 + 1 - w) / 2; else if (dl < dr) px = DX0 + dl; else px = DX1 - dr - w + 1;
        if (abs(dt - db) <= 1) py = (DY0 + DY1 + 1 - h) / 2; else if (dt < db) py = DY0 + dt; else py = DY1 - db - h + 1;
        if (dt == 3) py += 2;   /* rev6.8b label rule, as l66_layout_ctl */
        l66_add_ilab(rx - 1, ry - 1, w + 2, h + 2, px - 1, py - 1);   /* 1 px margin: the lit chip's glyph halo */
    }
}

/* ---- rev7.0b INT: strip above the chips ---- */
/* Panel rows (portrait, panel y = screen y - 220): filter chips rows PF0..PF1, action chips rows PA0..PA1.
 * Chosen so the l66 INT row map puts: strip INT y5..40, gap, filters INT y46..79 (34 px), gap, actions INT y86..124 (39 px). */
#define LB_PF0 24
#define LB_PF1 41
#define LB_PA0 45
#define LB_PA1 65
#define LB_STRIP_Y 5
static void lb_panel_chips(void)
{
    /* the real chip drawer (lv_lsb_btn) with the rows moved; x positions, labels, lit / flash states unchanged */
    lv_ls_rkey = lv_lsb_key();
    for (int i = 0; i < 4; ++i)
        lv_lsb_btn(LV_LSB_F[i].x0, LB_PF0 + L66_PY, LV_LSB_F[i].x1, LB_PF1 + L66_PY, LV_LSB_FLAB[i], lv_lsb_filt == i, lv_lsb_flashing(i));
    const char *pause = lv_lsb_paused ? "PAUSE" : "LIVE";
    const bool sv = (int32_t)(lv_now - lv_lsb_save_t) < 1200 && lv_lsb_save_t;
    const char *save  = sv ? (lv_lsb_save_ok > 0 ? "SAVED" : lv_lsb_save_ok == 0 ? "EMPTY" : "SD ERR") : "SAVE";
    lv_lsb_btn(LV_LSB_A[0].x0, LB_PA0 + L66_PY, LV_LSB_A[0].x1, LB_PA1 + L66_PY, pause, lv_lsb_paused, lv_lsb_flashing(4));
    lv_lsb_btn(LV_LSB_A[1].x0, LB_PA0 + L66_PY, LV_LSB_A[1].x1, LB_PA1 + L66_PY, "CLEAR", 0, lv_lsb_flashing(5));
    lv_lsb_btn(LV_LSB_A[2].x0, LB_PA0 + L66_PY, LV_LSB_A[2].x1, LB_PA1 + L66_PY, save, ((int32_t)(lv_now - lv_lsb_save_t) < 1200 && lv_lsb_save_t), lv_lsb_flashing(6));
}
static void lb_int_labels(void)
{
    l66_nilab = 0;
    const bool sv = (int32_t)(lv_now - lv_lsb_save_t) < 1200 && lv_lsb_save_t;
    const char *lab[7] = { "ALL", "WIFI", "BLE", "SYS", lv_lsb_paused ? "PAUSE" : "LIVE", "CLEAR",
                           sv ? (lv_lsb_save_ok > 0 ? "SAVED" : lv_lsb_save_ok == 0 ? "EMPTY" : "SD ERR") : "SAVE" };
    for (int i = 0; i < 7; ++i) {
        const LvRect r0 = i < 4 ? LV_LSB_F[i] : LV_LSB_A[i - 4];
        const int y0 = (i < 4 ? LB_PF0 : LB_PA0) + L66_PY, y1 = (i < 4 ? LB_PF1 : LB_PA1) + L66_PY;
        const int lw = (int)strlen(lab[i]) * 6 - 1, cx = (r0.x0 + r0.x1 - lw) / 2, cy = (y0 + y1 - 6) / 2;   /* lv_lsb_btn's own placement */
        const int cx0 = r0.x0 - L66_PX, cy0 = y0 - L66_PY, cx1 = r0.x1 - L66_PX, cy1 = y1 - L66_PY;
        const int rx = cx - L66_PX, ry = cy - L66_PY, w = lw, h = 7;
        const int dl = rx - cx0, dr = cx1 - (rx + w - 1), dt = ry - cy0, db = cy1 - (ry + h - 1);
        int DX0, DX1, DY0, DY1; l66_dspan(L66_I240, L66_IW, cx0, cx1, &DX0, &DX1); l66_dspan(L66_I135, L66_IH, cy0, cy1, &DY0, &DY1);
        int px, py;
        if (abs(dl - dr) <= 1) px = (DX0 + DX1 + 1 - w) / 2; else if (dl < dr) px = DX0 + dl; else px = DX1 - dr - w + 1;
        if (abs(dt - db) <= 1) py = (DY0 + DY1 + 1 - h) / 2; else if (dt < db) py = DY0 + dt; else py = DY1 - db - h + 1;
        if (dt == 3) py += 2;   /* rev6.8b label rule */
        l66_add_ilab(rx - 1, ry - 1, w + 2, h + 2, px - 1, py - 1);
        printf("LBL %s src(%d,%d) dt=%d -> (%d,%d) cell_int y %d..%d\n", lab[i], rx, ry, dt, px, py, DY0, DY1);
    }
}
static uint16_t lb_strip[36][240]; static uint8_t lb_stripm[36][240];
static void lb_strip_build(void)
{
    /* real lv_ls_strip_row (5x7 glyphs, 1:1), CYD rows 34..69 -> strip rows 0..35; drawn once on the panel field colour and once on
     * white, the difference is the strip's own pixels (fill, dividers, glyphs). Then centred horizontally on INT. */
    static uint16_t a[240], b[240];
    for (int r = 0; r < 36; ++r) {
        for (int x = 0; x < 240; ++x) { a[x] = lv_rgb(0, 4, 8); b[x] = 0xFFFF; }
        lv_ls_strip_row(a, 34 + r); lv_ls_strip_row(b, 34 + r);
        for (int x = 0; x < 240; ++x) { lb_strip[r][x] = a[x]; lb_stripm[r][x] = (a[x] != lv_rgb(0, 4, 8)) || (b[x] != 0xFFFF); }
    }
}
int main(int argc, char **argv)
{
    if (argc < 6) { fprintf(stderr, "usage: logmock <tour> <tmpdir> <outdir> <tag> <banner.bin>\n"); return 2; }
    const char *outd = argv[3], *tag = argv[4];
    if (!l66_init(malloc)) return 4;
    char *sa[3] = {argv[0], argv[1], argv[2]};
    const int rc = sim_main(3, sa);
    static LkIo s_gio{infl, ibuf}; lv_cb_io = &s_gio;
    setvbuf(stdout, nullptr, _IONBF, 0);
    char p[512];
    printf("LOGMOCK rc=%d scr=%d page=%d theme=%d ls_active=%d filt=%d paused=%d from=%u seq=%u now=%u save_ok=%d\n", rc, (int)lv_scr, lv_pg_page, (int)lv_theme, (int)lv_ls_active(), lv_lsb_filt, lv_lsb_paused, (unsigned)lv_lsb_from, (unsigned)lv_log_seq, (unsigned)lv_now, lv_lsb_save_ok);
    const int page = lv_pg_page; const bool sub = lv_ls_active();
    snprintf(p, sizeof p, "%s/%s_cyd.rgb", outd, tag); wr565(p, &fb[0][0], 240 * 320);
    l66_port_blit(0, 0, 240, 320, &fb[0][0]); l66_update(page, true);
    { FILE *f = fopen(argv[5], "rb"); if (!f || fread(l66_ban, 2, 23 * 318, f) != 23 * 318) { fprintf(stderr, "banner\n"); return 3; } fclose(f); }
    static uint16_t raw[240 * 320], A[240 * 320], B[240 * 320], in[135 * 240];
    for (int y = 0; y < 240; ++y) l66_ext_row(y, &raw[y * 320], page);
    memcpy(A, raw, sizeof raw);
    if (sub) {
        static const LsW WA{L66_NX, L66_NY, L66_NS, L66_NS}, WB{0, 40, 320, 198}, WC{LV_PG_FX_X0, LV_PG_FX_Y0, LV_PG_FX_S, LV_PG_FX_S};
        LsLay LA, LB, LC; ls_layout(WA, LA); ls_layout(WB, LB); ls_layout(WC, LC);
        const LsS SB{0, 80, 2}, SC{34, 43, 34};
        static uint16_t row[320];
        for (int y = 0; y < 240; ++y) { memcpy(row, &A[y * 320], 640); ls_win_row(row, y, WA, LA); memcpy(&A[y * 320], row, 640); }
        for (int y = 0; y < 240; ++y) { memset(row, 0, sizeof row); ls_strip_row(row, y, SB); ls_win_row(row, y, WB, LB); memcpy(&B[y * 320], row, 640); }
        long dw = 0, ds = 0; static uint16_t c[240];
        for (int y = 0; y < 320; ++y) {
            if (y >= WC.Y && y < WC.Y + WC.H) { memcpy(c, fb[y], 480); ls_win_row(c, y, WC, LC);
                for (int x = WC.X; x < WC.X + WC.W; ++x) dw += c[x] != fb[y][x]; }
            if (y >= SC.top && y <= SC.top + 35) { memcpy(c, fb[y], 480); ls_strip_row(c, y, SC); for (int x = SC.SX0; x < SC.SX0 + 4 * SC.SW; ++x) ds += c[x] != fb[y][x]; }
        }
        printf("LOGMOCK fidelity win_px_diff=%ld strip_px_diff=%ld  cols/nl A=%d/%d B=%d/%d CYD=%d/%d  entries A=%d B=%d CYD=%d\n", dw, ds, WA.cols(), WA.nl(), WB.cols(), WB.nl(), WC.cols(), WC.nl(), LA.n, LB.n, LC.n);
        ls_int_labels();
    }
    if (sub && getenv("LS70B")) {
        /* rev7.0b: re-lay the panel chips (text pass + text-free pass), new label layout, then the strip on INT */
        static uint16_t keep_pan[71 * 152], keep_nt[71 * 152];
        memcpy(keep_pan, l66_pan, sizeof keep_pan); memcpy(keep_nt, l66_pannt, sizeof keep_nt);
        const uint16_t bg = lv_rgb(0, 4, 8);
        for (int pass = 0; pass < 2; ++pass) {
            lv_notext = pass == 0;
            for (int y = 2; y <= 68; ++y) for (int x = 2; x <= 149; ++x) lv_c17_buf[y][x] = bg;
            lb_panel_chips();
            memcpy(pass == 0 ? l66_pannt : l66_pan, lv_c17_buf, 71 * 152 * 2);
        }
        lv_notext = 0;
        lb_int_labels();
        { static uint16_t nt[135 * 240]; for (int y = 0; y < 135; ++y) l66_int_row(y, &nt[y * 240]);   /* text-free INT (chips without labels), for the gap measurement */
          snprintf(p, sizeof p, "%s/%s_intnt.rgb", outd, tag); wr565(p, nt, 135 * 240); }
    }
    for (int y = 0; y < 135; ++y) l66_int_row(y, &in[y * 240]);
    if (sub && getenv("LS70B")) {
        lb_strip_build();
        const int sx = (240 - 172) / 2;   /* strip 172 px wide (x34..205 on CYD), centred on INT 240 */
        for (int r = 0; r < 36; ++r) for (int x = 34; x <= 205; ++x) if (lb_stripm[r][x]) in[(LB_STRIP_Y + r) * 240 + sx + (x - 34)] = lb_strip[r][x];
        snprintf(p, sizeof p, "%s/%s_strip.rgb", outd, tag);
    }
    snprintf(p, sizeof p, "%s/%s_extraw.rgb", outd, tag); wr565(p, raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extA.rgb", outd, tag); wr565(p, A, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extB.rgb", outd, tag); wr565(p, sub ? B : raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", outd, tag); wr565(p, in, 135 * 240);
    printf("LOGMOCK ilab=%d\n", l66_nilab);
    return 0;
}
