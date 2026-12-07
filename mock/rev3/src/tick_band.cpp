/* Real banner at landscape width: includes the REAL sim_live (lv_core.h, v1.2.37) and renders the REAL lv_scene_ticker_tint
 * (the CONTROLbot/pager banner scene) into a 318x23 band instead of 238x23. Only the band width changes. */
#define main sim_main
#include "/workspace/cyd-v1237-wt/tools/livescan/sim_live.cpp"
#undef main
static void dumpb(const char *path, const uint16_t *px, int w, int h)
{
    FILE *f = fopen(path, "wb"); static uint8_t row[1024 * 3];
    for (int y = 0; y < h; ++y) { for (int x = 0; x < w; ++x) { uint16_t v = px[y * w + x]; int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        row[x * 3] = (r << 3) | (r >> 2); row[x * 3 + 1] = (g << 2) | (g >> 4); row[x * 3 + 2] = (b << 3) | (b >> 2); } fwrite(row, 1, w * 3, f); }
    fclose(f);
}
int main(int argc, char **argv)
{
    int rc = sim_main(argc, argv);   /* runs the tour script: page 3 = CONTROLbot (boot page), same state as native_portrait/05 */
    printf("rc=%d lv_scr=%d theme=%d msg='%s' alert=%d off=%d now=%u\n", rc, (int)lv_scr, (int)lv_theme, lv_tk_msg, (int)lv_tk_alert, lv_tk_off, (unsigned)lv_now);
    static uint16_t buf[23 * 318];
    const int offs[3] = {120, 260, 400};
    for (int k = 0; k < 3; ++k) {
        lv_tk_off = offs[k];
        LvBand B{buf, 1, 1, 318, 23};
        lv_cb_tint_colors(lv_theme);
        lv_scene_ticker_tint(B, 318);   /* LV_R_TICK.x1 equivalent: text enters at the right edge */
        char p[256]; snprintf(p, sizeof p, "%s/banner318_%d.rgb", argc > 2 ? argv[2] : ".", k); dumpb(p, buf, 318, 23);
    }
    return 0;
}
