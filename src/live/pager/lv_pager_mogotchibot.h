/* MOGOTCHIbot pager page (v1.2.33 firmware, Mobandy 2026-11-29 8:17 PM ET "Yes, build it"). LV_MOCK_MOGOTCHIBOT=1 in cyd_livescan.
 * The pet IS the locked home-board bot in its locked spot (blob 2 chip-plate, face window (65,88)-(174,197)).
 * Home page (still, mock S 20249e1/989b337): the stock home ticker banner (same as every other home page), the pet held still
 * at full brightness (no blink / breath / rain), terminal readout "> MOGOTCHIBOT / HUN HS / L / TAP TO WAKE".
 * Tap the pet (or its readout) = the awake screen (mock F 989b337): E's Tamagotchi LCD banner in the LV_R_TICK strip (HUN hearts,
 * DIS bar, the phrase pops in, slides across and exits, 2.1 s loop) + A's termlist controls (SCAN / STATS / HATCH / FEED, selected
 * row "> " in terminal green). RIGHT pin strip steps the selection (top half up, bottom half down, 280 ms guard, as RADARbot);
 * LEFT pin strip = Back to the still home. The mock-only A-E selector (SIM_MOG_UI) and the in-banner variant marks are gone. */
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
enum { LV_MG_SCAN = 0, LV_MG_STATS, LV_MG_HATCH, LV_MG_FEEDC, LV_MG_NCHIP };   /* FEEDC = FEED chip (LV_MG_FEED is the CAUGHT-HS view) */
static int lv_mg_view = LV_MG_FED, lv_mg_chip = -1, lv_mg_flash_id = -1;
static int lv_mg_hun = 86, lv_mg_hs = 14, lv_mg_lvl = 3, lv_mg_ready = 0, lv_mg_onpg = 0, lv_mg_tour = 0;
static uint32_t lv_mg_flash_t = 0, lv_mg_last_glow = 0xFFFFFFFFu, lv_mg_t0 = 0, lv_mg_mat_t0 = 0;
#define LV_MG_BREATH_MS 1800
#define LV_MG_MAT_MS    540   /* scan-grid materialize of the scoreboard line */
#define LV_MG_BLINK_PER 2400
#define LV_MG_BLINK_MS  120
static const char *const LV_MG_CLAB[LV_MG_NCHIP] = { "SCAN", "STATS", "HATCH", "FEED" };
/* v1.2.37 chips: 2 x 2 on the bottom plate, 70 x 28 each, drawn rect == tap rect (indexed SCAN, STATS, HATCH, FEED) */
static const LvRect LV_MG_CHIPR[LV_MG_NCHIP] = { {49, 226, 118, 253}, {124, 226, 193, 253}, {124, 258, 193, 285}, {49, 258, 118, 285} };
static bool lv_mg_awake = false;   /* v1.2.33: false = still home page, true = awake screen (tap the pet) */
#if !(LV_CYD27_LOGSUB && LV_CYD27_LOGSUB_B)
#error "MOGOTCHIbot sub-screen reuses LOGbot's chip + log window code (LV_CYD27_LOGSUB / LV_CYD27_LOGSUB_B)"
#endif
/* v1.2.37 (Mobandy 2026-12-02 "different buttons than the terminal menu" / "change it back to how log bot is"): the awake screen has its OWN chip buttons
 * (SCAN, STATS, LOG, HATCH), selected and opened like LOGbot's sub-screen: drawn rect == tap rect, a 160 ms press flash, the open chip stays lit.
 * lv_mg_pane = what the face window shows: 0 the pet, 1 STATS (the pet's real numbers). */
static int lv_mg_pane = 0;
static const char *lv_mg_note = nullptr; static uint32_t lv_mg_note_t = 0;   /* one-line banner note (HATCH while alive, FEED / SCAN results) */
static char lv_mg_notebuf[12];
#if !LV_MG_SAMPLE
static int lv_mg_food = 0;     /* v1.2.37-feed: APs collected by SCAN (any Wi-Fi scan), not yet eaten */
static int lv_mg_found = -1;   /* last finished SCAN's AP count, for "n FOOD" / "NO APS"; -1 none */
static int lv_mg_scan_idle = 0;  /* frames of job-idle with no new APs before we say NO APS */
#endif
#if !LV_MG_SAMPLE
/* Device path only: the SAMPLE=1 mock stills stay on one state line (FED UP). On the board the same
 * 2.1 s pop-slide-exit would otherwise loop "FED UP" until hunger drops below 30 (3 min) or a scan
 * is selected, which reads as a blink. Cycle HUN xx after FED UP, and show ATE n / NO APS after SCAN. */
static int lv_mg_say = 0, lv_mg_meal = -1, lv_mg_scan_wait = 0;
static uint32_t lv_mg_say_cyc = 0;
#endif
static inline bool lv_mg_active(void) { return lv_mg_awake && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_MOGOTCHI; }
/* Hungry at the existing threshold (hun < 30), not dead. "FEEDING TIME" if the bowl has food, else "FEED ME".
 * Used by the stock ticker on every non-locked screen; cleared once FEED brings hunger back to 30+. */
static const char *lv_mg_feed_tk_line(void)
{
    if (!lv_mg_ready) return nullptr;
    if (lv_mg_view == LV_MG_DEAD || lv_mg_hun >= 30) return nullptr;
    if (lv_scr == LV_SC_CAL) return nullptr;   /* locked CALbot never paints this ticker */
#if !LV_MG_SAMPLE
    return lv_mg_food > 0 ? "FEEDING TIME" : "FEED ME";
#else
    return "FEED ME";
#endif
}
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
    if (lv_mg_note && (int32_t)(lv_now - lv_mg_note_t) < 2500) return lv_mg_note;
    /* Short scoreboard phrases (5x7-x2 / E LCD 5x7-x2, 12 px/char; 11 glyphs = 132 px, fits the well). */
#if !LV_MG_SAMPLE
    if (lv_mg_meal > 0) {
        static char b[12];
        const int n = lv_mg_meal > 99 ? 99 : lv_mg_meal;
        snprintf(b, sizeof b, "ATE %d", n);
        return b;
    }
    if (lv_mg_found == 0) return "NO APS";
    if (lv_mg_found > 0) {
        static char b[12];
        snprintf(b, sizeof b, "%d FOOD", lv_mg_found > 99 ? 99 : lv_mg_found);
        return b;
    }
#endif
    if (lv_mg_view == LV_MG_HUNGRY)
#if !LV_MG_SAMPLE
        return lv_mg_food > 0 ? "FEED ME" : "NEED SCAN";
#else
        return "NEED SCAN";
#endif
    if (lv_mg_view == LV_MG_FEED)    return "CAUGHT HS";
    if (lv_mg_view == LV_MG_DEAD)    return "RE-HATCH ME";
#if !LV_MG_SAMPLE
    if (lv_mg_say & 1) {
        static char b[12];
        snprintf(b, sizeof b, "HUN %d", lv_mg_hun);
        return b;
    }
#endif
    return "FED UP";
}
#if !LV_MG_SAMPLE
/* Bug 1 fix (Mobandy v1.2.37 field: "keeps resetting to level one"): the pet's LEVEL is derived from lifetime
 * APs eaten (lv_mg_life_eaten / 25). Pre-v1.2.38 that counter lived in RAM only, so every reboot dropped it to 0
 * -> L1. Persist it in NVS "botcorps" key "mgxp" (same store/pattern as theme/rot/cal), restore it on boot. */
static void lv_mg_save_xp(void)
{
    if (lv_radio && lv_radio->kv_save) lv_radio->kv_save("mgxp", lv_mg_life_eaten);
}
#endif
static void lv_mg_load(void)
{
    if (lv_mg_ready) return;
    lv_mg_ready = 1;
#if !LV_MG_SAMPLE
    lv_mg_life_eaten = (lv_radio && lv_radio->kv_load) ? lv_radio->kv_load("mgxp", 0) : 0;   /* restore lifetime XP */
    lv_mg_lvl = 1 + (int)(lv_mg_life_eaten / 25u); if (lv_mg_lvl > 9) lv_mg_lvl = 9;          /* level from XP */
    lv_mg_hun = 60; lv_mg_hs = 0; lv_mg_chip = -1;   /* real: hunger/state still start fresh at power-on */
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
    lv_mg_mat_t0 = 0;              /* scoreboard already materialized in the stills */
#endif
}
#if !LV_MG_SAMPLE
/* real: drain hunger; SCAN (any Wi-Fi scan) collects APs into the food bowl; FEED eats them. Lazy: also catches up off the page. */
static void lv_mg_eat(int food)
{
    if (food <= 0) return;
    const int n = food > 25 ? 25 : food;   /* existing cap: at most +100 hunger from one meal */
    lv_mg_hun += n * LV_MG_FOOD_AP;
    if (lv_mg_hun > 100) lv_mg_hun = 100;
    lv_mg_life_eaten += (uint32_t)food;   /* XP uses the full AP count, as before */
    lv_mg_lvl = 1 + (int)(lv_mg_life_eaten / 25u); if (lv_mg_lvl > 9) lv_mg_lvl = 9;
    lv_mg_save_xp();   /* Bug 1: persist LEVEL/XP so it survives a reboot */
    lv_mg_meal = food > 99 ? 99 : food;
    lv_mg_view = lv_mg_hun < 30 ? LV_MG_HUNGRY : LV_MG_FED;
    lv_mg_mat_t0 = lv_now;
}
static void lv_mg_live(void)
{
    const int was_view = lv_mg_view, was_hun = lv_mg_hun, was_lvl = lv_mg_lvl, was_food = lv_mg_food, was_wait = lv_mg_scan_wait;
    const uint32_t incoming = lv_wifi_eaten - lv_mg_eaten_seen;
    lv_mg_eaten_seen = lv_wifi_eaten;
    if (incoming) {
        const int add = incoming > 1000u ? 1000 : (int)incoming;
        lv_mg_food += add; if (lv_mg_food > 9999) lv_mg_food = 9999;
        lv_mg_found = add > 99 ? 99 : add;
        snprintf(lv_mg_notebuf, sizeof lv_mg_notebuf, "%d FOOD", lv_mg_found);
        lv_mg_note = lv_mg_notebuf; lv_mg_note_t = lv_now;
        lv_mg_scan_wait = 0;
    } else if (lv_mg_scan_wait && lv_job == LV_J_NONE) {
        lv_mg_scan_idle++;
        if (lv_mg_scan_idle >= 3) { lv_mg_scan_wait = 0; lv_mg_found = 0; lv_mg_note = "NO APS"; lv_mg_note_t = lv_now; }
    } else lv_mg_scan_idle = 0;
    if (lv_mg_view != LV_MG_DEAD) {
        const uint32_t dt = (uint32_t)(lv_now - lv_mg_drain_t);
        if (dt >= LV_MG_DRAIN_MS) { const int k = (int)(dt / LV_MG_DRAIN_MS); lv_mg_drain_t += (uint32_t)k * LV_MG_DRAIN_MS; lv_mg_hun -= k; }
        if (lv_mg_hun <= 0) { lv_mg_hun = 0; lv_mg_view = LV_MG_DEAD; }
        else lv_mg_view = lv_mg_hun < 30 ? LV_MG_HUNGRY : LV_MG_FED;
    } else lv_mg_drain_t = lv_now;
    if (lv_mg_view != was_view) lv_mg_mat_t0 = lv_now;
    if (lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_MOGOTCHI &&
        (lv_mg_view != was_view || lv_mg_hun != was_hun || lv_mg_lvl != was_lvl || lv_mg_food != was_food || lv_mg_scan_wait != was_wait))
        lv_pg_dirty = true;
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
#if !LV_MG_SAMPLE
    /* Advance the device dialogue at each 2.1 s banner loop (same period as lv_mg_de_phase). */
    if (lv_mg_awake && lv_mg_t0) {
        const uint32_t cyc = (uint32_t)(lv_now - lv_mg_t0) / 2100u;
        if (cyc != lv_mg_say_cyc) {
            lv_mg_say_cyc = cyc;
            if (lv_mg_meal >= 0) lv_mg_meal = -1;
            else if (lv_mg_found >= 0) lv_mg_found = -1;
            else ++lv_mg_say;
        }
    }
#endif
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
     * The Tamagotchi banner belongs only on the awake screen after tap. */
    if (lv_scr != LV_SC_HOME || lv_pg_page != LV_PG_MOGOTCHI) return false;
    if (lv_mg_still()) return false;
    return true;
}
static int lv_mg_still(void) { return !lv_mg_awake; }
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
/* sub-screen face window (LOGbot's window look: near-black field, 1 px theme-ink rim). Returns true on the rim rows (nothing more to draw there). */
static bool lv_mg_win_frame(uint16_t *row, int y)
{
    const uint16_t fill = lv_rgb(3, 5, 9);
    for (int x = LV_PG_FX_X0; x <= LV_PG_FX_X0 + LV_PG_FX_S - 1; ++x) row[x] = fill;
    if (y == LV_PG_FX_Y0 || y == LV_PG_FX_Y1 || y == LV_PG_FX_Y0 + 1 || y == LV_PG_FX_Y1 - 1) {
        for (int x = LV_PG_FX_X0; x <= LV_PG_FX_X0 + LV_PG_FX_S - 1; ++x) row[x] = lv_lb_ink((y == LV_PG_FX_Y0 || y == LV_PG_FX_Y1) ? C17_T1 : C17_MID, x, y);
        return true;
    }
    row[LV_PG_FX_X0] = row[LV_PG_FX_X0 + LV_PG_FX_S - 1] = lv_lb_ink(C17_T1, LV_PG_FX_X0, y);
    row[LV_PG_FX_X0 + 1] = row[LV_PG_FX_X0 + LV_PG_FX_S - 2] = lv_lb_ink(C17_MID, LV_PG_FX_X0 + 1, y);
    return false;
}
/* STATS pane: only values the pet code already keeps (level, state, hunger, handshakes, APs eaten, APs to the next level). */
static void lv_mg_stats_row(uint16_t *row, int y)
{
    if (lv_mg_win_frame(row, y)) return;
    const int X0 = LV_PG_FX_X0, Y0 = LV_PG_FX_Y0, XL = X0 + 3, XH = X0 + LV_PG_FX_S - 4;
    lv_lb_gl_row(row, y, X0 + (LV_PG_FX_S - 8 * 6 + 1) / 2, Y0 + 7, "MOGOTCHI", C17_HOT, XL, XH);
    if (y == Y0 + 18) for (int x = X0 + 6; x < X0 + LV_PG_FX_S - 6; ++x) row[x] = lv_lb_ink(C17_T1, x, y);
    const char *st = lv_mg_view == LV_MG_DEAD ? "DEAD" : lv_mg_view == LV_MG_HUNGRY ? "HUNGRY" : lv_mg_view == LV_MG_FEED ? "CAUGHT" : "FED";
    const int to_next = lv_mg_lvl >= 9 ? -1 : 25 - (int)(lv_mg_life_eaten % 25u);
    char v[6][12];
    snprintf(v[0], 12, "L%d", lv_mg_lvl);
    snprintf(v[1], 12, "%s", st);
    snprintf(v[2], 12, "%d%%", lv_mg_hun);
    snprintf(v[3], 12, "%u APS", (unsigned)(lv_mg_life_eaten > 9999u ? 9999u : lv_mg_life_eaten));
    if (to_next < 0) snprintf(v[4], 12, "MAX"); else snprintf(v[4], 12, "%d APS", to_next);
    snprintf(v[5], 12, "%d", lv_mg_hs);
    static const char *const LAB[6] = { "LEVEL", "STATE", "HUNGER", "ATE", "NEXT LV", "HS" };
    for (int k = 0; k < 6; ++k) {
        const int gy = Y0 + 24 + k * 13 + (k >= 3 ? 8 : 0);
        lv_lb_gl_row(row, y, X0 + 7, gy, LAB[k], C17_MID, XL, XH);
        lv_lb_gl_row(row, y, X0 + 7 + 8 * 6, gy, v[k], C17_LEAD, XL, XH);
    }
    lv_mg_bar(row, y, X0 + 7, X0 + LV_PG_FX_S - 8, Y0 + 24 + 2 * 13 + 10, Y0 + 24 + 2 * 13 + 15, lv_mg_hun, lv_mg_ink(C17_HOT, X0 + 20, y), lv_rgb(28, 32, 36), lv_rgb(58, 64, 72));
}
static void lv_mg_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    lv_mg_load();
    if (lv_mg_awake && lv_mg_pane == 1) { if (y >= LV_PG_FX_Y0 && y <= LV_PG_FX_Y1) lv_mg_stats_row(row, y); return; }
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
static void lv_mg_heart5(LvBand &B, int x, int y, int fill, uint16_t c)
{
    /* P1 Hungry / Happy meter hearts: filled vs empty outline, 5x5 LCD dots */
    static const uint8_t F[5] = { 0x0A, 0x1F, 0x1F, 0x0E, 0x04 };
    static const uint8_t E[5] = { 0x0A, 0x15, 0x11, 0x0A, 0x04 };
    const uint8_t *g = fill ? F : E;
    for (int r = 0; r < 5; ++r) for (int b = 0; b < 5; ++b)
        if (g[r] & (1 << (4 - b))) b_pix(B, x + b, y + r, c);
}
static int lv_mg_hearts_n(void)
{
    /* P1 Hungry meter is 4 hearts in 25% steps. FED UP (86) reads full; NEED SCAN (12) reads one. */
    if (lv_mg_hun >= 75) return 4;
    if (lv_mg_hun >= 50) return 3;
    if (lv_mg_hun >= 25) return 2;
    if (lv_mg_hun >= 1)  return 1;
    return 0;
}
/* F awake banner = E Tamagotchi LCD banner, verbatim (989b337 which==6). The mock-only in-strip "E" mark is not drawn. */
static void lv_mg_banner_e(LvBand &B, int x0, int y0, int x1, int y1)
{
    const uint32_t bg32 = lv_cb_g_bg, acc32 = lv_theme_at(lv_theme, 8, 8);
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
#if LV_MG_SAMPLE
    b_text35(B, x1 - 30, y1 - 6, "EX.DATA", dimc);
#endif
    const char *msg = lv_mg_line();
    const int sc = 2, gw = 6 * sc, tw = (int)strlen(msg) * gw, th = 7 * sc;
    /* appear centered in the banner (same as A/B/C); clip so hearts / DIS stay put as it slides */
    const int cx0 = x0 + 30, cy0 = y0 + 2, cx1w = x1 - 50, cy1 = y1 - 2;
    const int mid_w = cx1w - cx0 + 1; (void)mid_w;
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
    /* still home never reaches here: lv_mg_banner_active() is false, so lv_scene_ticker paints the stock home banner. */
    lv_mg_banner_e(B, LV_R_TICK.x0, LV_R_TICK.y0, LV_R_TICK.x1, LV_R_TICK.y1);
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
    (void)PX0;
    if (!lv_mg_awake) {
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
    /* v1.2.37 awake: LOGbot-style chips (D-grey frame, black well, theme-ink label, open chip lit) on the same plate; the old terminal list is gone */
    for (int i = 0; i < LV_MG_NCHIP; ++i) {
        const LvRect &r = LV_MG_CHIPR[i];
        const bool scanning =
#if !LV_MG_SAMPLE
            i == LV_MG_SCAN && lv_mg_scan_wait && lv_mg_view != LV_MG_DEAD;
#else
            false;
#endif
        const bool lit = (i == LV_MG_STATS && lv_mg_pane == 1) || scanning || (i == LV_MG_HATCH && lv_mg_view == LV_MG_DEAD)
#if !LV_MG_SAMPLE
            || (i == LV_MG_FEEDC && lv_mg_food > 0 && lv_mg_view != LV_MG_DEAD)
#endif
            ;
        lv_lsb_btn(r.x0, r.y0, r.x1, r.y1, scanning ? "SCANNING" : LV_MG_CLAB[i], lit, lv_mg_flash_id == i && (int32_t)(lv_mg_flash_t - lv_now) > 0);
    }
}
static void lv_mg_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH) return;
    if (!lv_c17_bind(LV_PG_MOGOTCHI)) return;
    if (y == LV_CB_PY0) lv_mg_panel_render();
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
/* v1.2.33: tap the still pet (face or its readout panel) = wake him (awake screen F). Left pin strip = Back to the still
 * home (lv_back). Everything else on the awake screen goes through lv_mg_tap / lv_mg_step. */
static void lv_mg_wake(void)
{
    lv_mg_awake = true; lv_mg_pane = 0; lv_mg_note = nullptr; lv_mg_t0 = lv_now; lv_mg_mat_t0 = lv_now; lv_mg_flash_id = -1;
#if !LV_MG_SAMPLE
    lv_mg_say = 0; lv_mg_say_cyc = 0; lv_mg_meal = -1; lv_mg_found = -1; lv_mg_scan_wait = 0;   /* first cycle stays FED UP; the food bowl is kept */
#endif
    lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true;
}
static void lv_mg_sleep(void)
{
    lv_mg_awake = false; lv_mg_pane = 0; lv_mg_note = nullptr; lv_mg_flash_id = -1;
    lv_c17_invalidate(); lv_pg_dirty = true;
}
/* still-home wake bands only (v1.2.37: the awake screen no longer has rows): a tap on the readout panel (+ 8 px pad) wakes the pet */
static int lv_mg_row_at(int x, int y)
{
    if (x < LV_CB_PX0 || x >= LV_CB_PX0 + LV_CB_PW || y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH) return -1;
    if (y < 242) return 0;
    if (y < 252) return 1;
    if (y < 262) return 2;
    return 3;
}
/* Same bands, plus the usual 8 px tap pad outside the typist plate (draw rects untouched).
 * Pin-strip hits never get here: lv_pg_tap claims them first. */
static int lv_mg_row_at_pad(int x, int y)
{
    const int i = lv_mg_row_at(x, y);
    if (i >= 0) return i;
    const int x0 = LV_CB_PX0 - 8, x1 = LV_CB_PX0 + LV_CB_PW + 8;
    const int y0 = LV_CB_PY0 - 8, y1 = LV_CB_PY0 + LV_CB_PH + 8;
    if (x < x0 || x >= x1 || y < y0 || y >= y1) return -1;
    if (x < LV_CB_PX0) x = LV_CB_PX0; else if (x >= LV_CB_PX0 + LV_CB_PW) x = LV_CB_PX0 + LV_CB_PW - 1;
    if (y < LV_CB_PY0) y = LV_CB_PY0; else if (y >= LV_CB_PY0 + LV_CB_PH) y = LV_CB_PY0 + LV_CB_PH - 1;
    return lv_mg_row_at(x, y);
}
/* Bug 2/3 fix (Mobandy v1.2.37 field: control chips "hard to push", SCAN "goes off / won't scan unless you keep pushing"):
 * the four awake chips are small (69x27) and sit at the very bottom of the glass where resistive touch is loosest, and
 * the hit test was the exact drawn rect with no slack. A near-miss (or the 4-5 px gaps between chips) returned nothing,
 * so a clean single tap often did not register. Keep the DRAWN rects pixel-for-pixel; only grow the invisible hit zone:
 * a direct hit wins, otherwise snap to the nearest chip within 8 px of its edge (same 8 px reach the wake pad already uses,
 * and the slack LOGbot-style plates get in practice). The pin strips are claimed by lv_pg_tap before we get here. */
static int lv_mg_chip_at(int x, int y)
{
    int best = -1; long bestd = 0;
    for (int c = 0; c < LV_MG_NCHIP; ++c) {
        const LvRect &r = LV_MG_CHIPR[c];
        if (lv_in(r, x, y)) return c;                      /* direct hit on the drawn rect: exact as before */
        const int dx = x < r.x0 ? r.x0 - x : (x > r.x1 ? x - r.x1 : 0);
        const int dy = y < r.y0 ? r.y0 - y : (y > r.y1 ? y - r.y1 : 0);
        const long d = (long)dx * dx + (long)dy * dy;
        if (best < 0 || d < bestd) { best = c; bestd = d; }
    }
    return bestd <= 8 * 8 ? best : -1;                     /* within 8 px of the nearest chip edge */
}
static const char *lv_mg_tap(int x, int y)
{
    lv_mg_load();
    if (!lv_mg_awake) {
        if (lv_in(LV_CB_FACE, x, y) || lv_mg_row_at_pad(x, y) >= 0) { lv_mg_wake(); return "pager-mogotchibot-wake"; }
        return nullptr;
    }
    /* v1.2.37: LOGbot's model: drawn chip rect == tap rect, 160 ms press flash, the open chip stays lit. Pin strips are not buttons here
     * (the left strip is Back, lv_pg_tap); a tap anywhere else is "mogosub-none", as on the LOGbot sub-screen. */
    int i = lv_mg_chip_at(x, y);   /* Bug 2/3: padded hit zone (drawn rect unchanged) */
    if (i < 0) return nullptr;
    lv_mg_flash_id = i; lv_mg_flash_t = lv_now + 160; lv_pg_dirty = true;
    lv_mg_note = nullptr;
    if (i == LV_MG_STATS) { lv_mg_pane = lv_mg_pane == 1 ? 0 : 1; return lv_mg_pane == 1 ? "mg-stats" : "mg-stats-close"; }
    lv_mg_pane = 0;   /* SCAN / FEED / HATCH show the pet again */
#if !LV_MG_SAMPLE
    /* SCAN collects APs into the food bowl (does not eat). FEED eats the bowl. HATCH brings a dead pet back. */
    if (i == LV_MG_SCAN)  { if (lv_mg_view == LV_MG_DEAD) return "mg-scan-dead";
                            if (lv_job == LV_J_NONE) { lv_job_start(LV_J_WIFI, -1); lv_mg_scan_wait = 1; lv_mg_found = -1; }
                            return "mg-scan"; }
    if (i == LV_MG_FEEDC) {
        if (lv_mg_view == LV_MG_DEAD) { lv_mg_note = "RE-HATCH ME"; lv_mg_note_t = lv_now; return "mg-feed-dead"; }
        if (lv_mg_food <= 0) { lv_mg_note = "NO FOOD"; lv_mg_note_t = lv_now; lv_mg_meal = -1; return "mg-feed-empty"; }
        if (lv_mg_hun >= 100) { lv_mg_note = "FULL"; lv_mg_note_t = lv_now; lv_mg_meal = -1; return "mg-feed-full"; }
        const int n = lv_mg_food; lv_mg_food = 0; lv_mg_note = nullptr; lv_mg_eat(n);
        if (lv_mg_hun >= 100) { lv_mg_note = "FULL"; lv_mg_note_t = lv_now; lv_mg_meal = -1; }   /* the meal filled him */
        lv_pg_dirty = true; return lv_mg_note ? "mg-feed-full" : "mg-feed";
    }
    /* HATCH */
    if (lv_mg_view == LV_MG_DEAD) { lv_mg_view = LV_MG_FED; lv_mg_hun = 60; lv_mg_life_eaten = 0; lv_mg_lvl = 1; lv_mg_drain_t = lv_now; lv_mg_eaten_seen = lv_wifi_eaten; lv_mg_mat_t0 = lv_now; lv_mg_save_xp(); return "mg-hatch"; }
    lv_mg_note = "STILL ALIVE"; lv_mg_note_t = lv_now;
    return "mg-hatch-alive";
#else
    if (i == LV_MG_SCAN)  { if (lv_mg_view != LV_MG_DEAD) lv_mg_apply_state(LV_MG_FEED); return "mg-scan"; }
    if (i == LV_MG_FEEDC) { if (lv_mg_view == LV_MG_DEAD) return "mg-feed-dead"; lv_mg_apply_state(LV_MG_FED); return "mg-feed"; }
    lv_mg_apply_state(LV_MG_DEAD); return "mg-hatch";
#endif
}
#endif
