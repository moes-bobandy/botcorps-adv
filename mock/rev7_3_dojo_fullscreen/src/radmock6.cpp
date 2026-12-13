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
    printf("RADMOCK rc=%d scr=%d page=%d have_home=%d sel=%d fold=%d spoof_hi=%d spoof_sel=%d scan=%d closing=%d now=%u dojo_vt=%u t0=%u msg='%s'\n", rc, (int)lv_scr, lv_pg_page, (int)s_have_home, itw_mo_sel, mo_fold_sel, mo_spoof_hi, mo_spoof_sel, mo_scan_st, (int)mo_closing, (unsigned)lv_now, (unsigned)mo_clk.vt, (unsigned)itw_mo_t0, lv_tk_msg);
    if (lv_scr != LV_SC_MO || !s_have_home) { fprintf(stderr, "not on the Dojo / no home frame\n"); return 3; }
    /* chrome from the BOTpheus HOME frame of this theme (same compositor as the scan tower mock) */
    l66_port_blit(0, 0, 240, 320, &s_home[0][0]); l66_leads_update();
    { const LvRect rt = LV_R_TICK; (void)rt; }
    /* the Dojo scene is a function of lv_now (the Dojo clock): re-render it natively into ONE 320-wide band, portrait x -40..279, rows 24..239 */
    static uint16_t wb[216 * 320]; LvBand WB{wb, -40, 24, 320, 216};
    const uint32_t real = lv_now; lv_now = mo_clk.vt; mo_drop_el = -1;
    itw_mo_scene(WB, 0);
    lv_now = real;
    /* banner AFTER the scene (mo11_layout sets lv_tk_msg / lv_tk_alert): the firmware ticker, 318 wide, frozen at the line start */
    lv_tk_off = 314;
    { LvTickCtx c{1, 318}; LvBand B{l66_ban, 1, 1, 318, 23}; lv_scene_ticker(B, &c); }
    static uint16_t ext[240 * 320], ext2[240 * 320], in2[135 * 240];
    for (int y = 0; y < 240; ++y) l66_ext_row(y, &ext[y * 320], LV_PG_BOTPHEUS);
    memcpy(ext2, ext, 24 * 320 * 2);
    { const int t = lv_theme; const uint16_t sa = lv_hex(LV_ACC[t]), sf = lv_hex(LV_FRAME[t]), sh = lv_hex(LV_HDR[t]), sd = lv_hex(LV_ACCD[t]); (void)sa; (void)sf; (void)sh; (void)sd;
      for (int r = 0; r < 216; ++r) { lv_theme_ink(0, 24 + r, 240, 1, &wb[r * 320 + 40]); lv_theme_ink(0, 24 + r, 40, 1, &wb[r * 320]); lv_theme_ink(200, 24 + r, 40, 1, &wb[r * 320 + 280]); } }
    long wf = 0; for (int y = 24; y < 240; ++y) for (int x = 0; x < 240; ++x) wf += wb[(y - 24) * 320 + 40 + x] != fb[y][x];
    printf("RADMOCK full fidelity: 320-wide Dojo band, centre 240 cols rows 24-239 vs glass diff=%ld\n", wf);
    if (getenv("RM_FIDMAP")) { int shown = 0; for (int y = 24; y < 240 && shown < 12; ++y) for (int x = 0; x < 240; ++x) if (wb[(y - 24) * 320 + 40 + x] != fb[y][x]) { printf("RADMOCK fid diff first at (%d,%d) band=%04x glass=%04x\n", x, y, wb[(y - 24) * 320 + 40 + x], fb[y][x]); ++shown; break; } }
    for (int y = 24; y < 240; ++y) memcpy(&ext2[y * 320], &wb[(y - 24) * 320], 640);
    /* INT: no Dojo INT content in v1.2.37 (portrait CYD) -> the LOGbot rev7.0h terminal readout, as on the scan tower pre-lock */
    for (int i = 0; i < 135 * 240; ++i) in2[i] = 0;
    { LsW w{0, 0, 240, 135}; LsLay Ly; ls_layout(w, Ly); for (int y = 0; y < 135; ++y) ls_win_row(&in2[y * 240], y, w, Ly); printf("RADMOCK int terminal cols=%d lines=%d entries=%d\n", w.cols(), w.nl(), Ly.n); }
    snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[2], argv[3]); wr565(p, ext2, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[2], argv[3]); wr565(p, in2, 135 * 240);
    return 0;
}
