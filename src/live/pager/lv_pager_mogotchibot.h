/* MOCK ONLY (2026-11-29, MOGOTCHIbot, sim-only, NOT in any bin): CYD pet page.
 * Off by default: LV_MOCK_MOGOTCHIBOT is 0, so v1.2.31 renders stay byte-identical (every hook compiles away).
 * This file only DRAWS plates, labels and EX.DATA sample figures. It does not implement any radio path.
 *
 * The pet IS the locked home-board bot in its locked spot (blob 2 chip-plate, face window
 * (65,88)-(174,197)). Come-to-life: the same art, theme-accent breathing glow, blinks and
 * reactions in the art's own square sockets, HUN/HS meters layered on the lower plate.
 * Dialogue lives in a special-edition banner (same LV_R_TICK size, distinct look).
 * Lower typist chips: SCAN / STATS / HATCH / LOG. Every figure is EX.DATA.
 *
 * 2026-11-29 AWAKE UI mock (SIM_MOG_UI): only the banner chrome and the four control
 * stylings change. The locked pet (chip-plate, emotion, HUN+HS meters, centered 5x7-x2
 * scoreboard pop, no scrolling text) is untouched. A = RADARbot termlist (52b232e).
 * B = GIBSON scan-board chip panel (lv_rd_panel_buttons). C = home-board chip frames
 * with metallic faces (drawBotChipK / e_metal_face / hb_gib_face, variant O).
 * S = still home (pet frozen, terminal readout).
 * D/E = Tamagotchi-styled banners in the SAME LV_R_TICK {1,1,238,23} strip: the phrase
 * pops in, then slides across and exits (no-scroll override for D/E only). D = P1
 * printed icon-row + monochrome LCD well; E = Hungry/Happy meter (4 hearts + discipline
 * bar) on a cooler LCD well. Controls stay the locked typist chips.
 * F = Mobandy pick: A's termlist controls (52b232e) + E's Tamagotchi LCD banner,
 * both paths verbatim. MOCK ONLY, no bin. */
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
static int lv_mg_ui(void);
static int lv_mg_still(void);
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
#if LV_MG_SAMPLE
    if (lv_mg_ui() != 4 && lv_mg_view != LV_MG_DEAD && lv_mg_chip < 0)
        lv_mg_chip = LV_MG_SCAN;   /* stills: show the selected-control treatment */
    lv_mg_mat_t0 = 0;              /* scoreboard already materialized in the stills */
#endif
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
    /* Home still (S): leave the stock ticker alone — same banner every other
     * home pager page uses (lv_scene_ticker / tint path). Do not redraw it.
     * Special-edition banners (A–E) belong only on the awake screen after tap.
     * At ceae9db this hook was true for the whole MOGOTCHIbot page, so that
     * home page did NOT use the standard banner. */
    if (lv_scr != LV_SC_HOME || lv_pg_page != LV_PG_MOGOTCHI) return false;
    if (lv_mg_still()) return false;
    return true;
}
/* SIM_MOG_UI: A/1 terminal, B/2 GIBSON chip panel, C/3 home chip frames, S/4 still home,
 * D/5 Tamagotchi icon-row LCD banner, E/6 Tamagotchi meter LCD banner,
 * F/7 = A termlist controls + E banner (verbatim). Default A. */
static int lv_mg_ui(void)
{
#if LV_MG_SAMPLE
    if (const char *s = getenv("SIM_MOG_UI")) {
        if (s[0] == 'B' || s[0] == 'b' || s[0] == '2') return 2;
        if (s[0] == 'C' || s[0] == 'c' || s[0] == '3') return 3;
        if (s[0] == 'S' || s[0] == 's' || s[0] == '4') return 4;
        if (s[0] == 'D' || s[0] == 'd' || s[0] == '5') return 5;
        if (s[0] == 'E' || s[0] == 'e' || s[0] == '6') return 6;
        if (s[0] == 'F' || s[0] == 'f' || s[0] == '7') return 7;
    }
#endif
    return 1;
}
static int lv_mg_still(void) { return lv_mg_ui() == 4; }
/* Soft breath lift toward white (variant C). Hungry stays dimmer; dead does not breathe. */
static int lv_mg_breath(void)
{
    if (lv_mg_still()) return 0;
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
    if (lv_mg_still()) return 0;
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
    /* Source chip-plate luma is mid-grey; mixing from black crushed the remapped
     * face vs CONTROLbot's full-brightness baked chip. Expand luma so midtones
     * reach more of T. Still (S): no blink/breath/rain, but a constant peak lift
     * so the freeze is not a grey-out. */
    int lu = luma;
    if (lu > 0) { lu = lu * 200 / 100; if (lu > 255) lu = 255; }
    uint32_t shaded = lv_mix3(0x000000, T, lu, 255);
    int lift = lv_mg_breath();
    if (lv_mg_still()) lift = 20;   /* peak FED breath as a held value, not a cycle */
    if (lift > 32) lift = 32;
    shaded = lv_mix3(shaded, 0xffffff, (lift * lu) / 255, 100);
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
    if (lv_mg_view != LV_MG_DEAD && !lv_mg_still()) {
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

/* ---- 2026-11-29 AWAKE UI helpers (clone locked painters; banner + controls only) ---- */
#define LV_MG_GREEN 0x00FF41   /* same terminal green as the RADARbot termlist (LV_RS_GREEN, 52b232e) */
static void lv_mg_mark(LvBand *B, int x, int y, const char *lab)
{
    /* tiny A/B/C/S in the banner well, 3x5, dim, does not sit on the scoreboard */
    if (!lab || !lab[0]) return;
    const uint16_t c = lv_rgb(90, 96, 102);
    if (B) b_text35(*B, x, y, lab, c);
}
static const char *lv_mg_ui_lab(void)
{
    const int u = lv_mg_ui();
    return u == 2 ? "B" : u == 3 ? "C" : u == 4 ? "S" : u == 5 ? "D" : u == 6 ? "E" : u == 7 ? "F" : "A";
}
/* termlist glyph path, copied from lv_rs_gput / lv_rs_gchar (52b232e lv_pager_radar.h) */
static void lv_mg_gput(uint16_t c, int px, int py)
{
    const int bx = px - LV_CB_PX0, by = py - LV_CB_PY0;
    if (bx < 2 || bx > LV_CB_PW - 3 || by < 2 || by > LV_CB_PH - 3) return;
    if (py & 1) c = lv_dim(c, 7, 8);
    lv_c17_buf[by][bx] = lv_c17_maxc(lv_c17_buf[by][bx], c);
}
static void lv_mg_gchar(int x, int y, char ch, uint16_t fg, uint16_t bloom)
{
    const unsigned uc = (unsigned char)ch;
    if (uc <= 32 || uc > 126) return;
    const uint8_t *col5 = &LV_GLCD[(uc - 32) * 5];
    for (int pass = 1; pass < 3; ++pass)
        for (int c = 0; c < 5; ++c) for (int r = 0; r < 7; ++r) if (col5[c] >> r & 1) {
            const int px = x + c, py = y + r;
            if (pass == 1) { lv_mg_gput(bloom, px - 1, py); lv_mg_gput(bloom, px + 1, py); lv_mg_gput(bloom, px, py - 1); lv_mg_gput(bloom, px, py + 1); }
            else lv_mg_gput(fg, px, py);
        }
}
static void lv_mg_termline(int x, int y, const char *s, int sel)
{
    const uint16_t G = lv_hex(LV_MG_GREEN), Gb = lv_hex(0x003A12);
    for (int i = 0; s[i]; ++i) {
        if (sel) lv_mg_gchar(x + i * 6, y, s[i], G, Gb);
        else lv_c17_char(x + i * 6, y, s[i], C17_BODY, C17_T1, C17_NONE);
    }
}
/* GIBSON scan-board chip-panel colours, verbatim from lv_rd_panel_buttons (lv_radar.h). */
static const uint32_t LV_MG_BCOL[4] = { 0x30e8ff, 0xa0a0a8, 0xff2ad4, 0x00fc00 }; /* SCAN cyan, STATS grey, HATCH magenta, LOG lime (WATCH_COLOR ~0xA7E0) */
static void lv_mg_buf_fill(int x0, int y0, int x1, int y1, uint16_t c)
{
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        const int bx = x - LV_CB_PX0, by = y - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
}
static void lv_mg_buf_frame(int x0, int y0, int x1, int y1, uint16_t c)
{
    for (int x = x0; x <= x1; ++x) {
        const int b0 = x - LV_CB_PX0, t0 = y0 - LV_CB_PY0, t1 = y1 - LV_CB_PY0;
        if (b0 >= 2 && b0 <= LV_CB_PW - 3) {
            if (t0 >= 2 && t0 <= LV_CB_PH - 3) lv_c17_buf[t0][b0] = c;
            if (t1 >= 2 && t1 <= LV_CB_PH - 3) lv_c17_buf[t1][b0] = c;
        }
    }
    for (int y = y0; y <= y1; ++y) {
        const int by = y - LV_CB_PY0, l = x0 - LV_CB_PX0, r = x1 - LV_CB_PX0;
        if (by >= 2 && by <= LV_CB_PH - 3) {
            if (l >= 2 && l <= LV_CB_PW - 3) lv_c17_buf[by][l] = c;
            if (r >= 2 && r <= LV_CB_PW - 3) lv_c17_buf[by][r] = c;
        }
    }
}
/* B: lv_rd_panel_buttons (fill, 1 px frame, 3x5 label; selected = dim fill + white text). */
static void lv_mg_btn_gibson(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash, int id)
{
    const uint16_t C = lv_hex(LV_MG_BCOL[id < 0 || id > 3 ? 1 : id]);
    const uint16_t fill = lit ? lv_dim(C, 3, 8) : lv_hex(0x000000);
    lv_mg_buf_fill(x0, y0, x1, y1, fill);
    lv_mg_buf_frame(x0, y0, x1, y1, C);
    if (flash) {
        const uint16_t h = lv_hi(C);
        lv_mg_buf_frame(x0, y0, x1, y1, h);
    }
    if (!lab) return;
    const int lw = (int)strlen(lab) * 4 - 1, cx = (x0 + x1 - lw) / 2, cy = (y0 + y1 - 4) / 2;
    const uint16_t ink = lit ? lv_hex(0xffffff) : C;
    for (int i = 0; lab[i]; ++i) lv_mg_pchar35(cx + i * 4, cy, lab[i], ink);
}
/* C: home-board chip frames (drawBotChipK geometry + e_gold/e_silver/hb_gib/cb_face), scaled k16=6 so
 * a portrait chip (84x120 @ k16=16) fits the locked typist rects (32x45 in 34x46). Palette RGB is the
 * documented / sampled home-board metal (edge.inc comments + variant O 1x). Blink is held off in the stills. */
static int lv_mg_mb_S(int v, int k16) { const int r = (v * k16 + 8) / 16; return r < 1 ? 1 : r; }
static uint16_t lv_mg_pal(int idx)
{
    /* exact RGB for the metal ramps used by e_gold_face / e_silver_face / silk / pins (documented in edge.inc). */
    switch (idx) {
    case 41:  return lv_rgb(41, 56, 66);
    case 73:  return lv_rgb(70, 73, 78);
    case 104: return lv_rgb(144, 106, 43);
    case 108: return lv_rgb(100, 73, 30);
    case 110: return lv_rgb(107, 121, 132);
    case 140: return lv_rgb(158, 121, 0);
    case 146: return lv_rgb(140, 154, 165);
    case 177: return lv_rgb(182, 146, 85);
    case 178: return lv_rgb(105, 119, 131);
    case 186: return lv_rgb(198, 207, 214);
    case 213: return lv_rgb(196, 144, 58);
    case 223: return lv_rgb(231, 239, 247);
    case 249: return lv_rgb(188, 155, 95);
    case 250: return lv_rgb(233, 220, 170);
    case 255: return lv_rgb(255, 255, 255);
    default:  return lv_rgb(105, 119, 131);
    }
}
/* pix into typist buf (panel) or a banner band. Clip to the typist inner well when B is null. */
static void lv_mg_cbf(LvBand *B, int x, int y, int w, int h, uint16_t c)
{
    for (int yy = y; yy < y + h; ++yy) for (int xx = x; xx < x + w; ++xx) {
        if (B) { b_pix(*B, xx, yy, c); continue; }
        const int bx = xx - LV_CB_PX0, by = yy - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
}
/* e_gold_face (botcorps_cyd_edge.inc) — geometry verbatim, RGB via lv_mg_pal. */
static void lv_mg_gold_face(LvBand *B, int x, int y, int s)
{
    const int RIM = 108, BRZ = 104, LO = 140, BASE = 177, BRT = 213, SHN = 249, PALE = 250;
    const int bw = s >= 12 ? 2 : 1, sh0 = (s * 70) / 100, shw = s / 6 > 2 ? s / 6 : 2;
    for (int r = 0; r < s; ++r) for (int i = 0; i < s; ++i) {
        const int d = i + r; uint8_t c;
        if (d < (s * 45) / 100) c = BRT;
        else if (d >= sh0 && d < sh0 + shw) c = (d == sh0 + shw / 2) ? PALE : SHN;
        else if (d >= (s * 165) / 100) c = BRZ;
        else if (d >= (s * 135) / 100) c = LO;
        else c = BASE;
        lv_mg_cbf(B, x + i, y + r, 1, 1, lv_mg_pal(c));
    }
    for (int k = 0; k < bw; ++k) {
        const uint16_t lit = lv_mg_pal(k == 0 ? PALE : BRT), dk = lv_mg_pal(k == 0 ? RIM : BRZ);
        lv_mg_cbf(B, x + k, y + k, s - 2 * k, 1, lit);
        lv_mg_cbf(B, x + k, y + k, 1, s - 2 * k, lit);
        lv_mg_cbf(B, x + k, y + s - 1 - k, s - 2 * k, 1, dk);
        lv_mg_cbf(B, x + s - 1 - k, y + k, 1, s - 2 * k, dk);
    }
    const int gx = x + s / 5, gy = y + s / 5, gw = s / 4 > 2 ? s / 4 : 2;
    lv_mg_cbf(B, gx, gy, gw, 1, lv_mg_pal(PALE));
    lv_mg_cbf(B, gx, gy, 1, gw / 2 > 1 ? gw / 2 : 1, lv_mg_pal(PALE));
}
/* e_silver_face (edge.inc) without the >_ prompt (too tight at k16=6); eyes only, blink held off. */
static void lv_mg_silver_face(LvBand *B, int x, int y, int s)
{
    const int RIM = 41, LO = 110, MID = 146, BASE = 186, HI = 223, GL = 255;
    const int bw = s >= 12 ? 2 : 1, sh0 = (s * 70) / 100, shw = s / 6 > 2 ? s / 6 : 2;
    for (int r = 0; r < s; ++r) for (int i = 0; i < s; ++i) {
        const int d = i + r; uint8_t c;
        if (d < (s * 45) / 100) c = HI;
        else if (d >= sh0 && d < sh0 + shw) c = HI;
        else if (d >= (s * 165) / 100) c = LO;
        else if (d >= (s * 135) / 100) c = MID;
        else c = BASE;
        lv_mg_cbf(B, x + i, y + r, 1, 1, lv_mg_pal(c));
    }
    for (int k = 0; k < bw; ++k) {
        const uint16_t lit = lv_mg_pal(k == 0 ? GL : HI), dk = lv_mg_pal(k == 0 ? RIM : LO);
        lv_mg_cbf(B, x + k, y + k, s - 2 * k, 1, lit);
        lv_mg_cbf(B, x + k, y + k, 1, s - 2 * k, lit);
        lv_mg_cbf(B, x + k, y + s - 1 - k, s - 2 * k, 1, dk);
        lv_mg_cbf(B, x + s - 1 - k, y + k, 1, s - 2 * k, dk);
    }
    if (s >= 12) lv_mg_cbf(B, x + bw + 1, y + bw, s / 4, 1, lv_mg_pal(GL));
}
/* hb_gib_face (hubbot.inc) + variant O cream tone swap (T_ANCH -> G_TONE, LOCK.md / tap_faceglow_O.py). */
static uint16_t lv_mg_cream(uint16_t c)
{
    /* map silver/ivory midtones onto the locked GIBSON cream ramp */
    const int r = (c >> 11) << 3, g = ((c >> 5) & 63) << 2, b = (c & 31) << 3;
    const int luma = (r * 3 + g * 6 + b) / 10;
    const int cr = 240 + (luma * 15) / 255, cg = 233 + (luma * 21) / 255, cb = 217 + (luma * 33) / 255;
    const int lo_r = 120 + (cr - 120) * luma / 255, lo_g = 111 + (cg - 111) * luma / 255, lo_b = 98 + (cb - 98) * luma / 255;
    return lv_rgb((uint8_t)lo_r, (uint8_t)lo_g, (uint8_t)lo_b);
}
static void lv_mg_gib_face(LvBand *B, int cx, int cy, int s)
{
    const int x = cx - s / 2, y = cy - s / 2, lip = s >= 12 ? 2 : 1;
    const uint16_t ivory = lv_mg_cream(lv_rgb(240, 233, 217));
    const uint16_t wh = lv_rgb(255, 254, 250), chin = lv_rgb(176, 165, 147), steel = lv_rgb(139, 153, 165);
    lv_mg_cbf(B, x, y, s, s, ivory);
    lv_mg_cbf(B, x, y, s, lip, wh);
    lv_mg_cbf(B, x, y + s - lip, s, lip, chin);
    /* a cheap top-left cream ramp so the face is metallic, not a flat fill */
    for (int r = lip; r < s - lip; ++r) for (int i = lip; i < s - lip; ++i) {
        const int d = i + r;
        uint16_t c = ivory;
        if (d < (s * 45) / 100) c = lv_rgb(252, 248, 238);
        else if (d >= (s * 135) / 100) c = lv_rgb(208, 197, 178);
        lv_mg_cbf(B, x + i, y + r, 1, 1, c);
    }
    const int ew = s / 5 > 2 ? s / 5 : 2, gap = s / 4 > ew ? s / 4 : ew;
    const int eyc0 = y + (s * 22) / 100, eyc = eyc0 > y + lip + 1 ? eyc0 : y + lip + 1;
    const int lx = x + gap, rx = x + s - gap - ew;
    lv_mg_cbf(B, lx, eyc, ew, ew, steel);
    lv_mg_cbf(B, rx, eyc, ew, ew, steel);
    const int pad = s >= 24 ? 2 : 1, lw = ew + pad, l0 = lx - pad, r0 = rx, tl = s >= 24 ? 3 : 1;
    const int lh = ew * 3 / 4 + pad > 2 ? ew * 3 / 4 + pad : 2, ly = eyc + (ew - lh) / 2;
    const int rl = l0 - tl >= x ? l0 - tl : x, rr = r0 + lw + tl <= x + s ? r0 + lw + tl : x + s;
    lv_mg_cbf(B, rl, ly - 1, rr - rl, 1, 0);
    lv_mg_cbf(B, l0, ly, lw, lh, 0);
    lv_mg_cbf(B, r0, ly, lw, lh, 0);
}
/* cb_face (ctlbot.inc) in the live theme accent — CONTROL chip. */
static void lv_mg_ctrl_face(LvBand *B, int cx, int cy, int s)
{
    const uint32_t T = lv_theme_at(lv_theme, cx, cy);
    const uint16_t col = lv_hex(T), hi = lv_hex(lv_mix3(T, 0xffffff, 45, 100)), lo = lv_hex(lv_mix3(T, 0x000000, 45, 100));
    const int x = cx - s / 2, y = cy - s / 2, lip = s >= 12 ? 2 : 1;
    lv_mg_cbf(B, x, y, s, s, col);
    lv_mg_cbf(B, x, y, s, lip, hi);
    lv_mg_cbf(B, x, y + s - lip, s, lip, lo);
    const int c = s / 5 > 2 ? s / 5 : 2, m = (s - 3 * c) / 2;
    lv_mg_cbf(B, x + m, y + c, c, c, 0);
    lv_mg_cbf(B, x + m + 2 * c, y + c, c, c, 0);
}
static void lv_mg_eyes_black(LvBand *B, int x, int y, int s)
{
    const int c = s / 5 > 2 ? s / 5 : 2, m = (s - 3 * c) / 2;
    lv_mg_cbf(B, x + m, y + c, c, c, 0);
    lv_mg_cbf(B, x + m + 2 * c, y + c, c, c, 0);
}
/* drawBotChipK body (ctlbot.inc) at k16, portrait, named lab, face kind 0 gold / 1 silver / 2 gib / 3 ctrl. */
static void lv_mg_home_chip(LvBand *B, int mx, int my, int k16, const char *lab, int kind, int lit)
{
    const int mw = lv_mg_mb_S(84, k16), mh = lv_mg_mb_S(120, k16);
    auto MS = [&](int v) { return lv_mg_mb_S(v, k16); };
    const uint16_t gold = lv_mg_pal(177), goldd = lv_mg_pal(104), body = lv_rgb(24, 24, 24), silk = lv_mg_pal(178);
    const uint16_t silk_a = lv_mg_pal(178), silk_b = lv_mg_pal(110), silk_c = lv_mg_pal(73), bevel = lv_mg_pal(186);
    const uint16_t pin = lv_rgb(160, 160, 168), steel = lv_rgb(139, 153, 165);
    lv_mg_cbf(B, mx, my, mw, mh, body);
    const int pstep = MS(6) < 3 ? 3 : MS(6);
    for (int y = my + MS(22); y < my + mh - MS(4); y += pstep) {
        lv_mg_cbf(B, mx - MS(2), y, MS(4), MS(3), gold); lv_mg_cbf(B, mx - MS(2), y, 1, MS(3), goldd);
        lv_mg_cbf(B, mx + mw - MS(2), y, MS(4), MS(3), gold); lv_mg_cbf(B, mx + mw - MS(2) + MS(4) - 1, y, 1, MS(3), goldd);
    }
    for (int x = mx + MS(7); x < mx + mw - MS(6); x += pstep) lv_mg_cbf(B, x, my + mh - MS(2), MS(3), MS(4), gold);
    {   /* power-bar header meanders — verbatim drawBotChipK */
        const int leg = MS(3) < 2 ? 2 : MS(3), cap = leg + 1, per = cap + leg, hh = MS(11), hy = my + MS(3);
        const int span = mw - MS(8), n = (span - MS(4)) / per, used = n * per - (per - cap);
        int ax = mx + (mw - used) / 2;
        for (int i = 0; i < n; ++i) {
            lv_mg_cbf(B, ax, hy, 1, hh, gold); lv_mg_cbf(B, ax, hy, cap, 1, gold);
            lv_mg_cbf(B, ax + leg, hy, 1, hh, gold); lv_mg_cbf(B, ax + leg, hy + hh - 1, cap, 1, gold);
            ax += per;
        }
    }
    const int sx = mx + MS(3), sy = my + MS(18), sw = mw - 2 * MS(3), sh = mh - MS(22);
    for (int r = 0; r < sh; ++r) {
        int a = sw / 3 - r / 3, b = sw + sw / 3 - r / 3;
        if (a < 0) a = 0; if (b < 0) b = 0; if (b > sw) b = sw;
        lv_mg_cbf(B, sx, sy + r, a, 1, silk_a);
        lv_mg_cbf(B, sx + a, sy + r, b - a, 1, silk_b);
        lv_mg_cbf(B, sx + b, sy + r, sw - b, 1, silk_c);
    }
    lv_mg_cbf(B, sx, sy, sw, 1, bevel);
    lv_mg_cbf(B, sx, sy, 1, sh, bevel);
    /* die geometry, compact: face sits in the upper silk, label at the bottom of the silk */
    int d = sw - MS(18); if (d < 6) d = 6;
    const int pad = MS(3) < 2 ? 2 : MS(3), gap = 2, nh = 5;
    const int silk_top = MS(18), silk_bot = mh - MS(4);
    int block = nh;
    int dmax = silk_bot - pad - block - gap - (silk_top + MS(3));
    if (d > dmax && dmax >= 6) d = dmax;
    const int dcx = MS(3) + sw / 2, dcy = silk_top + d / 2 + MS(3);
    const int cx = mx + dcx, cy = my + dcy, D = d, fs = D - MS(12) >= 6 ? D - MS(12) : (D > 4 ? D - 2 : D);
    const int tk = MS(2);
    for (int k = 0; k < 5; ++k) {
        const int i = (D - 4 * (D / 6) - 1) / 2 + (D / 6) * k;
        lv_mg_cbf(B, cx - D / 2 - tk, cy - D / 2 + i, tk, 1, pin);
        lv_mg_cbf(B, cx + D / 2, cy - D / 2 + i, tk, 1, pin);
        lv_mg_cbf(B, cx - D / 2 + i, cy - D / 2 - tk, 1, tk, pin);
        lv_mg_cbf(B, cx - D / 2 + i, cy + D / 2, 1, tk, pin);
    }
    lv_mg_cbf(B, cx - D / 2, cy - D / 2, D, D, 0);
    lv_mg_cbf(B, cx - D / 2, cy - D / 2, D, 1, steel);
    lv_mg_cbf(B, cx - D / 2, cy + D / 2 - 1, D, 1, steel);
    lv_mg_cbf(B, cx - D / 2, cy - D / 2, 1, D, steel);
    lv_mg_cbf(B, cx + D / 2 - 1, cy - D / 2, 1, D, steel);
    const int fx = cx - fs / 2, fy = cy - fs / 2;
    if (kind == 0) { lv_mg_gold_face(B, fx, fy, fs); lv_mg_eyes_black(B, fx, fy, fs); }
    else if (kind == 1) { lv_mg_silver_face(B, fx, fy, fs); lv_mg_eyes_black(B, fx, fy, fs); }
    else if (kind == 2) lv_mg_gib_face(B, cx, cy, fs);
    else lv_mg_ctrl_face(B, cx, cy, fs);
    if (lab) {
        const int lw = (int)strlen(lab) * 4 - 1;
        const int ty = my + silk_bot - pad - nh;
        const int tx = mx + (mw - lw) / 2;
        const uint16_t ink = lv_rgb(16, 18, 24);
        for (int i = 0; lab[i]; ++i) {
            if (B) b_text35(*B, tx + i * 4, ty, (char[2]){ lab[i], 0 }, ink);
            else lv_mg_pchar35(tx + i * 4, ty, lab[i], ink);
        }
    }
    if (lit) {   /* held selection ring (locked code flashes 200 ms; the still holds it so the pick is visible) */
        const uint16_t acc = lv_hex(lv_theme_at(lv_theme, mx, my)), wh = lv_rgb(255, 255, 255);
        const int o = k16 >= 16 ? 4 : 3;
        if (B) { b_frame(*B, mx - o, my - o, mw + 2 * o, mh + 2 * o, wh); b_frame(*B, mx - o + 1, my - o + 1, mw + 2 * o - 2, mh + 2 * o - 2, acc); }
        else { lv_mg_buf_frame(mx - o, my - o, mx + mw + o - 1, my + mh + o - 1, wh); lv_mg_buf_frame(mx - o + 1, my - o + 1, mx + mw + o - 2, my + mh + o - 2, acc); }
    }
    (void)silk;
}

static void lv_mg_scoreboard(LvBand &B, int x0, int y0, int x1, int y1, uint16_t ink, uint16_t sh, int crt, int ty = 5)
{
    const char *msg = lv_mg_line();
    const int sc = 2, gw = 6 * sc, gh = 8 * sc;
    const int w = (int)strlen(msg) * gw;
    const int tx = x0 + ((x1 - x0 + 1) - w) / 2;
    uint32_t dt = (uint32_t)(lv_now - lv_mg_mat_t0);
    if (lv_mg_mat_t0 == 0) dt = LV_MG_MAT_MS;
    const int mat = (dt < (uint32_t)LV_MG_MAT_MS);
    const int scan = mat ? (int)(dt * (gh + 2) / LV_MG_MAT_MS) : gh + 2;
    const int grid_on = mat && dt < (uint32_t)(LV_MG_MAT_MS * 3 / 4);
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
    auto plot = [&](int x, int y, uint16_t c) {
        const int ly = y - ty;
        if (ly > scan) return;
        if (grid_on && ((x + y) & 1) && ly + 2 >= scan) return;
        uint16_t g = c;
        if (crt && (y & 1)) g = lv_dim(g, 7, 8);   /* termlist CRT odd-scanline */
        b_pix(B, x + 1, y + 1, sh);
        b_pix(B, x, y, g);
    };
    for (int i = 0; msg[i]; ++i) {
        int ch = (unsigned char)msg[i]; if (ch < 0x20 || ch > 0x7e) ch = '?';
        const uint8_t *g = LV_GLCD + (ch - 0x20) * 5;
        const int gx = tx + i * gw;
        for (int cx = 0; cx < 5; ++cx) for (int cy = 0; cy < 8; ++cy) if (g[cx] >> cy & 1)
            for (int dy = 0; dy < sc; ++dy) for (int dx = 0; dx < sc; ++dx)
                plot(gx + cx * sc + dx, ty + cy * sc + dy, ink);
    }
}

/* D/E Tamagotchi banner: same LV_R_TICK strip. Phrase pops in, slides across, exits.
 * Icon and heart accents from P1 1996 layout (food/light/play/medicine; 4 hunger hearts;
 * discipline bar). House 5x7 / 3x5 only, LCD-dot treatment. */
#define LV_MG_DE_PER  2100u
#define LV_MG_DE_AP0  120u
#define LV_MG_DE_AP1  240u
#define LV_MG_DE_HOLD 1000u
#define LV_MG_DE_GONE 1900u
static void lv_mg_de_phase(int exit_dist, int *show, int *dim, int *ox)
{
    /* exit_dist = pixels the left edge must travel to leave the well, so the slide fills GONE-HOLD. */
    const uint32_t t0 = lv_mg_t0 ? lv_mg_t0 : lv_now;
    const uint32_t ph = (uint32_t)(lv_now - t0) % LV_MG_DE_PER;
    *show = 1; *dim = 0; *ox = 0;
    if (ph < LV_MG_DE_AP0) { *show = 0; return; }
    if (ph < LV_MG_DE_AP1) { *dim = 1; return; }
    if (ph < LV_MG_DE_HOLD) return;
    if (ph < LV_MG_DE_GONE) {
        const int travel = exit_dist < 1 ? 1 : exit_dist;
        *ox = (int)(ph - LV_MG_DE_HOLD) * travel / (int)(LV_MG_DE_GONE - LV_MG_DE_HOLD);
        return;
    }
    *show = 0;
}
static void lv_mg_lcd_pix(LvBand &B, int x, int y, uint16_t c, int cx0, int cy0, int cx1, int cy1)
{
    if (x < cx0 || x > cx1 || y < cy0 || y > cy1) return;
    b_pix(B, x, y, c);
}
/* House 5x7 at `sc`, each on-pixel is an sc x sc LCD cell. Clipped to the LCD well. */
static void lv_mg_lcd_text(LvBand &B, const char *msg, int tx, int ty, uint16_t ink, int sc,
                           int cx0, int cy0, int cx1, int cy1)
{
    if (!msg) return;
    const int gw = 6 * sc;
    for (int i = 0; msg[i]; ++i) {
        int ch = (unsigned char)msg[i]; if (ch < 0x20 || ch > 0x7e) ch = '?';
        const uint8_t *g = LV_GLCD + (ch - 0x20) * 5;
        const int gx = tx + i * gw;
        for (int cx = 0; cx < 5; ++cx) for (int cy = 0; cy < 7; ++cy) if (g[cx] >> cy & 1)
            for (int dy = 0; dy < sc; ++dy) for (int dx = 0; dx < sc; ++dx) {
                /* leave the far corner of each 2x2 cell a touch dimmer: LCD-segment bevel */
                uint16_t p = ink;
                if (sc >= 2 && dx == sc - 1 && dy == sc - 1) p = lv_dim(ink, 6, 8);
                lv_mg_lcd_pix(B, gx + cx * sc + dx, ty + cy * sc + dy, p, cx0, cy0, cx1, cy1);
            }
    }
}
static void lv_mg_icon7(LvBand &B, int x, int y, const uint8_t *rows, uint16_t c)
{
    for (int r = 0; r < 7; ++r) for (int b = 0; b < 7; ++b)
        if (rows[r] & (1 << (6 - b))) b_pix(B, x + b, y + r, c);
}
static void lv_mg_heart5(LvBand &B, int x, int y, int fill, uint16_t c)
{
    /* P1 Hungry / Happy meter hearts: filled vs empty outline, 5x5 LCD dots */
    static const uint8_t F[5] = { 0x0A, 0x1F, 0x1F, 0x0E, 0x04 };
    static const uint8_t E[5] = { 0x0A, 0x15, 0x11, 0x0A, 0x04 };
    const uint8_t *g = fill ? F : E;
    for (int r = 0; r < 5; ++r) for (int b = 0; b < 5; ++b)
        if (g[r] & (1 << (4 - b))) b_pix(B, x + b, y + r, c);
}
static void lv_mg_face5(LvBand &B, int x, int y, int happy, uint16_t c)
{
    /* P1 Attention pair (happy / sad), 5x5 */
    static const uint8_t H[5] = { 0x0A, 0x00, 0x11, 0x0A, 0x04 };
    static const uint8_t S[5] = { 0x0A, 0x00, 0x04, 0x0A, 0x11 };
    const uint8_t *g = happy ? H : S;
    for (int r = 0; r < 5; ++r) for (int b = 0; b < 5; ++b)
        if (g[r] & (1 << (4 - b))) b_pix(B, x + b, y + r, c);
}
/* P1 1996 top icon row, L→R: Food (fork+knife), Light (bulb), Play (bat+ball), Medicine (syringe).
 * Bitmaps reduced from the official-style P1 faceplate (cctp506m tama-sm / architecture diagram). */
static const uint8_t LV_MG_IC_FOOD[7] = { 0x54, 0x54, 0x54, 0x5C, 0x50, 0x50, 0x60 };
static const uint8_t LV_MG_IC_LITE[7] = { 0x14, 0x2A, 0x1C, 0x22, 0x22, 0x1C, 0x08 };
static const uint8_t LV_MG_IC_PLAY[7] = { 0x02, 0x05, 0x09, 0x10, 0x20, 0x40, 0x03 };
static const uint8_t LV_MG_IC_MEDS[7] = { 0x68, 0x30, 0x1A, 0x0C, 0x06, 0x03, 0x01 };
static int lv_mg_hearts_n(void)
{
    /* P1 Hungry meter is 4 hearts in 25% steps. FED UP (86) reads full; NEED SCAN (12) reads one. */
    if (lv_mg_hun >= 75) return 4;
    if (lv_mg_hun >= 50) return 3;
    if (lv_mg_hun >= 25) return 2;
    if (lv_mg_hun >= 1)  return 1;
    return 0;
}
static void lv_mg_banner_de(LvBand &B, int x0, int y0, int x1, int y1, int which)
{
    /* which 5 = D (P1 icon-row + warm LCD well), 6 = E (meter hearts + cooler LCD well). */
    const uint16_t acc = lv_hex(lv_theme_at(lv_theme, 8, 8));
    const uint16_t ink_t = lv_hex(lv_cb_g_ink);
    const uint32_t bg32 = lv_cb_g_bg, acc32 = lv_theme_at(lv_theme, 8, 8);
    if (which == 5) {
        /* D: P1 yellow icon-row (light theme tint) over a warm olive LCD well, gold eggshell frame.
         * lv_mix3(a,b,n,d) lerps toward b, so keep the Tamagotchi LCD colors as the target. */
        const uint16_t row = lv_hex(lv_mix3(acc32, 0xE8D85A, 88, 100));
        const uint16_t well_a = lv_hex(lv_mix3(bg32, 0xD0DCA8, 90, 100));
        const uint16_t well_b = lv_hex(lv_mix3(bg32, 0xC0D090, 90, 100));
        const uint16_t ink = lv_hex(lv_mix3(lv_cb_g_ink, 0x2A2C18, 92, 100));
        const uint16_t gold = lv_hex(lv_mix3(acc32, 0xD4C070, 80, 100));
        const uint16_t idim = lv_hex(lv_mix3(acc32, 0x2A2C18, 88, 100));
        const uint16_t isel = lv_hex(lv_mix3(acc32, 0x14140C, 92, 100));
        b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, row);
        const int ly0 = y0 + 8, ly1 = y1 - 1;
        /* faint P1-style checker in the LCD well (printed card showing through) */
        for (int y = ly0; y <= ly1; ++y) for (int x = x0 + 1; x < x1; ++x) {
            const int chk = ((x / 4) + (y / 4)) & 1;
            b_pix(B, x, y, chk ? well_a : well_b);
        }
        for (int x = x0; x <= x1; ++x) { b_pix(B, x, y0, gold); b_pix(B, x, y1, gold); b_pix(B, x, ly0, gold); }
        for (int y = y0; y <= y1; ++y) { b_pix(B, x0, y, gold); b_pix(B, x1, y, gold); }
        /* recessed LCD lip */
        if (ly0 + 1 <= ly1) for (int x = x0 + 1; x < x1; ++x) b_pix(B, x, ly0 + 1, lv_dim(well_b, 6, 8));
        const uint8_t *ics[4] = { LV_MG_IC_FOOD, LV_MG_IC_LITE, LV_MG_IC_PLAY, LV_MG_IC_MEDS };
        const int iy = y0;
        int ix = x0 + 18;
        for (int i = 0; i < 4; ++i, ix += 36) {
            /* FED UP highlights Food, the first P1 care icon, like the original cursor invert */
            const int sel = (i == 0 && lv_mg_view == LV_MG_FED);
            if (sel) {
                for (int yy = 0; yy < 7; ++yy) for (int xx = -1; xx < 8; ++xx)
                    b_pix(B, ix + xx, iy + yy, isel);
                lv_mg_icon7(B, ix, iy, ics[i], row);
            } else {
                lv_mg_icon7(B, ix, iy, ics[i], idim);
            }
        }
        /* Attention pair, far right of the icon row: happy lit when FED UP (not calling) */
        const uint16_t fc = (lv_mg_view == LV_MG_FED) ? isel : idim;
        const uint16_t fcd = idim;
        lv_mg_face5(B, x1 - 48, y0 + 1, 1, fc);
        lv_mg_face5(B, x1 - 41, y0 + 1, 0, fcd);
        b_text35(B, x0 + 3, y0 + 1, "D", idim);
#if LV_MG_SAMPLE
        b_text35(B, x1 - 30, y0 + 1, "EX.DATA", idim);
#endif
        const char *msg = lv_mg_line();
        const int sc = 2, gw = 6 * sc, tw = (int)strlen(msg) * gw, th = 7 * sc;
        const int cx0 = x0 + 2, cy0 = ly0 + 2, cx1 = x1 - 2, cy1 = y1 - 1;
        const int tx0 = x0 + ((x1 - x0 + 1) - tw) / 2;
        const int ty = cy0 + ((cy1 - cy0 + 1) - th) / 2;
        int show, dim, ox;
        lv_mg_de_phase(cx1 - tx0 + 2, &show, &dim, &ox);
        if (show) {
            uint16_t c = dim ? lv_dim(ink, 4, 8) : ink;
            lv_mg_lcd_text(B, msg, tx0 + ox, ty, c, sc, cx0, cy0, cx1, cy1);
        }
        (void)ink_t; (void)acc;
        return;
    }
    /* E: cooler monochrome LCD well, Hungry 4-hearts + discipline bar accents, same pop-slide-exit. */
    /* cooler grey-green LCD (no printed yellow card). mix toward the LCD colors. */
    const uint16_t well = lv_hex(lv_mix3(bg32, 0xB8C4A8, 88, 100));
    const uint16_t well2 = lv_hex(lv_mix3(bg32, 0xA8B498, 88, 100));
    const uint16_t ink = lv_hex(lv_mix3(lv_cb_g_ink, 0x1C2218, 92, 100));
    const uint16_t fr = lv_hex(lv_mix3(acc32, 0x6A7460, 70, 100));
    const uint16_t dimc = lv_hex(lv_mix3(acc32, 0x5A6454, 70, 100));
    b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, well);
    /* faint LCD row grain, no printed checker — this is the meter screen itself */
    for (int y = y0 + 1; y < y1; ++y) if ((y & 1) == 0)
        for (int x = x0 + 1; x < x1; ++x) b_pix(B, x, y, well2);
    for (int x = x0; x <= x1; ++x) { b_pix(B, x, y0, fr); b_pix(B, x, y1, fr); }
    for (int y = y0; y <= y1; ++y) { b_pix(B, x0, y, fr); b_pix(B, x1, y, fr); }
    /* left: HUN + 4 hearts (P1 Hungry meter) */
    b_text35(B, x0 + 3, y0 + 3, "HUN", ink);
    const int hn = lv_mg_hearts_n();
    for (int i = 0; i < 4; ++i) lv_mg_heart5(B, x0 + 3 + i * 6, y0 + 10, i < hn, ink);
    /* right: DIS bar at 0/25/50/75/100 (lvl 1..3 maps to 25/50/75; FED mock is lvl 3 = 75) */
    b_text35(B, x1 - 46, y0 + 3, "DIS", ink);
    const int segs = (lv_mg_lvl <= 0) ? 0 : (lv_mg_lvl >= 4) ? 4 : lv_mg_lvl;
    const int bx = x1 - 46, by = y0 + 11;
    for (int i = 0; i < 4; ++i) {
        const uint16_t bc = (i < segs) ? ink : dimc;
        for (int yy = 0; yy < 3; ++yy) for (int xx = 0; xx < 6; ++xx)
            if (i < segs || xx == 0 || xx == 5 || yy == 0 || yy == 2)
                b_pix(B, bx + i * 8 + xx, by + yy, bc);
    }
    lv_mg_mark(&B, x0 + 3, y1 - 6, "E");
#if LV_MG_SAMPLE
    b_text35(B, x1 - 30, y1 - 6, "EX.DATA", dimc);
#endif
    const char *msg = lv_mg_line();
    const int sc = 2, gw = 6 * sc, tw = (int)strlen(msg) * gw, th = 7 * sc;
    /* appear centered in the banner (same as A/B/C); clip so hearts / DIS stay put as it slides */
    const int cx0 = x0 + 30, cy0 = y0 + 2, cx1w = x1 - 50, cy1 = y1 - 2;
    const int mid_w = cx1w - cx0 + 1;
    const int tx0 = x0 + ((x1 - x0 + 1) - tw) / 2;
    const int ty = cy0 + ((cy1 - cy0 + 1) - th) / 2;
    int show, dim, ox;
    lv_mg_de_phase(cx1w - tx0 + 2, &show, &dim, &ox);
    if (show) {
        uint16_t c = dim ? lv_dim(ink, 4, 8) : ink;
        lv_mg_lcd_text(B, msg, tx0 + ox, ty, c, sc, cx0, cy0, cx1w, cy1);
    }
}
static void lv_mg_banner_draw(LvBand &B)
{
    lv_mg_load();
    lv_tk_alert = false;
    lv_cb_tint_colors(lv_theme);
    const int x0 = LV_R_TICK.x0, y0 = LV_R_TICK.y0, x1 = LV_R_TICK.x1, y1 = LV_R_TICK.y1;
    const int ui = lv_mg_ui();
    const uint16_t bg = lv_hex(lv_cb_g_bg), ink0 = lv_hex(lv_cb_g_ink), sh = lv_hex(lv_cb_g_shadow);
    const uint16_t sa = lv_hex(lv_cb_g_stripe_a), acc = lv_hex(lv_theme_at(lv_theme, 8, 8));
    /* ui==4 (S, still home) never reaches here: lv_mg_banner_active() is false
     * so lv_scene_ticker paints the stock home banner. */
    if (ui == 1) {
        /* A: typist / termlist plate in the ticker rect (black well, accent frame, CRT glyphs) */
        b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, lv_rgb(0, 0, 0));
        for (int x = x0; x <= x1; ++x) { b_pix(B, x, y0, acc); b_pix(B, x, y1, acc); }
        for (int y = y0; y <= y1; ++y) { b_pix(B, x0, y, acc); b_pix(B, x1, y, acc); }
        if (y0 + 1 < y1) for (int x = x0 + 1; x < x1; ++x) {
            b_pix(B, x, y0 + 1, lv_mix(acc, lv_rgb(0, 0, 0), 3, 8));
            b_pix(B, x, y1 - 1, lv_mix(acc, lv_rgb(0, 0, 0), 3, 8));
        }
        lv_mg_scoreboard(B, x0, y0, x1, y1, lv_hex(LV_MG_GREEN), lv_hex(0x003A12), 1);
        lv_mg_mark(&B, x0 + 3, 9, "A");
#if LV_MG_SAMPLE
        b_text35(B, x1 - 30, 9, "EX.DATA", lv_hex(lv_mix3(0x00FF41, 0x000000, 50, 100)));
#endif
        return;
    }
    if (ui == 2) {
        /* B: GIBSON panel chrome — black well, 1 px accent frame (lv_rd_panel_buttons / radar panel) */
        b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, lv_rgb(0, 0, 0));
        for (int x = x0; x <= x1; ++x) { b_pix(B, x, y0, acc); b_pix(B, x, y1, acc); }
        for (int y = y0; y <= y1; ++y) { b_pix(B, x0, y, acc); b_pix(B, x1, y, acc); }
        lv_mg_scoreboard(B, x0, y0, x1, y1, ink0, sh, 0);
        lv_mg_mark(&B, x0 + 3, 9, "B");
#if LV_MG_SAMPLE
        b_text35(B, x1 - 30, 9, "EX.DATA", lv_hex(lv_mix3(lv_cb_g_ink, lv_cb_g_bg, 50, 100)));
#endif
        return;
    }
    /* F uses E's banner path verbatim (which==6), so the banner is 0 px vs E. */
    if (ui == 5 || ui == 6) { lv_mg_banner_de(B, x0, y0, x1, y1, ui); return; }
    if (ui == 7) { lv_mg_banner_de(B, x0, y0, x1, y1, 6); return; }
    /* C: home-board chip chrome in the ticker — dark body, gold meander header, silk well, scoreboard on the metal.
     * Meander is 4 px so the locked 5x7-x2 scoreboard (16 px at ty=8) clears it and the 23 px banner. */
    {
        const uint16_t body = lv_rgb(24, 24, 24), gold = lv_mg_pal(177), bevel = lv_mg_pal(186);
        const uint16_t silk_a = lv_mg_pal(178), silk_b = lv_mg_pal(110), silk_c = lv_mg_pal(73);
        b_fill(B, x0, y0, x1 - x0 + 1, y1 - y0 + 1, body);
        const int hy = y0 + 1, hh = 4, leg = 2, cap = 3, per = cap + leg;
        const int span = (x1 - x0 + 1) - 8, n = (span - 4) / per, used = n * per - (per - cap);
        int ax = x0 + ((x1 - x0 + 1) - used) / 2;
        for (int i = 0; i < n; ++i) {
            for (int yy = hy; yy < hy + hh; ++yy) { b_pix(B, ax, yy, gold); b_pix(B, ax + leg, yy, gold); }
            for (int xx = 0; xx < cap; ++xx) { b_pix(B, ax + xx, hy, gold); b_pix(B, ax + leg + xx, hy + hh - 1, gold); }
            ax += per;
        }
        const int sx = x0 + 2, sy = y0 + 6, sw = (x1 - x0 + 1) - 4, sh = y1 - sy;
        for (int r = 0; r < sh; ++r) {
            int a = sw / 3 - r / 3, b = sw + sw / 3 - r / 3;
            if (a < 0) a = 0; if (b < 0) b = 0; if (b > sw) b = sw;
            for (int x = 0; x < a; ++x) b_pix(B, sx + x, sy + r, silk_a);
            for (int x = a; x < b; ++x) b_pix(B, sx + x, sy + r, silk_b);
            for (int x = b; x < sw; ++x) b_pix(B, sx + x, sy + r, silk_c);
        }
        for (int x = sx; x < sx + sw; ++x) b_pix(B, x, sy, bevel);
        for (int y = sy; y < sy + sh; ++y) b_pix(B, sx, y, bevel);
        for (int x = x0; x <= x1; ++x) { b_pix(B, x, y0, gold); b_pix(B, x, y1, gold); }
        for (int y = y0; y <= y1; ++y) { b_pix(B, x0, y, gold); b_pix(B, x1, y, gold); }
        lv_mg_scoreboard(B, x0, y0, x1, y1, lv_rgb(16, 18, 24), lv_rgb(80, 84, 90), 0, 8);
        lv_mg_mark(&B, x0 + 4, 10, "C");
#if LV_MG_SAMPLE
        b_text35(B, x1 - 30, 10, "EX.DATA", lv_rgb(16, 18, 24));
#endif
        (void)bg; (void)sa;
        return;
    }
}
static void lv_mg_btn(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash, int id = 0)
{
    if (lv_mg_ui() == 2) { lv_mg_btn_gibson(x0, y0, x1, y1, lab, lit, flash, id); return; }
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
    const int ui = lv_mg_ui();
    if (ui == 4) {
        /* still home: terminal readout, no awake controls */
        char l1[28], l2[28], l3[28];
        snprintf(l1, sizeof l1, "> MOGOTCHIBOT");
        snprintf(l2, sizeof l2, "  HUN %d  HS %d", lv_mg_hun, lv_mg_hs);
        snprintf(l3, sizeof l3, "  L%d", lv_mg_lvl);
        lv_mg_termline(LV_C17_X, 226, l1, 1);
        lv_mg_termline(LV_C17_X, 236, l2, 0);
        lv_mg_termline(LV_C17_X, 246, l3, 0);
        lv_mg_termline(LV_C17_X, 256, "  TAP TO WAKE", 0);
#if LV_MG_SAMPLE
        const char *EX = "EX.DATA";
        for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 276, *p, C17_MID, C17_NONE, C17_NONE);
#endif
        return;
    }
    if (ui == 1 || ui == 7) {
        /* A (and F): terminal list of the four controls, selected row green with '>' (52b232e termlist) */
        char st[28];
        snprintf(st, sizeof st, "L%d HS%d", lv_mg_lvl, lv_mg_hs);
        for (int i = 0; st[i]; ++i) lv_c17_char(LV_C17_X + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
#if LV_MG_SAMPLE
        const char *EX = "EX.DATA";
        for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
#endif
        for (int i = 0; i < LV_MG_NCHIP; ++i) {
            const int sel = (lv_mg_chip == i);
            char line[20];
            snprintf(line, sizeof line, "%c %s", sel ? '>' : ' ', LV_MG_CLAB[i]);
            lv_mg_termline(LV_C17_X, 234 + i * 10, line, sel);
        }
        return;
    }
    char st[28];
    snprintf(st, sizeof st, "L%d HS%d", lv_mg_lvl, lv_mg_hs);
    st[16] = 0;
    for (int i = 0; st[i]; ++i) lv_c17_char(PX0 + 6 + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
#if LV_MG_SAMPLE
    const char *EX = "EX.DATA";
    for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
#endif
    if (ui == 3) {
        /* C: four home-board chips in the typist well (k16=6 -> 32x45), SCAN gold / STATS silver / HATCH cream / LOG accent */
        static const int KIND[4] = { 0, 1, 2, 3 };
        const int cw = lv_mg_mb_S(84, 6), ch = lv_mg_mb_S(120, 6);
        const int gap = 4, span = 4 * cw + 3 * gap;
        const int x0 = LV_CB_PX0 + (LV_CB_PW - span) / 2;
        const int y0 = 238;
        for (int i = 0; i < LV_MG_NCHIP; ++i) {
            const int lit = (lv_mg_chip == i);
            lv_mg_home_chip(nullptr, x0 + i * (cw + gap), y0, 6, LV_MG_CLAB[i], KIND[i], lit);
        }
        return;
    }
    for (int i = 0; i < LV_MG_NCHIP; ++i) {
        const int flash = (lv_mg_flash_id == i && (int32_t)(lv_mg_flash_t - lv_now) > 0);
        lv_mg_btn(LV_MG_TAB[i].x0, LV_MG_TAB[i].y0, LV_MG_TAB[i].x1, LV_MG_TAB[i].y1, LV_MG_CLAB[i], lv_mg_chip == i, flash, i);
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
