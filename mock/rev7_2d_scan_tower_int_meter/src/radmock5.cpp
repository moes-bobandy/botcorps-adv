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
    if (lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_GIBSON && !lv_pg_anim && !lv_pg_dragging) { memcpy(s_home, fb, sizeof s_home); s_have_home = true; }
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

struct Txt { int x, y, kind; char s[40]; };
static Txt txts[16]; static int ntx = 0;
static void rec(int x, int y, const char *s, int kind)
{
    for (int i = 0; i < ntx; ++i) if (txts[i].x == x && txts[i].y == y && !strcmp(txts[i].s, s)) return;
    if (ntx < 16 && y >= PAD_Y0) { txts[ntx] = {x, y, kind, {0}}; strncpy(txts[ntx].s, s, 39); ++ntx; }
}
static int src_x(int xi) { return PAD_X0 + (xi * DW) / 240; }     /* nearest map INT col -> deck col (portrait x) */
static int src_y(int yi) { return PAD_Y0 + (yi * DH) / 135; }
static void dspan(int a, int b, int *d0, int *d1, bool isx)         /* INT cells covering portrait [a,b] */
{
    *d0 = -1; *d1 = -1; const int n = isx ? 240 : 135;
    for (int i = 0; i < n; ++i) { const int s = isx ? src_x(i) : src_y(i); if (s >= a && s <= b) { if (*d0 < 0) *d0 = i; *d1 = i; } }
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
    printf("RADMOCK rc=%d scr=%d page=%d have_home=%d sel=%d lock=%d hunting=%d nf=%d off=%d now=%u msg='%s'\n", rc, (int)lv_scr, lv_pg_page, (int)s_have_home, lv_rd_sel, (int)lv_rd_lock, (int)lv_rd_hunting, lv_nf, lv_tk_off, (unsigned)lv_now, lv_tk_msg);
    if (lv_scr != LV_SC_RADAR || !s_have_home) { fprintf(stderr, "not on the radar / no home frame\n"); return 3; }
    if (lv_rd_sel >= 0 && lv_rd_sel < lv_nf) printf("RADMOCK tower '%s' rssi %d\n", lv_f[lv_rd_sel].name, (int)lv_f[lv_rd_sel].rssi);
    /* 1. chrome from the GIBSONbot HOME frame of this theme */
    l66_port_blit(0, 0, 240, 320, &s_home[0][0]); l66_leads_update();
    /* 2. art window = the radar frame, same 110 x 110 window as the pager pages */
    const int WX = getenv("RM_WX") ? atoi(getenv("RM_WX")) : L66_AX, WY = getenv("RM_WY") ? atoi(getenv("RM_WY")) : L66_AY;   /* source window; default = the pager pages' window (65,88) */
    printf("RADMOCK art window src (%d,%d) %dx%d\n", WX, WY, L66_AS, L66_AS);
    for (int y = 0; y < L66_AS; ++y) memcpy(&l66_face[(L66_AY + y - L66_FY) * L66_FS + (L66_AX - L66_FX)], &fb[WY + y][WX], L66_AS * 2);
    /* 3. banner. fidelity: the firmware's own portrait ticker re-rendered at the sim's own lv_tk_off must equal the glass rows 1-23 (proves lv_scene_ticker is called as the firmware calls it on this screen) */
    { const LvRect rt = LV_R_TICK; LvTickCtx c0{rt.x0, rt.x1}; lv_render(bq_blit, rt, lv_scene_ticker, &c0); long bd = 0; for (int y = 1; y <= 23; ++y) for (int x = 1; x <= 238; ++x) bd += bq[y][x] != fb[y][x]; printf("RADMOCK banner fidelity portrait ticker re-render vs glass diff=%ld off=%d msg='%s'\n", bd, lv_tk_off, lv_tk_msg); }
    lv_tk_off = 314;   /* text start at x ~ 4 (the line's beginning is in view); the firmware scrolls it, this freezes one frame */
     { LvTickCtx c{1, 318}; LvBand B{l66_ban, 1, 1, 318, 23}; if (getenv("RM_HUNTBAR")) lv_hunt_bar(B); else lv_scene_ticker(B, &c); }
    /* 4. deck: with text, without text, text records */
    const LvRect DR{0, PAD_Y0, 239, PAD_Y1};
    dk_tgt = 1; lv_render(dk_blit, DR, lv_scene_radar, 0);
    lv_rt_rec = rec; lv_rt_off = 1; dk_tgt = 2; lv_render(dk_blit, DR, lv_scene_radar, 0); lv_rt_off = 0; lv_rt_rec = nullptr;
    if (getenv("RM_PROBE2")) for (int th = 0; th < LV_NTHEME_ALL; ++th) { const int sv = lv_theme; lv_theme = th; dk_tgt = 1; lv_render(dk_blit, DR, lv_scene_radar, 0); lv_theme = sv; long d2 = 0; for (int y = 0; y < DH; ++y) for (int x = 0; x < DW; ++x) d2 += dk_on[y][x] != fb[PAD_Y0 + y][PAD_X0 + x]; if (d2 < 1700) printf("RADMOCK theme probe th=%d diff=%ld\n", th, d2); }
    if (getenv("RM_PROBE")) for (int back = 0; back <= 3000; back += 30) { const uint32_t sv = lv_now; lv_now = sv - back; dk_tgt = 1; lv_render(dk_blit, DR, lv_scene_radar, 0); lv_now = sv; long d2 = 0; for (int y = 0; y < DH; ++y) for (int x = 0; x < DW; ++x) d2 += dk_on[y][x] != fb[PAD_Y0 + y][PAD_X0 + x]; printf("RADMOCK probe back=%d diff=%ld\n", back, d2); }
    dk_tgt = 1; lv_render(dk_blit, DR, lv_scene_radar, 0);
    long dd = 0; for (int y = 0; y < DH; ++y) for (int x = 0; x < DW; ++x) dd += dk_on[y][x] != fb[PAD_Y0 + y][PAD_X0 + x];
    printf("RADMOCK deck re-render vs glass diff=%ld texts=%d\n", dd, ntx);
    if (getenv("RM_DBG")) { FILE *f = fopen("/tmp/r67/gb72/r/dk_on.bin","wb"); fwrite(dk_on,2,DH*DW,f); fclose(f); f = fopen("/tmp/r67/gb72/r/dk_glass.bin","wb"); for (int y=0;y<DH;++y) fwrite(&fb[PAD_Y0+y][PAD_X0],2,DW,f); fclose(f); }
    if (dd) { int mnx=999,mny=999,mxx=-1,mxy=-1; for (int y = 0; y < DH; ++y) for (int x = 0; x < DW; ++x) if (dk_on[y][x] != fb[PAD_Y0 + y][PAD_X0 + x]) { if(x<mnx)mnx=x; if(x>mxx)mxx=x; if(y<mny)mny=y; if(y>mxy)mxy=y; } printf("RADMOCK deck diff bbox (%d,%d)-(%d,%d)\n", mnx+PAD_X0, mny+PAD_Y0, mxx+PAD_X0, mxy+PAD_Y0); }
    for (int i = 0; i < ntx; ++i) printf("RADMOCK text kind=%d (%d,%d) '%s'\n", txts[i].kind, txts[i].x, txts[i].y, txts[i].s);
    /* INT base: text-free deck stretched */
    static uint16_t in[135 * 240];
    for (int yi = 0; yi < 135; ++yi) for (int xi = 0; xi < 240; ++xi) in[yi * 240 + xi] = dk_nt[src_y(yi) - PAD_Y0][src_x(xi) - PAD_X0];
    /* cells (portrait rects) = the drawn / hit control buttons; strip = the status line box */
    struct Cell { const char *name; int x0, y0, x1, y1; bool centre; };
    static const Cell cells[] = {
        {"BACK",   PAD_HIT_B.x0, PAD_HIT_B.y0, PAD_HIT_B.x1, PAD_HIT_B.y1, true},
        {"LOCK",   PAD_HIT_A.x0, PAD_HIT_A.y0, PAD_HIT_A.x1, PAD_HIT_A.y1, true},
        {"SPEED",  PAD_HIT_HNT.x0, PAD_HIT_HNT.y0, PAD_HIT_HNT.x1, PAD_HIT_WAT.y1, true},
        {"ROCKER", PAD_HIT_L.x0, PAD_HIT_L.y0, PAD_HIT_R.x1, PAD_HIT_R.y1, true},
        {"STRIP",  PAD_X0, PAD_Y0, PAD_X1, 267, false},
    };
    /* label pixels = on != nt. One record -> its pixel bbox -> its cell. Labels of one cell keep their relative position and the group is centred in the stretched cell. */
    struct Lab { int bx0, by0, bx1, by1, cell; char s[40]; };
    Lab labs[16]; int nl = 0;
    for (int i = 0; i < ntx; ++i) {
        const int w = (txts[i].kind == 35 ? 4 : 6 * (txts[i].kind - 100)) * (int)strlen(txts[i].s), h = txts[i].kind == 35 ? 5 : 8 * (txts[i].kind - 100);
        int bx0 = 999, by0 = 999, bx1 = -1, by1 = -1;
        for (int y = txts[i].y; y < txts[i].y + h; ++y) for (int x = txts[i].x; x < txts[i].x + w; ++x) {
            if (x < PAD_X0 || x > PAD_X1 || y < PAD_Y0 || y > PAD_Y1) continue;
            if (dk_on[y - PAD_Y0][x - PAD_X0] != dk_nt[y - PAD_Y0][x - PAD_X0]) { if (x < bx0) bx0 = x; if (x > bx1) bx1 = x; if (y < by0) by0 = y; if (y > by1) by1 = y; }
        }
        if (bx1 < 0) continue;
        int ci = -1;
        for (int k = 0; k < (int)(sizeof cells / sizeof cells[0]); ++k) { const Cell &c = cells[k]; if (bx0 >= c.x0 && bx1 <= c.x1 && by0 >= c.y0 && by1 <= c.y1) { ci = k; break; } }
        if (ci < 0) { printf("RADMOCK label '%s' bbox (%d,%d)-(%d,%d) in no cell\n", txts[i].s, bx0, by0, bx1, by1); continue; }
        labs[nl] = {bx0, by0, bx1, by1, ci, {0}}; strncpy(labs[nl].s, txts[i].s, 39); ++nl;
    }
    for (int k = 0; k < (int)(sizeof cells / sizeof cells[0]); ++k) {
        const Cell &C = cells[k];
        int DX0, DX1, DY0, DY1; dspan(C.x0, C.x1, &DX0, &DX1, true); dspan(C.y0, C.y1, &DY0, &DY1, false);
        if (C.centre) {
            int ux0 = 999, uy0 = 999, ux1 = -1, uy1 = -1;
            for (int i = 0; i < nl; ++i) if (labs[i].cell == k) { ux0 = labs[i].bx0 < ux0 ? labs[i].bx0 : ux0; uy0 = labs[i].by0 < uy0 ? labs[i].by0 : uy0; ux1 = labs[i].bx1 > ux1 ? labs[i].bx1 : ux1; uy1 = labs[i].by1 > uy1 ? labs[i].by1 : uy1; }
            if (ux1 < 0) continue;
            const int gx = (DX0 + DX1 + 1 - (ux1 - ux0 + 1)) / 2, gy = (DY0 + DY1 + 1 - (uy1 - uy0 + 1)) / 2;   /* group origin in INT */
            printf("RADMOCK centre cell %s group %dx%d in cell %dx%d off(2x)=(%d,%d)\n", C.name, ux1 - ux0 + 1, uy1 - uy0 + 1, DX1 - DX0 + 1, DY1 - DY0 + 1, 2 * gx + (ux1 - ux0 + 1) - (DX0 + DX1 + 1), 2 * gy + (uy1 - uy0 + 1) - (DY0 + DY1 + 1));
            for (int i = 0; i < nl; ++i) if (labs[i].cell == k) {
                const Lab &L = labs[i]; const int dx = gx + (L.bx0 - ux0), dy = gy + (L.by0 - uy0);
                for (int y = L.by0; y <= L.by1; ++y) for (int x = L.bx0; x <= L.bx1; ++x) { const int sy = y - PAD_Y0, sx = x - PAD_X0;
                    if (dk_on[sy][sx] != dk_nt[sy][sx]) { const int ox = dx + (x - L.bx0), oy = dy + (y - L.by0); if (ox >= 0 && ox < 240 && oy >= 0 && oy < 135) in[oy * 240 + ox] = dk_on[sy][sx]; } }
                printf("RADMOCK label '%s' cell %s src (%d,%d) %dx%d -> INT (%d,%d)\n", L.s, C.name, L.bx0, L.by0, L.bx1 - L.bx0 + 1, L.by1 - L.by0 + 1, dx, dy);
            }
        } else {   /* strip: each label stays at its own x (x scale 240/238), centred vertically in the stretched strip */
            for (int i = 0; i < nl; ++i) if (labs[i].cell == k) {
                const Lab &L = labs[i]; const int lh = L.by1 - L.by0 + 1, dx = L.bx0 - PAD_X0, dy = (DY0 + DY1 + 1 - lh) / 2;
                for (int y = L.by0; y <= L.by1; ++y) for (int x = L.bx0; x <= L.bx1; ++x) { const int sy = y - PAD_Y0, sx = x - PAD_X0;
                    if (dk_on[sy][sx] != dk_nt[sy][sx]) { const int ox = dx + (x - L.bx0), oy = dy + (y - L.by0); if (ox >= 0 && ox < 240 && oy >= 0 && oy < 135) in[oy * 240 + ox] = dk_on[sy][sx]; } }
                printf("RADMOCK label '%s' cell %s src (%d,%d) %dx%d -> INT (%d,%d)\n", L.s, C.name, L.bx0, L.by0, L.bx1 - L.bx0 + 1, lh, dx, dy);
            }
        }
    }
    static uint16_t ext[240 * 320];
    for (int y = 0; y < 240; ++y) l66_ext_row(y, &ext[y * 320], LV_PG_GIBSON);
    {   /* chrome gate: EXT outside the art box and the banner == the same compositor fed the GIBSONbot home frame's own window and banner */
        static uint16_t exth[240 * 320]; static uint16_t sv[L66_FS * L66_FS];
        memcpy(sv, l66_face, sizeof sv); l66_port_blit(0, 0, 240, 320, &s_home[0][0]);
        for (int y = 0; y < 240; ++y) l66_ext_row(y, &exth[y * 320], LV_PG_GIBSON);
        long o = 0, ib = 0; for (int y = 0; y < 240; ++y) for (int x = 0; x < 320; ++x) { const bool box = x >= L66_NX && x < L66_NX + L66_NS && y >= L66_NY && y < L66_NY + L66_NS, ban = y >= 1 && y <= 23 && x >= 1 && x <= 318; if (ext[y * 320 + x] != exth[y * 320 + x]) { if (!box && !ban) ++o; else ++ib; } }
        printf("RADMOCK chrome gate: EXT outside art box + banner differs from home p2 in %ld px (inside box/banner: %ld)\n", o, ib); memcpy(l66_face, sv, sizeof sv);
    }

    if (getenv("RM_TOWERS")) { for (int n = 0; n < lv_rd_n; ++n) { const LvTower &T = lv_rd_tw[n]; printf("RMTOWER i=%d Z=%.4f x0=%d x1=%d bx0=%d bx1=%d yt=%d yb=%d byt=%d byb=%d\n", T.i, T.Z, T.x0, T.x1, T.bx0, T.bx1, T.yt, T.yb, T.byt, T.byb); } }
    if (getenv("RM_FULL")) {   /* ==== rev7.2b: full-screen EXT + new INT ==== */
        static uint16_t ext2[240 * 320], in2[135 * 240];
        /* EXT rows 0-23 = the rev7.2 banner rows (rim + firmware ticker), unchanged */
        memcpy(ext2, ext, 24 * 320 * 2);
        /* the firmware radar scene drawn natively into one 320-wide band: portrait x -40..279 (the firmware draws its 240 columns at EXT x 40..279; the 40 px wings are the same drawer's own pixels past the CYD edge) */
        static uint16_t wb[296 * 320]; LvBand WB{wb, -40, 24, 320, 296};
        lv_scene_radar(WB, 0);
        long wsent = 0;
        { const int t = lv_theme; const uint16_t sa = lv_hex(LV_ACC[t]), sf = lv_hex(LV_FRAME[t]), sh = lv_hex(LV_HDR[t]), sd = lv_hex(LV_ACCD[t]);
          for (int r = 0; r < 296; ++r) { for (int c = 0; c < 40; ++c) { uint16_t v = wb[r * 320 + c]; if (lv_multi_theme(t) && (v == sa || v == sf || v == sh || v == sd)) ++wsent; v = wb[r * 320 + 280 + c]; if (lv_multi_theme(t) && (v == sa || v == sf || v == sh || v == sd)) ++wsent; }
            lv_theme_ink(0, 24 + r, 240, 1, &wb[r * 320 + 40]);   /* the glass re-ink at the portrait position */
            lv_theme_ink(0, 24 + r, 40, 1, &wb[r * 320]); lv_theme_ink(200, 24 + r, 40, 1, &wb[r * 320 + 280]); } }   /* wings: re-ink at the nearest portrait columns */
        long wf = 0; for (int y = 24; y < 320; ++y) for (int x = 0; x < 240; ++x) wf += wb[(y - 24) * 320 + 40 + x] != fb[y][x];
        printf("RADMOCK full fidelity: 320-wide scene band, centre 240 cols vs glass rows 24-319 diff=%ld wing_sentinel_px=%ld\n", wf, wsent);
        for (int y = 24; y <= 166; ++y) memcpy(&ext2[y * 320], &wb[(y - 24) * 320], 640);            /* header + city: portrait rows 24-166 at 1:1, same y */
        for (int y = 167; y < 240; ++y) memcpy(&ext2[y * 320], &wb[(y - 24) * 320], 640);            /* rev7.2c: no deck; portrait rows 167-239 (near floor) continue at 1:1. Portrait rows 240-246 (7 rows) do not fit below the banner */
        /* INT */
        const bool locked = lv_rd_lock;
        if (!locked) {
            for (int i = 0; i < 135 * 240; ++i) in2[i] = 0;
            LsW w{0, 0, 240, 135}; LsLay Ly; ls_layout(w, Ly);
            for (int y = 0; y < 135; ++y) ls_win_row(&in2[y * 240], y, w, Ly);
            printf("RADMOCK int terminal cols=%d lines=%d entries=%d\n", w.cols(), w.nl(), Ly.n);
        } else if (getenv("RM_INT")) {
#include "int_meter72d.inc"
        } else {
            for (int i = 0; i < 135 * 240; ++i) in2[i] = 0;
            static uint16_t fbuf[215 * 152]; for (int i = 0; i < 215 * 152; ++i) fbuf[i] = 0;
            LvBand FB{fbuf, 88, 30, 152, 215}; lv_rd_fold_draw(FB); lv_theme_ink(88, 30, 152, 215, fbuf);
            long ff = 0, fn = 0; for (int y = 30; y < 245; ++y) for (int x = 88; x < 240; ++x) { const uint16_t v = fbuf[(y - 30) * 152 + x - 88]; if (v) { ++fn; ff += v != fb[y][x]; } }
            printf("RADMOCK int folders: drawn px=%ld, differing from glass=%ld\n", fn, ff);
            struct Sl { int y0, y1, dy; } SL[3] = {{42, 97, 14}, {108, 163, 70}, {174, 182, 126}};   /* HUNT card, IGNORE card, WATCH tab only */
            for (auto &q : SL) for (int y = q.y0; y <= q.y1; ++y) for (int x = 92; x <= 239; ++x) in2[(q.dy + y - q.y0) * 240 + x - 46] = fbuf[(y - 30) * 152 + x - 88];
            /* header rows 0-13 */
            const LvFind &f = lv_f[lv_rd_sel >= 0 ? lv_rd_sel : 0];
            LvBand HB{in2, 0, 0, 240, 14};
            if (getenv("RM_ALERT")) {   /* MOCKED string (not in v1.2.37): firmware alert-banner colours (lv_core.h:829-845) laid into 14 rows */
                const bool flash = (lv_now / 350) & 1;
                b_fill(HB, 0, 0, 240, 14, flash ? lv_hex(0x6a0000) : lv_hex(0x3a0000));
                const int ph = (int)(lv_now / 40);
                for (int y = 0; y < 14; ++y) { if (!(y <= 1 || y >= 12)) continue; for (int x = 0; x < 240; ++x) b_pix(HB, x, y, (((x + (y <= 1 ? y : -y) + ph) / 5) & 1) ? lv_hex(flash ? 0xff2020 : 0xe00000) : lv_hex(0xffb000)); }
                char m[48]; snprintf(m, sizeof m, "TRACK ALERT: %.13s WARMER +6DB", f.name);
                const int tw = (int)strlen(m) * 6 - 1, tx = (240 - tw) / 2;
                b_text(HB, tx + 1, 4, m, lv_hex(0x200000)); b_text(HB, tx, 3, m, lv_hex(0xffffff));
                printf("RADMOCK int header ALERT (mocked) '%s'\n", m);
            } else {   /* tower name (lv_label, lv_rd_col) + pad_status's LOCK k/n */
                char lab[24]; lv_label(f, lab, 20); const uint16_t dc = lv_rd_col(f, 8, 8);
                int n = 0, k = 0; for (int i = 0; i < lv_nf; ++i) if (!lv_rd_ignored(lv_f[i].mac)) { ++n; if (i <= lv_rd_sel) ++k; }
                char st[24]; snprintf(st, sizeof st, "LOCK %d/%d", k, n);
                b_text(HB, 4, 3, lab, dc); b_text35(HB, 236 - lv_w35(st), 5, st, lv_hex(0xff2ad4));
                b_fill(HB, 0, 13, 240, 1, lv_ink(LV_ACCD)); lv_theme_ink(0, 13, 240, 1, &in2[13 * 240]);
                printf("RADMOCK int header name '%s' '%s'\n", lab, st);
            }
        }
        snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[2], argv[3]); wr565(p, ext2, 240 * 320);
        snprintf(p, sizeof p, "%s/%s_int.rgb", argv[2], argv[3]); wr565(p, in2, 135 * 240);
        return 0;
    }
    snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[2], argv[3]); wr565(p, ext, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[2], argv[3]); wr565(p, in, 135 * 240);
    snprintf(p, sizeof p, "%s/%s_ban.rgb", argv[2], argv[3]); wr565(p, l66_ban, 23 * 318);
    return 0;
}
