/* Host gate for the Adv landscape rev6.6 compositor: the REAL sim_live (src/live/lv_core.h, v1.2.37) runs the tour, then the
 * SAME src/live/lv_land66.h the firmware links composes EXT 320x240 + INT 240x135 from the sim's portrait frame.
 *   gate66 banner <tour> <outdir> <tag>          : run tour, lv_tk_off = 260 (rev6.6 marquee position 2), render the EXT banner
 *   gate66 compose <tour> <outdir> <tag> <banner.bin> : run tour, feed the frame through l66_port_blit, l66_update, dump rows
 * Build: g++ -O1 -std=c++17 $(cat mock/tour/sim_flags.txt) -DLV_LAND66=1 -w tools/adv_land66/gate66.cpp -o gate66 -lz */
#include <stdint.h>
static void g66_blit(int x, int y, int w, int h, const uint16_t *px);
static void g66_tick(void);
#define SIM_BLIT_HOOK g66_blit
#define SIM_TICK_HOOK g66_tick
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "../../src/live/lv_land66.h"
/* live mode = the firmware frame path: every blit reaches l66_port_blit, l66_update runs after every settled HOME tick */
static int g66_live = 0; static long g66_updates = 0, g66_pan_passes = 0;
static void g66_blit(int x, int y, int w, int h, const uint16_t *px) { if (g66_live) l66_port_blit(x, y, w, h, px); }
static void g66_tick(void)
{
    if (!g66_live || lv_scr != LV_SC_HOME || lv_pg_anim || lv_pg_dragging) return;
    const uint8_t d = l66_update(lv_pg_page, true); ++g66_updates; if (d & L66_D_PAN) ++g66_pan_passes;
}
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
static uint16_t s_scene[320][240];
static void cap_blit(int x, int y, int w, int h, const uint16_t *px) { for (int r = 0; r < h; ++r) memcpy(&s_scene[y + r][x], px + r * w, w * 2); }
int main(int argc, char **argv)
{
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    const char *mode = argv[1];
    char *sa[3] = {argv[0], argv[2], argv[3]};
    g66_live = !strcmp(mode, "live");
    if (!l66_init(malloc)) return 4;
    if (const char *tp = getenv("G66_TPL")) { static uint16_t tpl[240 * 320]; FILE *tf = fopen(tp, "rb"); if (!tf || fread(tpl, 2, 240 * 320, tf) != 240 * 320) { fprintf(stderr, "tpl\n"); return 5; } fclose(tf); l66_tpl = tpl; }
    const int rc = sim_main(3, sa);
    static LkIo s_gio{infl, ibuf}; lv_cb_io = &s_gio;   /* sim_main's LkIo lived on its stack; same inflater + buffer */
    setvbuf(stdout, nullptr, _IONBF, 0);
    char p[512];
    printf("GATE66 rc=%d scr=%d page=%d theme=%d tint=%d msg='%s' off=%d now=%u\n", rc, (int)lv_scr, lv_pg_page, (int)lv_theme, (int)lv_cb_tint_active(), lv_tk_msg, lv_tk_off, (unsigned)lv_now);
    if (!strcmp(mode, "banner")) {
        lv_tk_off = 260;
        l66_dirty = L66_D_BAN; l66_update(lv_pg_page, true);
        snprintf(p, sizeof p, "%s/%s_banner.bin", argv[3], argv[4]); FILE *f = fopen(p, "wb"); fwrite(l66_ban, 2, 23 * 318, f); fclose(f);
        return 0;
    }
    const int page = lv_pg_page;
    uint8_t d = 0;
    if (!g66_live) {   /* compose: the whole settled frame reaches the glass once (as on page entry), then one compositor update */
        l66_port_blit(0, 0, 240, 320, &fb[0][0]);
        d = l66_update(page, true);
    } else printf("GATE66 live updates=%ld panel_passes=%ld pending_dirty=%d\n", g66_updates, g66_pan_passes, (int)l66_dirty);
    { FILE *f = fopen(argv[5], "rb"); if (!f || fread(l66_ban, 2, 23 * 318, f) != 23 * 318) { fprintf(stderr, "banner\n"); return 3; } fclose(f); }
    if (getenv("G66_DBG")) { snprintf(p, sizeof p, "%s/%s_pan.rgb", argv[3], argv[4]); wr565(p, l66_pan, 71 * 152); snprintf(p, sizeof p, "%s/%s_pannt.rgb", argv[3], argv[4]); wr565(p, l66_pannt, 71 * 152); }
    static uint16_t ext[240 * 320], in[135 * 240];
    for (int y = 0; y < 240; ++y) l66_ext_row(y, &ext[y * 320], page);
    for (int y = 0; y < 135; ++y) l66_int_row(y, &in[y * 240]);
    snprintf(p, sizeof p, "%s/%s_ext.rgb", argv[3], argv[4]); wr565(p, ext, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[3], argv[4]); wr565(p, in, 135 * 240);
    /* side-effect proof: after the text-free pass, the normal pager scene still renders the frame on the glass */
    LvPgCtx c{page, page, 0};
    lv_render(cap_blit, LvRect{0, 24, 239, 319}, lv_pg_scene, &c);
    long diff = 0; for (int y = 24; y < 320; ++y) for (int x = 0; x < 240; ++x) diff += s_scene[y][x] != fb[y][x];
    printf("GATE66 page=%d dirty=%d ilab=%d flab=%d cbtxt=%d artnt=%d rerender_diff_vs_glass=%ld\n", page, d, l66_nilab, l66_nflab, l66_ntxt, (int)l66_artnt_ok, diff);
    for (int k = 0; k < l66_nilab; ++k) printf("  ilab %d src(%d,%d) %dx%d -> (%d,%d)\n", k, l66_ilab[k].sx, l66_ilab[k].sy, l66_ilab[k].w, l66_ilab[k].h, l66_ilab[k].dx, l66_ilab[k].dy);
    for (int k = 0; k < l66_nflab; ++k) printf("  flab %d src(%d,%d) %dx%d -> ext(%d,%d)\n", k, l66_flab[k].sx, l66_flab[k].sy, l66_flab[k].w, l66_flab[k].h, L66_NX + l66_flab[k].dx, L66_NY + l66_flab[k].dy);
    return 0;
}
