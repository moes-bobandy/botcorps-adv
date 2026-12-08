#define main sim_main_unused
#include "/tmp/bca/r5/tree/tools/livescan/sim_live.cpp"
#undef main
#include <cstdio>
int main(int argc, char **argv)
{
    lv_theme = argc > 1 ? atoi(argv[1]) : LV_THEME_DEFAULT;
    const int slot = lv_cb_slot();
    lv_cb_g_t = LV_CB_REINK_T[slot];
    printf("lv_theme=%d slot=%d lv_cb_g_t=%d name=%s SEC_NTHEME=%d ext_idx=%d multi=%d\n", lv_theme, slot, lv_cb_g_t, LV_CB_NAME[slot], SEC_NTHEME, lv_cb_g_t - SEC_NTHEME, (int)(lv_cb_g_t >= SEC_NTHEME && ext_multi(lv_cb_g_t - SEC_NTHEME)));
    const int gys[5] = {27, 50, 73, 96, 119}, gxs[5] = {42, 65, 88, 111, 134};
    auto pr = [&](const char *side, int i, int px, int py) { const uint16_t v = lv_cb_reink(4, 0, 120, py, 120, py); printf("PIN %s %d srcpix(%d,%d) sample(120,%d) r4=%04x rgb=%d,%d,%d\n", side, i, px, py, py, v, ((v>>11)&31)<<3|((v>>11)&31)>>2, ((v>>5)&63)<<2|((v>>5)&63)>>4, (v&31)<<3|(v&31)>>2); };
    for (int i = 0; i < 5; ++i) { pr("L", i, 31 + 18, 70 + gys[i]); pr("R", i, 31 + 160, 70 + gys[i]); pr("T", i, 31 + gxs[i], 70 + 4); pr("B", i, 31 + gxs[i], 70 + 145); }
    printf("x-dependence: y=100 x=40:%04x x=120:%04x x=200:%04x\n", lv_cb_reink(4,0,40,100,40,100), lv_cb_reink(4,0,120,100,120,100), lv_cb_reink(4,0,200,100,200,100));
    return 0;
}
