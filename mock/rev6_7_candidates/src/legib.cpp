// rev6.7 candidates: text legibility probe over the real ext_theme_at() / sec_legible() path
#define main sim_main_unused
#include SIM_LIVE_CPP
#undef main
#include <cstdio>
int main()
{
    for (int e = 25; e < 40; ++e) {
        int mn = 9999, low = 0, n = 0, mnl = 9999, cols = 0; std::set<uint32_t> cs;
        for (int y = 0; y < 320; ++y) for (int x = 0; x < 240; ++x) {
            const uint32_t T = ext_theme_at(e, x, y); const int l = sec_lum1000(T); mn = l < mn ? l : mn; if (l < 250) ++low; ++n;
            const int l2 = sec_lum1000(sec_legible(sec_mix3(T, 0xffffff, 2, 5))); mnl = l2 < mnl ? l2 : mnl;
            if (x >= 65 && x < 175 && y >= 88 && y < 198) cs.insert(T);
        }
        printf("EXT%d minLum=%d (>=250 needs no lift) below250=%.2f%% minKeyLum=%d faceDistinctInks=%d\n", e, mn, 100.0 * low / n, mnl, (int)cs.size());
    }
}
