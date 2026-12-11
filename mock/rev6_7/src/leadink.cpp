// rev6.7 MOCK probe: face-lead ink per CONTROLbot slot = the REAL lv_cb_reink(role 4) path (v1.2.37), sampled exactly as rev6.2 did
// (x = 120, y = the source tick centre). Includes the real lv_core.h through sim_live.cpp. usage: leadink <treeroot-with-tools/livescan> [first last]
#define main sim_main_unused
#include SIM_LIVE_CPP
#undef main
#include <cstdio>
#include <array>
int main(int argc, char **argv)
{
    const int k0 = argc > 1 ? atoi(argv[1]) : 0, k1 = argc > 2 ? atoi(argv[2]) : LV_CB_N - 1;
    const int gys[5] = {27, 50, 73, 96, 119};
    for (int k = k0; k <= k1; ++k) {
        lv_theme = lv_theme_live(LV_CB_FW[k]);
        const int slot = lv_cb_slot();
        lv_cb_g_t = LV_CB_REINK_T[slot];
        auto rgb = [&](int py) { const uint16_t v = lv_cb_reink(4, 0, 120, py, 120, py); return std::array<int,3>{{((v>>11)&31)<<3|((v>>11)&31)>>2, ((v>>5)&63)<<2|((v>>5)&63)>>4, (v&31)<<3|(v&31)>>2}}; };
        printf("SLOT %d theme=%d name=%s", k, (int)lv_theme, LV_CB_NAME[slot]);
        auto pr = [&](const char *side, int py) { auto c = rgb(py); printf(" %s%d:%d,%d,%d", side, py, c[0], c[1], c[2]); };
        pr("T", 74); pr("B", 215);
        for (int i = 0; i < 5; ++i) pr("S", 70 + gys[i]);
        printf("\n");
    }
    return 0;
}
