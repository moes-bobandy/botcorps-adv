/* rev7.4 HACKbot (LV_SC_DL) full-screen harness, derived from radmock6.cpp (rev7.3 Dojo).
 * Renders lv_dl_scene natively into ONE 320x240 band (x -40..279, rows 0..239); INT = LOGbot terminal readout. MOCK ONLY. */
/* rev7.2c MOCK (RM_FULL=1: as rev7.2b but the control deck is removed and the freed rows show the city 1:1)
 * rev7.2b MOCK (RM_FULL=1: full-screen EXT scan tower + INT terminal / folders; without it = the rev7.2 harness, unchanged)
 * rev7.2 MOCK (Adv landscape): the GIBSON scan tower (LV_SC_RADAR) + its control deck on the locked rev6.6 chrome. MOCK ONLY.
 * The REAL sim_live (src/live/lv_core.h, lv_radar.h, lv_radar_pad.h) runs the tour; this program only composes the glass:
 *   chrome   : the locked rev6.6 / rev6.8 EXT template + themed chrome, sourced from the last HOME frame (GIBSONbot page 2) of the same theme, exactly as the home gate does
 *   EXT art  : the radar portrait frame window (65,88)-(174,197) (the same 110 x 110 window the pager pages use) nearest-scaled into the 121 px art box (l66_ext_row, unchanged)
 *   banner   : lv_scene_ticker rendered 318 wide on the radar screen (firmware behaviour: hunt bar while hunting), lv_tk_off = 260 (rev6.6 marquee position 2)
 *   INT      : the control deck (1,247)-(238,319) text-free re-render of lv_scene_radar, nearest-stretched 238 x 73 -> 240 x 135; every deck label pasted back 1:1 and centred in its button
 * usage: radmock <tour> <outdir> <tag> */
#include <stdint.h>
#define SIM_TICK_HOOK rm_tick
static void rm_tick(void);
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "../../src/live/lv_land66.h"
static uint16_t s_home[320][240]; static bool s_have_home = false;
static void rm_tick(void)
{
    if (lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_BOTPHEUS && !lv_pg_anim && !lv_pg_dragging) { memcpy(s_home, fb, sizeof s_home); s_have_home = true; }
}
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
/* deck geometry: PAD_X0..PAD_X1 x PAD_Y0..PAD_Y1 = (1,247)-(238,319) in lv_radar_pad.h */
#define DW 238
#define DH 73
static uint16_t dk_on[DH][DW], dk_nt[DH][DW];
static int dk_tgt = 0;
static void dk_blit(int x, int y, int w, int h, const uint16_t *px)
{
    lv_theme_ink(x, y, w, h, px);   /* the firmware's own re-ink on the way out (lv_blit_dirty), so the capture = the glass */
    for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) {
        const int X = x + c - PAD_X0, Y = y + r - PAD_Y0; if (X < 0 || X >= DW || Y < 0 || Y >= DH) continue;
        (dk_tgt == 1 ? dk_on : dk_nt)[Y][X] = px[r * w + c];
    }
}
static uint16_t bq[24][240];
static void bq_blit(int x, int y, int w, int h, const uint16_t *px) { for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) if (y + r < 24 && x + c < 240) bq[y + r][x + c] = px[r * w + c]; }
/* ==== rev7.2b: LOGbot rev7.0h log window renderer, VERBATIM from tools/adv_land66/logmock70h.cpp (ls_layout / ls_win_row = the v1.2.37 lv_lsb_layout / lv_lsb_face_row bodies with the window rect as parameters) ==== */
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

int main(int argc, char **argv)
{
    if (argc < 4) return 2;
    char *sa[3] = {argv[0], argv[1], argv[2]};
    if (!l66_init(malloc)) return 4;
    const int rc = sim_main(3, sa);
    static LkIo s_gio{infl, ibuf}; lv_cb_io = &s_gio;
    setvbuf(stdout, nullptr, _IONBF, 0);
    char p[512];
    printf("RADMOCK rc=%d scr=%d page=%d phase=%d round=%d tower=%d cam=%d nf=%d need=%d got=%d trace=%d sd=%d now=%u clip=%u\n", rc, (int)lv_scr, lv_pg_page, lv_dl_phase, lv_dl_round, lv_dl_tw + 1, lv_dl_cam_mode, lv_dl_nf, lv_dl_need, lv_dl_got, lv_dl_trace, (int)lv_dl_sd, (unsigned)lv_now, (unsigned)lv_clip_t);
    if (lv_scr != LV_SC_DL) { fprintf(stderr, "not on the HACKbot screen\n"); return 3; }
    /* the DL scene is a function of lv_now (+ the lv_dl_clk / state the last firmware frame already advanced): re-render it natively into ONE 320 x 240 band, portrait x -40..279, rows 0..239 */
    static uint16_t wb[240 * 320]; LvBand WB{wb, -40, 0, 320, 240};
    const uint32_t real = lv_now; lv_now = lv_clip_t;
    lv_dl_scene(WB, 0);
    lv_now = real;
#ifdef LV_RD_LAND_SPREAD
    { printf("TOWERS n=%d", lv_rd_n); for (int q = 0; q < lv_rd_n; ++q) { const LvTower &Q = lv_rd_tw[q]; int xa, xb, ya, yb; lv_rd_box(Q, 0, xa, xb, ya, yb); printf(" | i%d z%d x[%d,%d] y[%d,%d]", Q.i, (int)Q.Z, xa + 40, xb + 40, ya, yb); } printf("\n"); }
#endif
    long wf = 0; for (int y = 0; y < 240; ++y) for (int x = 0; x < 240; ++x) wf += wb[y * 320 + 40 + x] != fb[y][x];
    printf("RADMOCK full fidelity: 320-wide HACKbot band, centre 240 cols rows 0-239 vs glass diff=%ld\n", wf);
    if (getenv("RM_FIDMAP")) { int shown = 0; for (int y = 0; y < 240 && shown < 12; ++y) for (int x = 0; x < 240; ++x) if (wb[y * 320 + 40 + x] != fb[y][x]) { printf("RADMOCK fid diff first at (%d,%d) band=%04x glass=%04x\n", x, y, wb[y * 320 + 40 + x], fb[y][x]); ++shown; break; } }
    static uint16_t in2[135 * 240];
    /* INT: no HACKbot INT content in v1.2.37 (portrait CYD) -> the LOGbot rev7.0h terminal readout, as on the scan tower and the Dojo */
    for (int i = 0; i < 135 * 240; ++i) in2[i] = 0;
    { LsW w{0, 0, 240, 135}; LsLay Ly; ls_layout(w, Ly); for (int y = 0; y < 135; ++y) ls_win_row(&in2[y * 240], y, w, Ly); printf("RADMOCK int terminal cols=%d lines=%d entries=%d\n", w.cols(), w.nl(), Ly.n); }
    snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[2], argv[3]); wr565(p, wb, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[2], argv[3]); wr565(p, in2, 135 * 240);
    return 0;
}
