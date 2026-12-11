/* rev6.7 theme CANDIDATES (MOCK, not in the live cycle): 15 position-varying multi-colour themes = EXT 25..39 = fw theme 35..49 =
 * CONTROLbot candidate slots 33..47. Same v1.2.37 format as new_themes_v3.h (ext_theme_at(t, x, y) over the 240x320 portrait frame,
 * ext_multi true for t >= 12, so lv_cb_reink / lv_multi_ink re-ink every role per pixel). Every palette stop keeps sec_lum1000 >= 250
 * so sec_legible never has to wash a stop out (text stays readable, black eyes/glyphs keep contrast). */
#define CAND_FIRST 25
#define CAND_N 15
static uint32_t cand_at(int e, int x, int y)
{
    const float PI_ = 3.14159265f;
    switch (e) {
    case 25: {   /* DAWN BREAK: left-to-right violet -> pink -> orange -> gold -> cream sunrise */
        static const uint32_t S[5] = {0x9a68ff, 0xff3d92, 0xff7a1c, 0xffc21a, 0xfff07a};
        int u = x < 30 ? 30 : x > 210 ? 210 : x; u -= 30; const int seg = 45, i = u / seg >= 4 ? 3 : u / seg;
        return lv_mix3(S[i], S[i + 1], u - i * seg, seg);
    }
    case 26: {   /* TEST CARD: eight broadcast colour bars, 30 px each */
        static const uint32_t B[8] = {0xe6e6e6, 0xffe600, 0x00e5ff, 0x1fff4a, 0xff2bd6, 0xff3a3a, 0x3f7dff, 0xff9a1c};
        return B[(x / 30) & 7];
    }
    case 27: return (((x / 16) + (y / 16)) & 1) ? 0xff2bd6 : 0x00e5ff;   /* CHECKER POP: 16 px cyan / magenta checkerboard */
    case 28: {   /* TIDE POOL: rolling wave bands, aqua -> seafoam -> sand -> blue */
        static const uint32_t P[4] = {0x00c8d4, 0x2dff9e, 0xffe27a, 0x3f8cff};
        return ext_lerp_ring(P, 4, y + (int)(18.f * std::sin(x / 17.f)), 120);
    }
    case 29: {   /* SUNBURST: 16 hard rays gold / orange from the face centre, fading to rose at the rim */
        const float dx = x - 120.f, dy = y - 143.f, a = std::atan2(dy, dx), r = std::sqrt(dx * dx + dy * dy);
        const int idx = (int)((a + PI_) * (16.f / (2.f * PI_)));
        const uint32_t c = (idx & 1) ? 0xffc61a : 0xff6a1a;
        return lv_mix3(c, 0xff4d84, r > 200.f ? 200 : (int)r, 200);
    }
    case 30: {   /* NEBULA: diagonal violet -> magenta -> cyan cloud with white star specks */
        static const uint32_t S[3] = {0x9a68ff, 0xff3cc8, 0x00d8ff};
        int u = (x * 5 + y * 3) / 2 - 200; u = u < 0 ? 0 : u > 799 ? 799 : u; const int i = u / 400;
        if (((ext_hash(x, y) >> 8) % 53) == 0) return 0xffffff;
        return lv_mix3(S[i], S[i + 1], u - i * 400, 400);
    }
    case 31: {   /* TARTAN: blue / red / yellow-pin plaid on green, overlaps blend */
        auto band = [](int v) -> uint32_t { v %= 64; return v < 16 ? 0x4a86ff : v < 20 ? 0xffd400 : v < 36 ? 0x12c46a : v < 44 ? 0xff5a64 : 0x12c46a; };
        const uint32_t a = band(x), b = band(y + 20);
        if (a == 0xffd400 || b == 0xffd400) return 0xffd400;
        return a == b ? a : lv_mix3(a, b, 1, 2);
    }
    case 32: {   /* CHEVRON FLASH: orange / cream / teal / amber zig-zag, 14 px bands */
        static const uint32_t P[4] = {0xff5a1f, 0xfff1c9, 0x00c2b0, 0xffb21f};
        int zz = (x % 64) - 32; if (zz < 0) zz = -zz;
        return P[((y + zz) / 14) & 3];
    }
    case 33: {   /* HALFTONE: hot-pink dots on cyan, dots shrink down the frame */
        const int row = y / 9; const int cx = (x + (row & 1) * 4) % 9 - 4, cy = y % 9 - 4;
        const float r = 4.4f - 2.6f * (y / 320.f);
        return (float)(cx * cx + cy * cy) <= r * r ? 0xff2d95 : 0x14d8ea;
    }
    case 34: {   /* TRI SPLIT: three vertical thirds (rose | gold | sky), LED module gaps every 15 rows like the splits */
        const uint32_t c = x < 80 ? 0xff4d7e : x < 160 ? 0xffe600 : 0x00d4ff;
        return (y % 15 == 14) ? lv_mix3(c, 0, 45, 100) : c;
    }
    case 35: {   /* QUAD SPLIT: four quadrants round the face centre, LED gaps every 15 rows */
        const uint32_t c = y < 143 ? (x < 120 ? 0x9a6cff : 0x9dff2e) : (x < 120 ? 0xff7a18 : 0x19d5ff);
        return (y % 15 == 14) ? lv_mix3(c, 0, 45, 100) : c;
    }
    case 36: {   /* OIL SLICK: swirling petal rings, aqua -> violet -> pink -> gold */
        static const uint32_t P[4] = {0x00ffd0, 0x9a78ff, 0xff2fa0, 0xffc400};
        const float dx = x - 120.f, dy = y - 160.f, r = std::sqrt(dx * dx + dy * dy), a = std::atan2(dy, dx);
        return ext_lerp_ring(P, 4, (int)(r * 5.f + 70.f * std::sin(a * 3.f + r / 40.f)), 400);
    }
    case 37: {   /* CANDY BANDS: slanted 18 px bands, pink / mint / lemon */
        static const uint32_t P[3] = {0xff5fa2, 0x3dffc0, 0xfff04a};
        return P[((y + x / 4) / 18) % 3];
    }
    case 38: {   /* FIRE ICE: diagonal duotone crossfade, flame red -> amber -> white -> sky -> ice blue */
        static const uint32_t S[5] = {0xff4a2a, 0xffb02e, 0xfff4e6, 0x6adcff, 0x3f8cff};
        int u = x * 3 - y * 2 + 300; u = u < 0 ? 0 : u > 599 ? 599 : u; const int seg = 150, i = u / seg;
        return lv_mix3(S[i], S[i + 1], u - i * seg, seg);
    }
    default: {   /* 39 CODE RAIN: falling green columns, white-green heads, tails fade to deep green */
        if (x % 6 == 5) return 0x00a040;
        const int ph = (int)(ext_hash(x / 6, 7) % 97), p = (y + ph * 5) % 120;
        if (p < 6) return 0xd8ffd8;
        return lv_mix3(0x00ff5a, 0x00a848, p, 120);
    }
    }
}
/* single-colour fallbacks (ACC / ACCD / HDR / FRAME): each theme's dominant ink; ACCD ~ 41 % of it, HDR = 40 % toward white */
static const uint32_t CAND_ACC[CAND_N] = {0xff7a1c, 0xffe600, 0x00e5ff, 0x2dff9e, 0xffc61a, 0xff3cc8, 0x12c46a, 0xff5a1f, 0xff2d95, 0xffe600, 0x9dff2e, 0xff2fa0, 0xff5fa2, 0xff6a2a, 0x00ff5a};
