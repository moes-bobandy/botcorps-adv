/* v3 NEW themes mock (Mobandy 2026-11-16 11:17 AM ET): EXT_* = the 12 CYD themes from the verbatim lv_core.h copy (unchanged)
 * + 4 NEW patterned candidates (12..15). Nothing in cyd_themes_lv_core_copy.h is edited; this header only appends. */
/* v1.2.22 theme refresh (Mobandy 2026-11-25): EXT 0 = CYBER TEAL (was NEON GRAPE), 12 = VAPOR GRID (was CIRCUIT), 13 = AMBER CRT
 * (was SONAR), + 16..18 SUNSET / TRON / ACID GRID. Patterns ported verbatim from mock/cyd-theme-refresh-2026-11-25 7c3c717. */
#include <cmath>
#define EXT_NTHEME 40   /* rev6.7 candidates: + 25..39 (cand_themes.h) */   /* split-themes mock 2026-11-29: + 19..24 two-colour splits (POLICE SIREN structure, no white seam) */
static const uint32_t EXT_ACC[EXT_NTHEME]  = {0x00e0a8, 0xdd00ac, 0x92ff02, 0x00ffff, 0x345efb, 0xfd6b00, 0xffda00, 0xff24fd, 0x20fe01, 0x00fe02, 0xfe0001, 0xff0052,
                                              0x00e8ff, 0xffb010, 0xc9a8ff, 0x9aa36a, 0xff7a18, 0x40f0ff, 0xa8ff20,
                                              0xff2ea6, 0x9a2cff, 0xff7618, 0x00c8b4, 0xffc420, 0xff20d0,
                                              0xff7a1c, 0xffe600, 0x00e5ff, 0x2dff9e, 0xffc61a, 0xff3cc8, 0x12c46a, 0xff5a1f, 0xff2d95, 0xffe600, 0x9dff2e, 0xff2fa0, 0xff5fa2, 0xff6a2a, 0x00ff5a};
static const uint32_t EXT_ACCD[EXT_NTHEME] = {0x005c44, 0x68004f, 0x4a6010, 0x00636d, 0x0e5166, 0x61480f, 0x6a5a00, 0x690d69, 0x0d690d, 0x086908, 0x690405, 0x690022,
                                              0x3b1866, 0x683c00, 0x4f3f72, 0x3a4a2a, 0x691808, 0x0a3a5c, 0x2a6908,
                                              0x681244, 0x3f1268, 0x683009, 0x005249, 0x68500d, 0x680d55,
                                              0x68320b, 0x685e00, 0x005d68, 0x126840, 0x68510a, 0x681852, 0x07502b, 0x68240c, 0x68123d, 0x685e00, 0x406812, 0x681341, 0x682642, 0x682b11, 0x006824};
static const uint32_t EXT_HDR[EXT_NTHEME]  = {0x78ffd8, 0xdc4aac, 0xb9fb4f, 0x4afffc, 0x6891ff, 0xf4b24c, 0xffe86a, 0xff6afd, 0x6aff6b, 0x6afe6c, 0xff6a6b, 0xff6a96,
                                              0xff78e0, 0xffe082, 0xffc2ee, 0xd8cc98, 0xffc878, 0xc0ffff, 0xe0ff88,
                                              0x82a6ff, 0xbaff78, 0x788ae4, 0xffa596, 0xb88aff, 0x8cffca,
                                              0xffaf76, 0xfff066, 0x66efff, 0x81ffc4, 0xffdc75, 0xff8ade, 0x70dba5, 0xff9c78, 0xff81bf, 0xfff066, 0xc4ff81, 0xff82c6, 0xff9fc7, 0xffa57f, 0x66ff9c};
static bool ext_multi(int t) { return (t >= 7 && t <= 10) || t >= 12; }
static uint32_t ext_lerp_ring(const uint32_t *P, int n, int u, int period)   /* smooth cyclic blend through n stops */
{
    u %= period; if (u < 0) u += period; const int seg = period / n, k = u / seg, f = u % seg;
    return lv_mix3(P[k % n], P[(k + 1) % n], f, seg);
}
static uint32_t ext_hash(int a, int b) { uint32_t h = (uint32_t)(a * 73856093) ^ (uint32_t)(b * 19349663); h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15; return h; }
/* split-themes mock (Mobandy 2026-11-29): two-colour splits cloned from POLICE SIREN (themes_spec_v2.h SEC_SIREN): left colour | right
 * colour, LED module gaps every 15 rows (45 % darker), same as SIREN. SIREN has a 9 px WHITE seam (x 116..124) down the middle; these do
 * NOT: the halves meet at x 120 with no divider (Mobandy: no white line). SIREN itself is unchanged. */
static uint32_t ext_split(uint32_t l, uint32_t r, int x, int y)
{
    const uint32_t c = x < 120 ? l : r;
    return (y % 15 == 14) ? lv_mix3(c, 0, 45, 100) : c;
}
#include "cand_themes.h"
static uint32_t ext_theme_at(int t, int x, int y)
{
    if (t >= CAND_FIRST && t < CAND_FIRST + CAND_N) return cand_at(t, x, y);
    switch (t) {
    case 12: {   /* VAPOR: neon horizon + receding perspective cyber-grid (v1.2.22: replaces CIRCUIT, boot default) */
        if (y < 146) return lv_mix3(0x00b4ff, 0xff28c8, y, 145);
        if (y <= 154) return 0xffe8ff;
        const int dy = y - 154;
        const bool hline = ((dy >= 8 && dy <= 10) || (dy >= 22 && dy <= 24) || (dy >= 40 && dy <= 42)
                         || (dy >= 64 && dy <= 66) || (dy >= 94 && dy <= 96) || (dy >= 130 && dy <= 132));
        const int gx = (x - 120) * 64 / (dy + 20);
        const bool vline = ((gx % 24 + 24) % 24) < 3;
        if (hline || vline) return lv_mix3(0xff48dc, 0x00f4ff, dy, 165);
        return lv_mix3(0x7018c0, 0x0078b8, dy, 165);
    }
    case 13: {   /* AMBER: warm amber phosphor CRT bloom + scanlines (v1.2.22: replaces SONAR) */
        static const uint32_t S[4] = {0xfff0b0, 0xffbe24, 0xd87400, 0x6b3200};
        int dx = x - 120, dy = y - 160; if (dx < 0) dx = -dx; if (dy < 0) dy = -dy;
        int b = (dx * 5 + dy * 4) / 4; if (b > 255) b = 255;
        const int seg = 255 / 3, i = b / seg >= 3 ? 2 : b / seg;
        const uint32_t c = lv_mix3(S[i], S[i + 1], b - i * seg, seg);
        return (y % 4 == 3) ? lv_mix3(c, 0x1a0800, 38, 100) : c;
    }
    case 14: {   /* HOLO: iridescent foil, soft pastel sheen flowing on a wavy diagonal */
        static const uint32_t P[5] = {0x8ef6ff, 0xc9a8ff, 0xff9ee6, 0xfff1a8, 0x9effc4};
        return ext_lerp_ring(P, 5, x * 2 + y + (int)(28.f * std::sin(y / 23.f)), 400);
    }
    case 15: {   /* CAMO: digital woodland ops camo, 10 px blocks clumped by a coarse layer */
        static const uint32_t P[4] = {0x2c3a26, 0x55703a, 0x9aa36a, 0xcbbb8a};
        const int bx = x / 10, by = y / 10;
        return P[((ext_hash(bx / 3, by / 3) & 3) * 2 + (ext_hash(bx, by) & 3)) / 2 % 4];
    }
    case 16: {   /* SUNST: sunset grid - orange-to-magenta sky, gold horizon, warm receding grid (VAPOR structure, palette only) */
        if (y < 146) return lv_mix3(0xff6a10, 0xff1878, y, 145);
        if (y <= 154) return 0xffe8a0;
        const int dy = y - 154;
        const bool hline = ((dy >= 8 && dy <= 10) || (dy >= 22 && dy <= 24) || (dy >= 40 && dy <= 42)
                         || (dy >= 64 && dy <= 66) || (dy >= 94 && dy <= 96) || (dy >= 130 && dy <= 132));
        const int gx = (x - 120) * 64 / (dy + 20);
        const bool vline = ((gx % 24 + 24) % 24) < 3;
        if (hline || vline) return lv_mix3(0xff6030, 0xff40c0, dy, 165);
        return lv_mix3(0x801020, 0x301040, dy, 165);
    }
    case 17: {   /* TRON: ice-cyan / electric-blue grid on deep navy (VAPOR structure, palette only) */
        if (y < 146) return lv_mix3(0x041848, 0x1860c0, y, 145);
        if (y <= 154) return 0xc8ffff;
        const int dy = y - 154;
        const bool hline = ((dy >= 8 && dy <= 10) || (dy >= 22 && dy <= 24) || (dy >= 40 && dy <= 42)
                         || (dy >= 64 && dy <= 66) || (dy >= 94 && dy <= 96) || (dy >= 130 && dy <= 132));
        const int gx = (x - 120) * 64 / (dy + 20);
        const bool vline = ((gx % 24 + 24) % 24) < 3;
        if (hline || vline) return lv_mix3(0x80ffff, 0x2080ff, dy, 165);
        return lv_mix3(0x041830, 0x020818, dy, 165);
    }
    case 18: {   /* ACID: lime-to-teal toxic grid (VAPOR structure, palette only) */
        if (y < 146) return lv_mix3(0xb0ff20, 0x00e0a0, y, 145);
        if (y <= 154) return 0xe8ffc0;
        const int dy = y - 154;
        const bool hline = ((dy >= 8 && dy <= 10) || (dy >= 22 && dy <= 24) || (dy >= 40 && dy <= 42)
                         || (dy >= 64 && dy <= 66) || (dy >= 94 && dy <= 96) || (dy >= 130 && dy <= 132));
        const int gx = (x - 120) * 64 / (dy + 20);
        const bool vline = ((gx % 24 + 24) % 24) < 3;
        if (hline || vline) return lv_mix3(0xc8ff20, 0x00ffc8, dy, 165);
        return lv_mix3(0x186820, 0x084040, dy, 165);
    }
    case 19: return ext_split(0xff2ea6, 0x2f6bff, x, y);   /* PINK BLUE SPLIT */
    case 20: return ext_split(0x9a2cff, 0x8cff1e, x, y);   /* PURPLE LIME SPLIT */
    case 21: return ext_split(0xff7618, 0x1e3cd2, x, y);   /* ORANGE DARK BLUE SPLIT */
    case 22: return ext_split(0x00c8b4, 0xff6a50, x, y);   /* TEAL CORAL SPLIT */
    case 23: return ext_split(0xffc420, 0x8a3cff, x, y);   /* GOLD VIOLET SPLIT */
    case 24: return ext_split(0xff20d0, 0x40ffa8, x, y);   /* MAGENTA MINT SPLIT */
    default: return lv_theme_at(t, x, y);
    }
}
