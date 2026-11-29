/* MOCK ONLY (2026-11-29, MOGOTCHIbot, sim-only, NOT in any bin): CYD pet page.
 * Off by default: LV_MOCK_MOGOTCHIBOT is 0, so v1.2.31 renders stay byte-identical (every hook compiles away).
 * This file only DRAWS plates, labels and EX.DATA sample figures. It does not implement any radio path.
 *
 * The pet IS the locked home-board bot in its locked spot (blob 2 chip-plate, face window
 * (65,88)-(174,197)). Come-to-life: the same art, theme-accent breathing glow, blinks and
 * reactions in the art's own square sockets, HUN/HS meters layered on the lower plate.
 * Dialogue lives in a special-edition banner (same LV_R_TICK size, distinct look).
 * Lower typist chips: SCAN / STATS / HATCH / LOG. Every figure is EX.DATA. */
#pragma once
/* v1.2.32 firmware port: LV_MG_SAMPLE 0 (firmware) = the pet eats REAL Wi-Fi scan results: every AP a Wi-Fi scan returns
 * (any scan: this page's SCAN chip, LOGbot, GIBSON, RADARbot, auto re-scan) adds food; hunger drains with time. FED UP when
 * fed, NEED SCAN when starving (< 30), RE-HATCH ME when it reaches 0 (HATCH brings it back). No handshake capture exists in this
 * firmware (no offensive radio), so HS stays 0 and the CAUGHT HS state is not reachable. No EX.DATA tags on real data.
 * LV_MG_SAMPLE 1 (host sim gate only) = the locked mock's EX.DATA states, pixel-for-pixel. */
#if LV_MOCK_MOGOTCHIBOT
#ifndef LV_MG_SAMPLE
#define LV_MG_SAMPLE 0
#endif
#define LV_MG_DRAIN_MS  6000u   /* real: -1 hunger every 6 s (full -> dead in 10 min without Wi-Fi) */
#define LV_MG_FOOD_AP   4       /* real: +4 hunger per AP a Wi-Fi scan returned */
static uint32_t lv_mg_eaten_seen = 0, lv_mg_drain_t = 0, lv_mg_life_eaten = 0;
enum { LV_MG_FED = 0, LV_MG_HUNGRY, LV_MG_FEED, LV_MG_DEAD };
enum { LV_MG_SCAN = 0, LV_MG_STATS, LV_MG_HATCH, LV_MG_LOG, LV_MG_NCHIP };
static int lv_mg_view = LV_MG_FED, lv_mg_chip = -1, lv_mg_flash_id = -1;
static int lv_mg_hun = 86, lv_mg_hs = 14, lv_mg_lvl = 3, lv_mg_ready = 0, lv_mg_onpg = 0, lv_mg_tour = 0;
static uint32_t lv_mg_flash_t = 0, lv_mg_last_glow = 0xFFFFFFFFu, lv_mg_t0 = 0, lv_mg_mat_t0 = 0;
#define LV_MG_BREATH_MS 1800
#define LV_MG_MAT_MS    540   /* scan-grid materialize of the scoreboard line */
#define LV_MG_BLINK_PER 2400
#define LV_MG_BLINK_MS  120
static const char *const LV_MG_CLAB[LV_MG_NCHIP] = { "SCAN", "STATS", "HATCH", "LOG" };
static const LvRect LV_MG_TAB[LV_MG_NCHIP] = {
    { 49, 240,  82, 285 }, { 86, 240, 119, 285 }, { 123, 240, 156, 285 }, { 160, 240, 193, 285 }
};
static void lv_mg_apply_state(int view)
{
    if (view != lv_mg_view) lv_mg_mat_t0 = lv_now;   /* new scoreboard line: scan-grid reveal */
    lv_mg_view = view;
    lv_mg_lvl = 3;
    lv_mg_flash_id = -1;
    if (view == LV_MG_FED)         { lv_mg_hun = 86; lv_mg_hs = 14; lv_mg_chip = -1; }
    else if (view == LV_MG_HUNGRY) { lv_mg_hun = 12; lv_mg_hs = 14; lv_mg_chip = -1; }
    else if (view == LV_MG_FEED)   { lv_mg_hun = 54; lv_mg_hs = 15; lv_mg_chip = LV_MG_SCAN; }
    else                           { lv_mg_hun =  0; lv_mg_hs = 14; lv_mg_chip = LV_MG_HATCH; }
}
static const char *lv_mg_line(void)
{
    /* Short scoreboard phrases (5x7-x2, 12 px/char; 11 glyphs = 132 px, fits the 238 px banner). */
    if (lv_mg_view == LV_MG_FED)     return "FED UP";
    if (lv_mg_view == LV_MG_HUNGRY)  return "NEED SCAN";
    if (lv_mg_view == LV_MG_FEED)    return "CAUGHT HS";
    return "RE-HATCH ME";
}
static void lv_mg_load(void)
{
    if (lv_mg_ready) return;
    lv_mg_ready = 1;
#if !LV_MG_SAMPLE
    lv_mg_hun = 60; lv_mg_hs = 0; lv_mg_lvl = 1; lv_mg_chip = -1;   /* real: a fresh hatch at power-on (RAM only) */
    lv_mg_eaten_seen = lv_wifi_eaten; lv_mg_drain_t = lv_now;
    lv_mg_view = LV_MG_FED;
    return;
#endif
    int view = LV_MG_FED;
#if LV_MG_SAMPLE
    if (getenv("SIM_MOG_TOUR") && getenv("SIM_MOG_TOUR")[0] && getenv("SIM_MOG_TOUR")[0] != '0')
        lv_mg_tour = 1;
    if (const char *s = getenv("SIM_MOG_STATE")) {
        if (s[0] == '1' || !strcmp(s, "hungry")) view = LV_MG_HUNGRY;
        else if (s[0] == '2' || !strcmp(s, "feed")) view = LV_MG_FEED;
        else if (s[0] == '3' || !strcmp(s, "dead")) view = LV_MG_DEAD;
        else view = LV_MG_FED;
    }
#endif
    lv_mg_apply_state(view);
}
#if !LV_MG_SAMPLE
/* real: drain + feed from the Wi-Fi scan counters, then pick the emotion. Lazy: also catches up for the time off the page. */
static void lv_mg_live(void)
{
    const int was_view = lv_mg_view, was_hun = lv_mg_hun, was_chip = lv_mg_chip, was_lvl = lv_mg_lvl;
    if (lv_mg_view != LV_MG_DEAD) {
        const uint32_t dt = (uint32_t)(lv_now - lv_mg_drain_t);
        if (dt >= LV_MG_DRAIN_MS) { const int k = (int)(dt / LV_MG_DRAIN_MS); lv_mg_drain_t += (uint32_t)k * LV_MG_DRAIN_MS; lv_mg_hun -= k; }
        const uint32_t food = lv_wifi_eaten - lv_mg_eaten_seen;
        if (food) { lv_mg_hun += (int)(food > 25u ? 25u : food) * LV_MG_FOOD_AP; lv_mg_life_eaten += food; }
        if (lv_mg_hun > 100) lv_mg_hun = 100;
        if (lv_mg_hun <= 0) { lv_mg_hun = 0; lv_mg_view = LV_MG_DEAD; lv_mg_chip = LV_MG_HATCH; }
        else lv_mg_view = lv_mg_hun < 30 ? LV_MG_HUNGRY : LV_MG_FED;
        lv_mg_lvl = 1 + (int)(lv_mg_life_eaten / 25u); if (lv_mg_lvl > 9) lv_mg_lvl = 9;
        if (lv_mg_view != LV_MG_DEAD) lv_mg_chip = (lv_job != LV_J_NONE && lv_mg_chip == LV_MG_SCAN) ? LV_MG_SCAN : (lv_mg_chip == LV_MG_SCAN ? -1 : lv_mg_chip);
    } else lv_mg_drain_t = lv_now;
    lv_mg_eaten_seen = lv_wifi_eaten;   /* a dead pet does not eat */
    if (lv_mg_view != was_view) lv_mg_mat_t0 = lv_now;   /* new scoreboard line: scan-grid reveal */
    if (lv_mg_view != was_view || lv_mg_hun != was_hun || lv_mg_chip != was_chip || lv_mg_lvl != was_lvl) lv_pg_dirty = true;
}
#endif
static void lv_mg_tick(void)
{
    lv_mg_load();
#if !LV_MG_SAMPLE
    lv_mg_live();
#endif
    if (lv_scr != LV_SC_HOME || lv_pg_page != LV_PG_MOGOTCHI) { lv_mg_onpg = 0; return; }
    if (!lv_mg_onpg) { lv_mg_onpg = 1; lv_mg_t0 = lv_now; lv_mg_mat_t0 = lv_now; }
    if (lv_mg_tour) {
        const uint32_t dt = (uint32_t)(lv_now - lv_mg_t0);
        int v = LV_MG_FED;
        if (dt >= 9000)      v = LV_MG_DEAD;
        else if (dt >= 6000) v = LV_MG_FEED;
        else if (dt >= 3000) v = LV_MG_HUNGRY;
        if (v != lv_mg_view) { lv_mg_apply_state(v); lv_pg_dirty = true; }
    }
    const uint32_t step = (lv_now % LV_MG_BREATH_MS) / 30u;
    if (step != lv_mg_last_glow) { lv_mg_last_glow = step; lv_pg_dirty = true; }
}
static bool lv_mg_banner_active(void)
{
    return lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_MOGOTCHI;
}
/* Soft breath lift toward white (variant C). Hungry stays dimmer; dead does not breathe. */
static int lv_mg_breath(void)
{
    if (lv_mg_view == LV_MG_DEAD) return 0;
    const uint32_t p = lv_now % LV_MG_BREATH_MS;
    const int half = LV_MG_BREATH_MS / 2;
    const int t = (int)((p < (uint32_t)half) ? p : (LV_MG_BREATH_MS - p));
    const int lo = (lv_mg_view == LV_MG_HUNGRY) ? 1 : (lv_mg_view == LV_MG_FEED ? 10 : 6);
    const int hi = (lv_mg_view == LV_MG_HUNGRY) ? 6 : (lv_mg_view == LV_MG_FEED ? 28 : 20);
    return lo + (hi - lo) * t / half;
}
static int lv_mg_blinking(void)
{
    if (lv_mg_view == LV_MG_DEAD) return 0;
    return (int)(lv_now % LV_MG_BLINK_PER) < LV_MG_BLINK_MS;
}
/* Remap the locked chip-plate's luminance onto the live Color UI accent. Eyes (c==0) stay black. */
static uint16_t lv_mg_face_map(uint16_t c, int x, int y)
{
    if (c == 0) return 0;
    const int r = (c >> 11) << 3, g = ((c >> 5) & 63) << 2, b = (c & 31) << 3;
    const int luma = (r * 3 + g * 6 + b) / 10;
    uint32_t T = lv_theme_at(lv_theme, x, y);
    if (lv_mg_view == LV_MG_HUNGRY) T = lv_mix3(T, 0x000000, 58, 100);   /* starving: dimmer, no scan to eat */
    if (lv_mg_view == LV_MG_DEAD)   T = lv_mix3(T, 0x141414, 90, 100);
    uint32_t shaded = lv_mix3(0x000000, T, luma, 255);
    int lift = lv_mg_breath();
    if (lift > 32) lift = 32;
    shaded = lv_mix3(shaded, 0xffffff, (lift * luma) / 255, 100);
    return lv_hex(shaded);
}
static uint16_t lv_mg_ink(int role, int x, int y) { return lv_c17_role_px(role, lv_theme_at(lv_theme, x, y)); }
static void lv_mg_text35(uint16_t *row, int y, int x, int gy, const char *s, uint16_t c)
{
    if (y < gy || y > gy + 4) return;
    for (int i = 0; s[i]; ++i) {
        int uc = (unsigned char)s[i]; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) continue;
        const uint16_t g = LV_F35[uc - 32];
        for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
            const int px = x + i * 4 + cc, py = gy + bb;
            if (y == py && px >= LV_PG_FX_X0 + 1 && px < LV_PG_FX_X0 + LV_PG_FX_S - 1) row[px] = c;
        }
    }
}
static void lv_mg_bar(uint16_t *row, int y, int x0, int x1, int y0, int y1, int pct, uint16_t on, uint16_t off, uint16_t fr)
{
    if (y < y0 || y > y1) return;
    if (pct < 0) pct = 0; if (pct > 100) pct = 100;
    const int fill = (pct <= 0) ? x0 : (x0 + 1 + (x1 - x0 - 2) * pct / 100);
    for (int x = x0; x <= x1; ++x) {
        if (x < LV_PG_FX_X0 + 1 || x >= LV_PG_FX_X0 + LV_PG_FX_S - 1) continue;
        const int edge = (y == y0 || y == y1 || x == x0 || x == x1);
        if (edge) row[x] = fr;
        else if (x <= fill) row[x] = on;
        else row[x] = off;
    }
}
/* Emotion in the locked sockets only (no new eye art).
 * Blink: full close with a 2 px slit. Starving/no Wi-Fi: heavy droop, a thin sad
 * opening left at the bottom of each socket. Feeding/Wi-Fi in: a 1 px theme gleam
 * on the lower inner edge (energized, still the same square sockets). */
static void lv_mg_lids(uint16_t *row, int y, int X0)
{
    const int ly = y - LV_PG_FX_Y0;
    const int blink = lv_mg_blinking();
    const int sad = (lv_mg_view == LV_MG_HUNGRY);
    const int gleam = (lv_mg_view == LV_MG_FEED);
    if (!blink && !sad && !gleam) return;
    const uint16_t lid = lv_mg_face_map(lv_rgb(200, 200, 200), X0 + 55, y);
    const uint16_t gl = lv_mg_ink(C17_LEAD, X0 + 55, y);
    for (int e = 0; e < 2; ++e) {
        const int x0 = LV_PG_EYE[e][0], y0 = LV_PG_EYE[e][1], x1 = LV_PG_EYE[e][2], y1 = LV_PG_EYE[e][3];
        if (ly < y0 || ly > y1) continue;
        const int mid = (y0 + y1) / 2;
        const int slit = (ly == mid || ly == mid + 1);
        const int open = (ly >= y1 - 4);          /* starving: only the bottom 5 px stay open */
        const int gleam_row = (ly == y1 - 2 || ly == y1 - 1);
        for (int lx = x0; lx <= x1; ++lx) {
            if (blink) {
                if (!slit) row[X0 + lx] = lid;
            } else if (sad && !open) {
                row[X0 + lx] = lid;
            } else if (gleam && gleam_row && lx > x0 + 2 && lx < x1 - 2) {
                row[X0 + lx] = gl;
            }
        }
    }
}
static void lv_mg_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    lv_mg_load();
    const int X0 = LV_PG_FX_X0, S = LV_PG_FACE_S, ly = y - LV_PG_FX_Y0;
    /* locked home-board chip art, same window, same pixels — then the pet effects */
    if (fr) memcpy(row + X0, fr, S * 2);
    else for (int x = 0; x < S; ++x) row[X0 + x] = 0;
    for (int lx = 0; lx < S; ++lx)
        row[X0 + lx] = lv_mg_face_map(row[X0 + lx], X0 + lx, y);
    /* same black code rain the TERMINALbot / GIBSONbot faces use; skip=1 keeps the sockets on top */
    if (lv_mg_view != LV_MG_DEAD) {
        const uint16_t pal[3] = { lv_hex(0x000000), lv_hex(0x000000), lv_hex(0x000000) };
        lv_pg_rain_row(row, y, pal, 1, LV_PG_MOGOTCHI);
    }
    lv_mg_lids(row, y, X0);   /* lids sit on top of the rain so a blink reads */
    /* HUN + HS meters layered on the lower plate, below the locked eye boxes (22..43). */
    const int wx0 = X0 + 8, wx1 = X0 + S - 9;
    const int wy0 = LV_PG_FX_Y0 + 90, wy1 = LV_PG_FX_Y0 + 107;
    if (y >= wy0 && y <= wy1) {
        for (int x = wx0; x <= wx1; ++x) {
            const int edge = (y == wy0 || y == wy1 || x == wx0 || x == wx1);
            row[x] = edge ? lv_rgb(58, 64, 72) : lv_rgb(0, 0, 0);
        }
        const uint16_t on = lv_mg_ink(C17_HOT, wx0 + 20, y);
        const uint16_t dim = lv_rgb(28, 32, 36);
        const uint16_t fr = lv_rgb(58, 64, 72);
        lv_mg_text35(row, y, wx0 + 2, wy0 + 2, "HUN", lv_mg_ink(C17_TAG, wx0 + 2, y));
        lv_mg_bar(row, y, wx0 + 16, wx1 - 2, wy0 + 2, wy0 + 7, lv_mg_hun, on, dim, fr);
        lv_mg_text35(row, y, wx0 + 2, wy0 + 10, "HS", lv_mg_ink(C17_TAG, wx0 + 2, y));
        lv_mg_bar(row, y, wx0 + 16, wx1 - 2, wy0 + 10, wy0 + 15, (lv_mg_hs * 100) / 20, on, dim, fr);
    }
    /* feeding: a small HS pip on the plate (the words live in the banner) */
    if (lv_mg_view == LV_MG_FEED) {
        if (ly == 10 || ly == 11) { row[X0 + 52] = row[X0 + 53] = lv_mg_ink(C17_LEAD, X0 + 52, y); }
        if (ly == 12 || ly == 13) { row[X0 + 51] = row[X0 + 52] = row[X0 + 53] = row[X0 + 54] = lv_mg_ink(C17_HOT, X0 + 52, y); }
        if (ly == 14 || ly == 15) { row[X0 + 52] = row[X0 + 53] = lv_mg_ink(C17_LEAD, X0 + 52, y); }
    }
#if LV_MG_SAMPLE
    lv_mg_text35(row, y, X0 + 34, LV_PG_FX_Y0 + 82, "EX.DATA", lv_rgb(90, 96, 102));
#endif
}
/* Special-edition banner: exact stock ticker rect {1,1,238,23}, distinct held plate, pet dialogue. */
/* Locked stripe chrome (verbatim stock ticker border), then a centered 5x7-x2
 * scoreboard line that scan-grid materializes in place. Our pixel fonts only. */
static void lv_mg_banner_draw(LvBand &B)
{
    lv_mg_load();
    lv_tk_alert = false;
    lv_cb_tint_colors(lv_theme);
    const int x0 = LV_R_TICK.x0, y0 = LV_R_TICK.y0, x1 = LV_R_TICK.x1, y1 = LV_R_TICK.y1;
    const uint16_t bg = lv_hex(lv_cb_g_bg), ink = lv_hex(lv_cb_g_ink), sh = lv_hex(lv_cb_g_shadow);
    const uint16_t sa = lv_hex(lv_cb_g_stripe_a), sb = lv_hex(lv_cb_g_stripe_b);
    b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, bg);
    const int ph = (int)(lv_now / 40);
    for (int y = y0; y <= y1; ++y) {
        if (!(y <= 3 || y >= 21)) continue;
        for (int x = x0; x <= x1; ++x) {
            const bool red = (((x + (y <= 3 ? y : -y) + ph) / 5) & 1);
            b_pix(B, x, y, red ? sa : sb);
        }
    }
    const char *msg = lv_mg_line();
    const int sc = 2, gw = 6 * sc, gh = 8 * sc;
    const int w = (int)strlen(msg) * gw;
    const int tx = x0 + ((x1 - x0 + 1) - w) / 2, ty = 5;
    uint32_t dt = (uint32_t)(lv_now - lv_mg_mat_t0);
    if (lv_mg_mat_t0 == 0) dt = LV_MG_MAT_MS;
    const int mat = (dt < (uint32_t)LV_MG_MAT_MS);
    const int scan = mat ? (int)(dt * (gh + 2) / LV_MG_MAT_MS) : gh + 2;
    const int grid_on = mat && dt < (uint32_t)(LV_MG_MAT_MS * 3 / 4);
    /* faint scan grid in the scoreboard well (theme accent, 6x4 pitch) while it materializes */
    if (grid_on) {
        const uint16_t gc = lv_hex(lv_mix3(lv_cb_g_stripe_a, lv_cb_g_bg, 40, 100));
        for (int y = 5; y <= 19; ++y) for (int x = tx - 4; x < tx + w + 4 && x <= x1; ++x) {
            if (x < x0) continue;
            if ((x % 6) == 0 || (y % 4) == 1) b_pix(B, x, y, gc);
        }
        const int sy = ty + scan;
        if (sy >= 5 && sy <= 19) for (int x = tx - 4; x < tx + w + 4 && x <= x1; ++x)
            if (x >= x0) b_pix(B, x, sy, ink);
    }
    /* 5x7 GLCD at scale 2 — the same stock ticker font, centered like a scoreboard. */
    auto plot = [&](int x, int y, uint16_t c) {
        const int ly = y - ty;
        if (ly > scan) return;
        if (grid_on && ((x + y) & 1) && ly + 2 >= scan) return;   /* lattice on the leading edge */
        b_pix(B, x + 1, y + 1, sh);
        b_pix(B, x, y, c);
    };
    for (int i = 0; msg[i]; ++i) {
        int ch = (unsigned char)msg[i]; if (ch < 0x20 || ch > 0x7e) ch = '?';
        const uint8_t *g = LV_GLCD + (ch - 0x20) * 5;
        const int gx = tx + i * gw;
        for (int cx = 0; cx < 5; ++cx) for (int cy = 0; cy < 8; ++cy) if (g[cx] >> cy & 1)
            for (int dy = 0; dy < sc; ++dy) for (int dx = 0; dx < sc; ++dx)
                plot(gx + cx * sc + dx, ty + cy * sc + dy, ink);
    }
    /* EX.DATA in the 3x5 house font, held on the right — not part of the score. */
#if LV_MG_SAMPLE
    b_text35(B, x1 - 30, 9, "EX.DATA", lv_hex(lv_mix3(lv_cb_g_ink, lv_cb_g_bg, 50, 100)));
#endif
}
static void lv_mg_pchar35(int x, int y, char ch, uint16_t c)
{
    int uc = (unsigned char)ch; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) return;
    const uint16_t g = LV_F35[uc - 32];
    for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
        const int px = x + cc, py = y + bb;
        const int bx = px - LV_CB_PX0, by = py - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
}
static void lv_mg_btn(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash)
{
    const uint16_t fr = lv_rgb(41, 52, 66);
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        const int o = (x == x0 || x == x1 || y == y0 || y == y1);
        uint16_t c = o ? fr : lv_rgb(0, 0, 0);
        if (lit && o) c = lv_mg_ink(C17_HOT, x, y);
        else if (lit && !o) c = lv_mg_ink(C17_T1, x, y);
        if (flash) c = lv_hi(c);
        const int bx = x - LV_CB_PX0, by = y - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
    if (!lab) return;
    const int lw = (int)strlen(lab) * 4 - 1, cx = (x0 + x1 - lw) / 2, cy = (y0 + y1 - 4) / 2;
    const uint16_t ink = lit ? lv_mg_ink(C17_LEAD, cx, cy) : lv_mg_ink(C17_BODY, cx, cy);
    for (int i = 0; lab[i]; ++i) lv_mg_pchar35(cx + i * 4, cy, lab[i], ink);
}
static void lv_mg_panel_render(void)
{
    lv_mg_load();
    for (int by = 0; by < LV_CB_PH; ++by) {
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    const int PX0 = LV_CB_PX0;
    char st[28];
    snprintf(st, sizeof st, "L%d HS%d", lv_mg_lvl, lv_mg_hs);
    st[16] = 0;
    for (int i = 0; st[i]; ++i) lv_c17_char(PX0 + 6 + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
#if LV_MG_SAMPLE
    const char *EX = "EX.DATA";
    for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
#endif
    for (int i = 0; i < LV_MG_NCHIP; ++i) {
        const int flash = (lv_mg_flash_id == i && (int32_t)(lv_mg_flash_t - lv_now) > 0);
        lv_mg_btn(LV_MG_TAB[i].x0, LV_MG_TAB[i].y0, LV_MG_TAB[i].x1, LV_MG_TAB[i].y1, LV_MG_CLAB[i], lv_mg_chip == i, flash);
    }
}
static void lv_mg_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH || !lv_c17_bufp) return;
    if (y == LV_CB_PY0) lv_mg_panel_render();
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
static const char *lv_mg_tap(int x, int y)
{
    lv_mg_load();
    for (int i = 0; i < LV_MG_NCHIP; ++i) if (lv_in(LV_MG_TAB[i], x, y)) {
        lv_mg_flash_id = i; lv_mg_flash_t = lv_now + 160; lv_pg_dirty = true;
        lv_mg_chip = i;
#if !LV_MG_SAMPLE
        /* real: SCAN starts a normal Wi-Fi scan (the meal); HATCH brings a dead pet back; STATS / LOG only flash (as the mock) */
        if (i == LV_MG_SCAN)  { if (lv_mg_view == LV_MG_DEAD) { lv_mg_chip = LV_MG_HATCH; return "mg-scan-dead"; }
                                if (lv_job == LV_J_NONE) lv_job_start(LV_J_WIFI, -1); return "mg-scan"; }
        if (i == LV_MG_HATCH) { if (lv_mg_view == LV_MG_DEAD) { lv_mg_view = LV_MG_FED; lv_mg_hun = 60; lv_mg_life_eaten = 0; lv_mg_lvl = 1; lv_mg_drain_t = lv_now; lv_mg_eaten_seen = lv_wifi_eaten; lv_mg_mat_t0 = lv_now; }
                                lv_mg_chip = -1; return "mg-hatch"; }
        if (lv_mg_view == LV_MG_DEAD) lv_mg_chip = LV_MG_HATCH; else lv_mg_chip = -1;
        return i == LV_MG_STATS ? "mg-stats" : "mg-log";
#endif
        if (i == LV_MG_SCAN)  { if (lv_mg_view != LV_MG_DEAD) lv_mg_apply_state(LV_MG_FEED); return "mg-scan"; }
        if (i == LV_MG_HATCH) { lv_mg_apply_state(LV_MG_DEAD); return "mg-hatch"; }
        if (i == LV_MG_STATS) { if (lv_mg_view == LV_MG_DEAD) lv_mg_chip = LV_MG_HATCH; return "mg-stats"; }
        if (i == LV_MG_LOG)   { if (lv_mg_view == LV_MG_DEAD) lv_mg_chip = LV_MG_HATCH; return "mg-log"; }
        return "mg-chip";
    }
    return nullptr;
}
#endif
