/* MOCK (rev7.0 LOGbot subscreen, landscape Adv). NOT firmware. Built on the rev6.8 tree (lv_land66.h / lv_land68_chrome.h UNCHANGED).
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
        /* rev7.0c: the health strip as a banner at the top INSIDE the art box, drawn by the real strip drawer fitted to the box width. */
        const int BH = getenv("LC70C") ? (36 * L66_NS + 86) / 172 : 0;   /* rev7.0c: banner height 25 */
        const LsW WA{L66_NX, L66_NY + BH, L66_NS, L66_NS - BH}, WB{0, 40, 320, 198}, WC{LV_PG_FX_X0, LV_PG_FX_Y0, LV_PG_FX_S, LV_PG_FX_S};
        LsLay LA, LB, LC; ls_layout(WA, LA); ls_layout(WB, LB); ls_layout(WC, LC);
        const LsS SB{0, 80, 2}, SC{34, 43, 34};
        static uint16_t row[320];
        for (int y = 0; y < 240; ++y) { memcpy(row, &A[y * 320], 640); ls_win_row(row, y, WA, LA); memcpy(&A[y * 320], row, 640); }
        if (BH) {
            /* real CYD strip pixels (lv_ls_strip_row, 172x36 at x34..205), area-averaged (box filter) down to the box width 121 x 25
             * (uniform scale 121/172, aspect kept), then back to RGB565. LC_NN=1 selects plain nearest-neighbour instead. */
            static uint16_t strip[36][172]; static uint16_t c2[240];
            for (int r = 0; r < 36; ++r) { memcpy(c2, fb[34 + r], 480); lv_ls_strip_row(c2, 34 + r); for (int x = 0; x < 172; ++x) strip[r][x] = c2[34 + x]; }
            const bool nn = getenv("LC_NN") != nullptr;
            auto un = [](uint16_t v, int ch) { if (ch == 1) { const int g = (v >> 5) & 63; return (g << 2) | (g >> 4); } const int c = ch == 0 ? (v >> 11) & 31 : v & 31; return (c << 3) | (c >> 2); };
            auto q5 = [](int v) { int b = 0, bd = 999; for (int i = 0; i < 32; ++i) { const int e = (i << 3) | (i >> 2), d = abs(e - v); if (d < bd) { bd = d; b = i; } } return b; };
            auto q6 = [](int v) { int b = 0, bd = 999; for (int i = 0; i < 64; ++i) { const int e = (i << 2) | (i >> 4), d = abs(e - v); if (d < bd) { bd = d; b = i; } } return b; };
            for (int dy = 0; dy < BH; ++dy) for (int dx = 0; dx < L66_NS; ++dx) {
                uint16_t o;
                if (nn) o = strip[dy * 36 / BH][dx * 172 / L66_NS];
                else {
                    const double x0 = dx * 172.0 / L66_NS, x1 = (dx + 1) * 172.0 / L66_NS, y0 = dy * 36.0 / BH, y1 = (dy + 1) * 36.0 / BH;
                    double acc[3] = {0, 0, 0}, wsum = 0;
                    for (int sy = (int)y0; sy < 36 && sy < y1; ++sy) { const double wy = fmin(y1, sy + 1.0) - fmax(y0, (double)sy); if (wy <= 0) continue;
                        for (int sx = (int)x0; sx < 172 && sx < x1; ++sx) { const double wx = fmin(x1, sx + 1.0) - fmax(x0, (double)sx); if (wx <= 0) continue;
                            const double w = wx * wy; wsum += w; for (int ch = 0; ch < 3; ++ch) acc[ch] += w * un(strip[sy][sx], ch); } }
                    o = (uint16_t)((q5((int)lround(acc[0] / wsum)) << 11) | (q6((int)lround(acc[1] / wsum)) << 5) | q5((int)lround(acc[2] / wsum)));
                }
                A[(L66_NY + dy) * 320 + L66_NX + dx] = o;
            }
            printf("LOGMOCK banner BH=%d box x%d..%d y%d..%d log window y%d..%d cols=%d lines=%d entries=%d\n", BH, L66_NX, L66_NX + L66_NS - 1, L66_NY, L66_NY + BH - 1, WA.Y, WA.Y + WA.H - 1, WA.cols(), WA.nl(), LA.n);
        }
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
    for (int y = 0; y < 135; ++y) l66_int_row(y, &in[y * 240]);
    snprintf(p, sizeof p, "%s/%s_extraw.rgb", outd, tag); wr565(p, raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extA.rgb", outd, tag); wr565(p, A, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extB.rgb", outd, tag); wr565(p, sub ? B : raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", outd, tag); wr565(p, in, 135 * 240);
    printf("LOGMOCK ilab=%d\n", l66_nilab);
    return 0;
}
