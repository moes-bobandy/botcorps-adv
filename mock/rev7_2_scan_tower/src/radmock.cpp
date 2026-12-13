/* rev7.2 MOCK (Adv landscape): the GIBSON scan tower (LV_SC_RADAR) + its control deck on the locked rev6.6 chrome. MOCK ONLY.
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
    snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[2], argv[3]); wr565(p, ext, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[2], argv[3]); wr565(p, in, 135 * 240);
    snprintf(p, sizeof p, "%s/%s_ban.rgb", argv[2], argv[3]); wr565(p, l66_ban, 23 * 318);
    return 0;
}
