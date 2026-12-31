/* PLASMAadv firmware UI host gate: renders the 12 states through the firmware UI code (plasmaadv_ui.h). */
#include <stdint.h>
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "plasmaadv_ui.h"
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
int main(int argc, char **argv)
{
    sim_main(argc, argv);
    pal_init();
    for (int i = 0; i < 12; ++i) {
        pa_render(PA_GATE[i]);
        char p[512]; snprintf(p, sizeof p, "%s/f%02d.rgb", argv[2], i + 1); wr565(p, scr, 135 * 240);
    }
    printf("GATE lv_now=%u theme=%d\n", (unsigned)lv_now, lv_theme);
    return 0;
}
