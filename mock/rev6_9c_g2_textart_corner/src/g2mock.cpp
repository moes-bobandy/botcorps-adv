/* MOCK (rev6.9 TERMINALbot G2 subscreen, landscape Adv). NOT firmware. Built on the rev6.8 tree (= mock ca0fee9 + themed chrome).
 * The REAL sim_live (v1.2.37 lv_core.h / lv_term_ps.h) runs the tour into the G2 typist (LV_SC_TPSG2).
 *   g2mock int <tour> <outdir> <tag>              : mock A INT 240x135 = G2 control panel drawn with the REAL CONTROLbot panel
 *                                                    primitives (lv_cb_bar / lv_cb_btn, theme re-ink) -> the REAL l66 INT path
 *                                                    (panel scale + l66_layout_ctl labels 1:1, rev6.8b label rule)
 *   g2mock land <tour> <outdir> <tag> <t,t,...>   : mock B landscape typist: the REAL lv_tps_g2_scene drawn on a 320x240 band
 *                                                    at G2 rel times t (ms); writes <tag>_plain_<t>.rgb and <tag>_art_<t>.rgb
 * Build: g++ -O1 -std=c++17 $(cat mock/tour/sim_flags.txt) -DLV_LAND66=1 -w tools/adv_land66/g2mock.cpp -o g2mock -lz */
#include <stdint.h>
#include <vector>
#include <string>
static void g2_tick(void);
#define SIM_TICK_HOOK g2_tick
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "../../src/live/lv_land66.h"
#include "g2_wide_glyph.h"
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
/* ---- mock B: text-art TERMINALbot, BOTcorps logo glyph style (the G2 LOGO[] figlet strokes _ | drawn by lv_tps2_draw_char) ---- */
/* rev6.9b MOCK B (Mobandy: "Make it more solid with eyes empty and make the squares more symmetrical with the home bots eyes.
 * These are rectangles."): same square outline, same 13 x 10 cells, same cadence; the head body is filled with '#' (the
 * densest glyph of the 5x7 font, 20 of 35 px), and the two eyes are EMPTY pixel squares cut out of that fill. */
static const char *const G2_ART[10] = {
    " ___________ ",
    "|###########|",
    "|###########|",
    "|###########|",
    "|###########|",
    "|###########|",
    "|###########|",
    "|###########|",
    "|###########|",
    "|___________|",
};
/* head = outer ink of the outline: x242-314, y90-162 (73 x 73). Home bots: LV_PG_EYE (pager/lv_pager_fx.h:14) 22x22 eyes in the
 * 110 px art, left/gap/right/top = 22 -> 1/5 of the face; 73/5 = 14.6 -> 15 px eyes. Top margin 15 (= eye). Side margins 14,
 * gap 15: 14+15+15+15+14 = 73, mirror-symmetric about the face centre x278. */
#define G2_EYE 15
static const int G2_EYE_BOX[2][4] = {{256, 105 - 71, 270, 119 - 71}, {286, 105 - 71, 300, 119 - 71}};   /* inclusive x0,y0,x1,y1 */
static void g2_eyes_cut(LvBand &B)   /* only pixels already typed (non-black) are cleared, so nothing shows before its line */
{
    for (int e = 0; e < 2; ++e) for (int y = G2_EYE_BOX[e][1]; y <= G2_EYE_BOX[e][3]; ++y) for (int x = G2_EYE_BOX[e][0]; x <= G2_EYE_BOX[e][2]; ++x)
        if (x >= B.x0 && x < B.x0 + B.w && y >= B.y0 && y < B.y0 + B.h) B.px[(y - B.y0) * B.w + (x - B.x0)] = 0;
}
#define G2_ART_COL 39   /* terminal grid column: x = LV_TPS2_X + 39 * 6 = 240 (1 empty column after the 38-col readout) */
#define G2_DY (-71)      /* rev6.9c: moved up into the top-right corner; topmost art px (cursor) y84 -> y13 = 2 px below the tab row (y4-10) */
#define G2_ART_ROW 10   /* terminal grid row:    y = 4 + 10 * 8 = 84 (art rows 10..19, centred in the 30-row 240 px glass) */
static int g2_readout_end(void)   /* the readout's own schedule (lv_tps_g2_scene, C22 var 6), replayed: ms when its last line is typed */
{
    LvTps2Model m; lv_c22_script_build(m);
    int t_cur = 180;
    for (int r = 0; r < m.n; ++r) {
        const char *s = m.line[r]; const int L = (int)strlen(s); const int k = m.kind[r];
        const bool grp_end = (r + 1 < m.n && m.grp[r + 1] != m.grp[r]);
        const int ms_per = (k == 8 || k == 11) ? 6 : (k == 5) ? 10 : (k == 2) ? 12 : 14;
        const int pause_after = (k == 11) ? 80 : (k == 5 && grp_end) ? 120 : (k == 8) ? 40 : grp_end ? 70 : 32;
        int acc = 0; for (int c = 0; c < L && c < LV_TPS2_COLS; ++c) acc += ms_per + ((r * 7 + c * 11) % 3) * (ms_per / 3);
        t_cur += acc + pause_after;
    }
    return t_cur;
}
static int g2_art_t0 = 0;
static bool g2_art_draw(LvBand &B, int rel)   /* same cadence law as a kind-5 (logo) line of the readout; returns typing_active */
{
    LvTps2Pal P; lv_tps2_init_pal(P);
    int t_cur = g2_art_t0; bool typing = false; int cur_x = -1, cur_y = 0;
    for (int r = 0; r < 10; ++r) {
        const char *s = G2_ART[r]; const int L = (int)strlen(s); const int k = 5, ms_per = 10;
        const int pause_after = (r == 9) ? 120 : 32;
        if (rel < t_cur) break;
        const int line_dt = rel - t_cur; int shown = 0, acc = 0;
        for (int c = 0; c < L; ++c) { const int step = ms_per + ((r * 7 + c * 11) % 3) * (ms_per / 3); if (line_dt >= acc) shown = c + 1; acc += step; }
        if (line_dt < acc) typing = true;
        const int y = 4 + (G2_ART_ROW + r) * 8 + G2_DY;
        for (int c = 0; c < shown; ++c) {
            const int x = LV_TPS2_X + (G2_ART_COL + c) * 6; const bool fresh = (c == shown - 1) && (line_dt < acc);
            if (s[c] == ' ') continue;
            g2w_draw_char(B, P, x, y, s[c], fresh ? LV_TPS2_R_LEAD : LV_TPS2_R_HOT, fresh ? LV_TPS2_R_MID : LV_TPS2_R_NONE, LV_TPS2_R_NONE, false);
        }
        (void)k;
        if (line_dt < acc) { cur_x = LV_TPS2_X + (G2_ART_COL + shown) * 6; cur_y = y; }
        t_cur += acc + pause_after;
        if (rel < t_cur) break;
    }
    if (typing && cur_x >= 0 && cur_x + 6 <= 320) {   /* the readout's block cursor, same size / theme ink, rides the art while it types */
        if (!P.multi) b_fill(B, cur_x, cur_y, 6, 8, P.pal[LV_TPS2_R_CUR]);
        else for (int py = cur_y; py < cur_y + 8; ++py) for (int px = cur_x; px < cur_x + 6; ++px) b_pix(B, px, py, lv_tps2_shade_at(P, LV_TPS2_R_CUR, px, py));
    }
    g2_eyes_cut(B);
    return typing;
}
static std::vector<int> g2_times; static size_t g2_ti = 0; static const char *g2_out = nullptr, *g2_tag = nullptr; static bool g2_land = false;
static void g2_tick(void)
{
    if (!g2_land || lv_scr != LV_SC_TPSG2 || g2_ti >= g2_times.size()) return;
    const int rel = (int)(lv_now - lv_tps_t0);
    if (rel < g2_times[g2_ti]) return;
    static uint16_t buf[240 * 320]; LvBand B{buf, 0, 0, 320, 240}; char p[512];
    g2_art_t0 = g2_readout_end();   /* every frame: the art starts when the readout (as built now) has finished typing */
    { static uint16_t cyd[240 * 320]; LvBand C{cyd, 0, 0, 240, 320}; lv_tps_g2_scene(C, nullptr);   /* the CYD original, same instant */
      snprintf(p, sizeof p, "%s/%s_cyd_%d.rgb", g2_out, g2_tag, g2_times[g2_ti]); wr565(p, cyd, 240 * 320); }
    lv_tps_g2_scene(B, nullptr);
    snprintf(p, sizeof p, "%s/%s_plain_%d.rgb", g2_out, g2_tag, g2_times[g2_ti]); wr565(p, buf, 320 * 240);
    const bool ty = g2_art_draw(B, rel);
    snprintf(p, sizeof p, "%s/%s_art_%d.rgb", g2_out, g2_tag, g2_times[g2_ti]); wr565(p, buf, 320 * 240);
    printf("G2LAND t=%d rel=%d art_t0=%d typing_art=%d\n", g2_times[g2_ti], rel, g2_art_t0, (int)ty);
    ++g2_ti;
}
/* ---- mock A: G2 control panel on the CONTROLbot panel grid (same cells / fonts / colours / re-ink) ---- */
static void g2_panel_draw(int slot, int nw, int nb, int nde)
{
    lv_cb_g_t = LV_CB_REINK_T[slot]; lv_cb_n7 = 0; char b1[8], b2[8], b3[8];
    auto lit = [](int n) { return n < 1 ? 1 : n > 8 ? 8 : n; };
    lv_cb_fill(LV_CB_PX0, LV_CB_PY0, LV_CB_PW, LV_CB_PH, CB_PLATE); lv_cb_frame(LV_CB_PX0, LV_CB_PY0, LV_CB_PW, LV_CB_PH, CB_KEY);
    snprintf(b1, sizeof b1, "%d", nw); snprintf(b2, sizeof b2, "%d", nb); snprintf(b3, sizeof b3, "%d", nde);
    lv_cb_bar(46, 221, "WIFI", b1, lit(nw), false);
    lv_cb_bar(46, 244, "BLE", b2, lit(nb), false);
    lv_cb_bar(46, 267, "DEAUTH", b3, lit(nde), false);
    lv_cb_btn(116, 221, "VIEW", "DEVS", true);
    lv_cb_btn(157, 221, "SCAN", "AUTO", true);
    lv_cb_btn(116, 256, "EXIT", "BACK", true, 80);
}
int main(int argc, char **argv)
{
    if (argc < 5) { fprintf(stderr, "usage\n"); return 2; }
    const char *mode = argv[1]; g2_out = argv[3]; g2_tag = argv[4];
    if (!l66_init(malloc)) return 4;
    g2_land = !strcmp(mode, "land");
    if (g2_land) { std::string s = argv[5]; size_t a = 0; while (a < s.size()) { size_t b = s.find(',', a); if (b == std::string::npos) b = s.size(); g2_times.push_back(atoi(s.substr(a, b - a).c_str())); a = b + 1; } }
    char *sa[3] = {argv[0], argv[2], argv[3]};
    const int rc = sim_main(3, sa);
    static LkIo s_gio{infl, ibuf}; lv_cb_io = &s_gio;
    setvbuf(stdout, nullptr, _IONBF, 0);
    printf("G2MOCK rc=%d scr=%d theme=%d slot=%d now=%u\n", rc, (int)lv_scr, (int)lv_theme, lv_cb_slot(), (unsigned)lv_now);
    if (g2_land) { printf("G2LAND frames=%zu of %zu\n", g2_ti, g2_times.size()); return g2_ti == g2_times.size() ? 0 : 5; }
    if (lv_scr != LV_SC_TPSG2) { fprintf(stderr, "not on G2\n"); return 6; }
    LvTps2Model m; lv_c22_script_build(m);
    int nw = -1, nb = -1, nde = -1;
    for (int r = 0; r < m.n; ++r) if (sscanf(m.line[r], "  wifi %d ble %d deauth %d", &nw, &nb, &nde) == 3) break;
    printf("G2 scan row wifi=%d ble=%d deauth=%d\n", nw, nb, nde);
    if (nw < 0) return 7;
    lv_cb_pan = (uint16_t *)malloc(LV_CB_PW * LV_CB_PH * 2); const int slot = lv_cb_slot();
    l66_ntxt = 0; lv_text_rec = l66_rec; lv_notext = 1; g2_panel_draw(slot, nw, nb, nde); memcpy(l66_pannt, lv_cb_pan, L66_PW * L66_PH * 2);
    lv_notext = 0; lv_text_rec = nullptr; g2_panel_draw(slot, nw, nb, nde); memcpy(l66_pan, lv_cb_pan, L66_PW * L66_PH * 2);
    l66_nilab = 0; l66_layout_ctl();
    /* l66_layout_ctl treats any BAR1 value as the CONTRST badge (CONTROLbot always boxes it); G2's WIFI value has no box, so it
     * takes the same label->value placement as the BLE bar (BAR2) instead. Mock-local; lv_land66.h is unchanged. */
    {
        auto find = [](int sx, int sy) { for (int k = 0; k < l66_nilab; ++k) if (l66_ilab[k].sy == sy && (sx < 0 ? l66_ilab[k].sx > 4 : l66_ilab[k].sx == sx)) return k; return -1; };
        const int wl = find(4, 4), wv = find(-1, 4), bl = find(4, 27), bv = find(-1, 27);
        printf("G2MOCK fix wl=%d wv=%d bl=%d bv=%d\n", wl, wv, bl, bv);
        if (wl >= 0 && wv >= 0 && bl >= 0 && bv >= 0) l66_ilab[wv].dy = l66_ilab[wl].dy + (l66_ilab[bv].dy - l66_ilab[bl].dy);
    }
    static uint16_t in[135 * 240]; char p[512];
    for (int y = 0; y < 135; ++y) l66_int_row(y, &in[y * 240]);
    snprintf(p, sizeof p, "%s/%s_int.rgb", argv[3], argv[4]); wr565(p, in, 135 * 240);
    snprintf(p, sizeof p, "%s/%s_pan.rgb", argv[3], argv[4]); wr565(p, l66_pan, 71 * 152);
    printf("G2MOCK ilab=%d cbtxt=%d\n", l66_nilab, l66_ntxt);
    return 0;
}
