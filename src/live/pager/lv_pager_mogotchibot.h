/* MOCK ONLY (2026-11-29, MOGOTCHIbot, sim-only, NOT in any bin): CYD pet page.
 * Off by default: LV_MOCK_MOGOTCHIBOT is 0, so v1.2.31 renders stay byte-identical (every hook compiles away).
 * This file only DRAWS plates, labels and EX.DATA sample figures. It does not implement any radio path.
 *
 * Pager page (ATTACKbot slot, last / id 6; placement not otherwise decided):
 *   locked board shell (pins, coil, bezel, banner, pips) + typist panel replaced by LOGbot-style chips
 *   SCAN / STATS / HATCH / LOG. The centre square (65,88)-(174,197) is the pet: one original square
 *   Gibson chip. Face fill is the live Color UI accent (lv_theme_at), never a hardcoded colour.
 *   Bezel / pins / frame stay flat grey so the face glow reads. Eyes are simple square BOTcorps
 *   sockets (original, not Grok Bot, not Porkchop). Soft breathing face glow (variant C).
 *   Hunger + handshake meters live in a recessed well on the package. Every figure is EX.DATA. */
#pragma once
#if LV_MOCK_MOGOTCHIBOT
enum { LV_MG_FED = 0, LV_MG_HUNGRY, LV_MG_FEED, LV_MG_DEAD };
enum { LV_MG_SCAN = 0, LV_MG_STATS, LV_MG_HATCH, LV_MG_LOG, LV_MG_NCHIP };
static int lv_mg_view = LV_MG_FED, lv_mg_chip = -1, lv_mg_flash_id = -1;
static int lv_mg_hun = 86, lv_mg_hs = 14, lv_mg_lvl = 3, lv_mg_ready = 0;
static uint32_t lv_mg_flash_t = 0, lv_mg_last_glow = 0xFFFFFFFFu;
#define LV_MG_BREATH_MS 1800
static const char *const LV_MG_CLAB[LV_MG_NCHIP] = { "SCAN", "STATS", "HATCH", "LOG" };
/* Same x/y as LOGbot / RADARbot / ATTACKbot filter-row chips. Drawn rects == tap rects. */
static const LvRect LV_MG_TAB[LV_MG_NCHIP] = {
    { 49, 240,  82, 285 }, { 86, 240, 119, 285 }, { 123, 240, 156, 285 }, { 160, 240, 193, 285 }
};
/* Flat greys for bezel / pins / frame. Never theme-ink: the face glow has to read against them. */
#define LV_MG_PIN    lv_rgb(148, 156, 164)
#define LV_MG_BEZEL  lv_rgb(58, 64, 72)
#define LV_MG_WELL   lv_rgb(0, 0, 0)
/* Package in the 110x110 window (local). Pins grow 5 px out from this bezel. */
#define LV_MG_BX0 16
#define LV_MG_BY0 12
#define LV_MG_BX1 93
#define LV_MG_BY1 91
#define LV_MG_IN  3
static void lv_mg_apply_state(int view)
{
    lv_mg_view = view;
    lv_mg_lvl = 3;
    lv_mg_flash_id = -1;
    if (view == LV_MG_FED)     { lv_mg_hun = 86; lv_mg_hs = 14; lv_mg_chip = -1; }
    else if (view == LV_MG_HUNGRY) { lv_mg_hun = 12; lv_mg_hs = 14; lv_mg_chip = -1; }
    else if (view == LV_MG_FEED)   { lv_mg_hun = 54; lv_mg_hs = 15; lv_mg_chip = LV_MG_SCAN; }
    else                          { lv_mg_hun =  0; lv_mg_hs = 14; lv_mg_chip = LV_MG_HATCH; }
}
static void lv_mg_load(void)
{
    if (lv_mg_ready) return;
    lv_mg_ready = 1;
    int view = LV_MG_FED;
#ifdef BOTCORPS_CYD_LIVESCAN
    if (const char *s = getenv("SIM_MOG_STATE")) {
        if (s[0] == '1' || !strcmp(s, "hungry")) view = LV_MG_HUNGRY;
        else if (s[0] == '2' || !strcmp(s, "feed")) view = LV_MG_FEED;
        else if (s[0] == '3' || !strcmp(s, "dead")) view = LV_MG_DEAD;
        else view = LV_MG_FED;
    }
#endif
    lv_mg_apply_state(view);
}
static void lv_mg_tick(void)
{
    lv_mg_load();
    if (lv_scr != LV_SC_HOME || lv_pg_page != LV_PG_MOGOTCHI) return;
    /* Mark dirty when the breath step changes so a later video would actually glow. */
    const uint32_t step = (lv_now % LV_MG_BREATH_MS) / 30u;
    if (step != lv_mg_last_glow) { lv_mg_last_glow = step; lv_pg_dirty = true; }
}
/* 0..N lift toward white. Soft (variant C): hungry stays dimmer, dead does not breathe. */
static int lv_mg_breath(void)
{
    if (lv_mg_view == LV_MG_DEAD) return 0;
    const uint32_t p = lv_now % LV_MG_BREATH_MS;
    const int half = LV_MG_BREATH_MS / 2;
    const int t = (int)((p < (uint32_t)half) ? p : (LV_MG_BREATH_MS - p));
    const int lo = (lv_mg_view == LV_MG_HUNGRY) ? 2 : 6;
    const int hi = (lv_mg_view == LV_MG_HUNGRY) ? 10 : (lv_mg_view == LV_MG_FEED ? 24 : 20);
    return lo + (hi - lo) * t / half;
}
static uint16_t lv_mg_face_px(int x, int y, int halo)
{
    uint32_t T = lv_theme_at(lv_theme, x, y);   /* live Color UI, never a hardcoded face colour */
    if (lv_mg_view == LV_MG_HUNGRY) T = lv_mix3(T, 0x000000, 42, 100);
    if (lv_mg_view == LV_MG_DEAD)   T = lv_mix3(T, 0x141414, 90, 100);
    int lift = lv_mg_breath();
    if (halo) lift += 8;
    if (lift > 32) lift = 32;
    return lv_hex(lv_mix3(T, 0xffffff, lift, 100));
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
static int lv_mg_pin_at(int lx, int ly)
{
    /* Six 2-px pins per side, 5 px long, centred on the bezel. Flat grey, no shading. */
    const int b0x = LV_MG_BX0, b1x = LV_MG_BX1, b0y = LV_MG_BY0, b1y = LV_MG_BY1;
    const int mid = (b0x + b1x) / 2;
    const int gap = 10;
    auto on_col = [&](int x) {
        for (int i = -2; i <= 3; ++i) {
            const int cx = mid + i * gap - 1;
            if (x == cx || x == cx + 1) return 1;
        }
        return 0;
    };
    auto on_row = [&](int y) {
        const int my = (b0y + b1y) / 2;
        for (int i = -2; i <= 3; ++i) {
            const int cy = my + i * gap - 1;
            if (y == cy || y == cy + 1) return 1;
        }
        return 0;
    };
    if (ly >= b0y - 5 && ly < b0y && lx > b0x + 4 && lx < b1x - 4 && on_col(lx)) return 1;
    if (ly > b1y && ly <= b1y + 5 && lx > b0x + 4 && lx < b1x - 4 && on_col(lx)) return 1;
    if (lx >= b0x - 5 && lx < b0x && ly > b0y + 4 && ly < b1y - 4 && on_row(ly)) return 1;
    if (lx > b1x && lx <= b1x + 5 && ly > b0y + 4 && ly < b1y - 4 && on_row(ly)) return 1;
    return 0;
}
static void lv_mg_eyes(uint16_t *row, int y, int X0)
{
    /* Two 9x9 square sockets, original BOTcorps squares (not round Grok pupils). */
    const int fy0 = LV_MG_BY0 + LV_MG_IN, fy1 = LV_MG_BY1 - LV_MG_IN;
    const int fx0 = LV_MG_BX0 + LV_MG_IN, fx1 = LV_MG_BX1 - LV_MG_IN;
    const int mid = (fx0 + fx1) / 2;
    const int sy = fy0 + 16;                 /* 9 px sockets */
    const int sl = mid - 18, sr = mid + 10;  /* 9 px wide, 10 px gap */
    const int ly = y - LV_PG_FX_Y0;
    if (ly < sy || ly > sy + 8) return;
    const int iy = ly - sy;                  /* 0..8 in the socket */
    int fill = 5, f0 = 2;                    /* happy / feed: 5x5 centred */
    if (lv_mg_view == LV_MG_HUNGRY) { fill = 3; f0 = 5; }  /* smaller square, dropped in the socket */
    if (lv_mg_view == LV_MG_DEAD) fill = 0;
    const uint16_t pupil = lv_mg_ink(C17_LEAD, X0 + mid, y);
    for (int k = 0; k < 2; ++k) {
        const int sx = (k == 0) ? sl : sr;
        for (int c = 0; c < 9; ++c) {
            const int px = X0 + sx + c;
            if (px < X0 + 1 || px >= X0 + LV_PG_FX_S - 1) continue;
            const int edge = (iy == 0 || iy == 8 || c == 0 || c == 8);
            row[px] = edge ? LV_MG_BEZEL : LV_MG_WELL;
            if (fill && iy >= f0 && iy < f0 + fill && c >= 2 && c < 2 + fill)
                row[px] = pupil;
        }
    }
}
static void lv_mg_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    (void)fr;
    lv_mg_load();
    const int X0 = LV_PG_FX_X0, S = LV_PG_FX_S, ly = y - LV_PG_FX_Y0;
    for (int x = X0; x < X0 + S; ++x) row[x] = LV_MG_WELL;
    /* pins (flat grey) */
    for (int lx = 0; lx < S; ++lx) if (lv_mg_pin_at(lx, ly)) row[X0 + lx] = LV_MG_PIN;
    /* grey bezel / frame */
    const int b0x = LV_MG_BX0, b1x = LV_MG_BX1, b0y = LV_MG_BY0, b1y = LV_MG_BY1;
    if (ly >= b0y && ly <= b1y) {
        for (int lx = b0x; lx <= b1x; ++lx) {
            const int edge = (ly == b0y || ly == b1y || lx == b0x || lx == b1x
                           || ly == b0y + 1 || ly == b1y - 1 || lx == b0x + 1 || lx == b1x - 1);
            if (edge) row[X0 + lx] = LV_MG_BEZEL;
        }
    }
    /* theme-accent face + soft inner halo (2 px) */
    const int fx0 = b0x + LV_MG_IN, fx1 = b1x - LV_MG_IN, fy0 = b0y + LV_MG_IN, fy1 = b1y - LV_MG_IN;
    if (ly >= fy0 && ly <= fy1) {
        for (int lx = fx0; lx <= fx1; ++lx) {
            const int halo = (ly <= fy0 + 1 || ly >= fy1 - 1 || lx <= fx0 + 1 || lx >= fx1 - 1);
            row[X0 + lx] = lv_mg_face_px(X0 + lx, y, halo);
        }
        /* dead: one flat dark jog across the face (no shading) */
        if (lv_mg_view == LV_MG_DEAD) {
            if (ly == fy0 + 28) {
                for (int lx = fx0 + 8; lx <= fx1 - 10; ++lx) row[X0 + lx] = LV_MG_BEZEL;
            }
            if (ly >= fy0 + 28 && ly <= fy0 + 40 && (ly - (fy0 + 28)) * 2 + (fx0 + 40) < fx1) {
                const int cx = fx0 + 40 + (ly - (fy0 + 28));
                if (cx >= fx0 && cx <= fx1) row[X0 + cx] = LV_MG_BEZEL;
            }
        }
    }
    lv_mg_eyes(row, y, X0);
    /* recessed meter well on the package (hunger + handshake). */
    const int wx0 = X0 + fx0 + 4, wx1 = X0 + fx1 - 4;
    const int wy0 = LV_PG_FX_Y0 + fy1 - 20, wy1 = LV_PG_FX_Y0 + fy1 - 3;
    if (y >= wy0 && y <= wy1) {
        for (int x = wx0; x <= wx1; ++x) {
            const int edge = (y == wy0 || y == wy1 || x == wx0 || x == wx1);
            row[x] = edge ? LV_MG_BEZEL : LV_MG_WELL;
        }
        const uint16_t on = lv_mg_ink(C17_HOT, wx0 + 20, y);
        const uint16_t dim = lv_rgb(28, 32, 36);
        lv_mg_text35(row, y, wx0 + 2, wy0 + 2, "HUN", lv_mg_ink(C17_TAG, wx0 + 2, y));
        lv_mg_bar(row, y, wx0 + 16, wx1 - 2, wy0 + 2, wy0 + 7, lv_mg_hun, on, dim, LV_MG_BEZEL);
        lv_mg_text35(row, y, wx0 + 2, wy0 + 10, "HS", lv_mg_ink(C17_TAG, wx0 + 2, y));
        lv_mg_bar(row, y, wx0 + 16, wx1 - 2, wy0 + 10, wy0 + 15, (lv_mg_hs * 100) / 20, on, dim, LV_MG_BEZEL);
    }
    /* feeding: handshake just caught (EX.DATA badge + a couple of incoming square pips) */
    if (lv_mg_view == LV_MG_FEED) {
        const char *b = "HS +1";
        const int bw = (int)strlen(b) * 4 - 1;
        lv_mg_text35(row, y, X0 + (S - bw) / 2, LV_PG_FX_Y0 + 1, b, lv_mg_ink(C17_LEAD, X0 + 20, y));
        if (ly == 8 || ly == 9) { row[X0 + 22] = row[X0 + 23] = lv_mg_ink(C17_HOT, X0 + 22, y); }
        if (ly == 14 || ly == 15) { row[X0 + 88] = row[X0 + 89] = lv_mg_ink(C17_HOT, X0 + 88, y); }
    }
    if (lv_mg_view == LV_MG_DEAD) {
        const char *d = "RE-HATCH";
        const int dw = (int)strlen(d) * 4 - 1;
        lv_mg_text35(row, y, X0 + (S - dw) / 2, LV_PG_FX_Y0 + fy0 + 44, d, lv_mg_ink(C17_TAG, X0 + 20, y));
    }
    /* EX.DATA stamp under the package, inside the locked square. */
    lv_mg_text35(row, y, X0 + 34, LV_PG_FX_Y0 + S - 8, "EX.DATA", lv_rgb(90, 96, 102));
}
/* lower-panel chips: same recipe as LOGbot (D-grey frame, black well, theme-ink when selected, 160 ms invert flash).
 * Labels are 3x5 so STATS / HATCH fit the locked 34 px chip width. */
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
    char st[28] = "";
    if (lv_mg_view == LV_MG_FED)         snprintf(st, sizeof st, "FED L%d HS%d", lv_mg_lvl, lv_mg_hs);
    else if (lv_mg_view == LV_MG_HUNGRY) snprintf(st, sizeof st, "HUNGRY HS%d", lv_mg_hs);
    else if (lv_mg_view == LV_MG_FEED)   snprintf(st, sizeof st, "SCAN HS +1");
    else                                snprintf(st, sizeof st, "DEAD RE-HATCH");
    st[16] = 0;
    for (int i = 0; st[i]; ++i) lv_c17_char(PX0 + 6 + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
    const char *EX = "EX.DATA";
    for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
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
        if (i == LV_MG_SCAN)  { if (lv_mg_view != LV_MG_DEAD) lv_mg_apply_state(LV_MG_FEED); return "mg-scan"; }
        if (i == LV_MG_HATCH) { lv_mg_apply_state(LV_MG_DEAD); return "mg-hatch"; }
        if (i == LV_MG_STATS) { if (lv_mg_view == LV_MG_DEAD) lv_mg_chip = LV_MG_HATCH; return "mg-stats"; }
        if (i == LV_MG_LOG)   { if (lv_mg_view == LV_MG_DEAD) lv_mg_chip = LV_MG_HATCH; return "mg-log"; }
        return "mg-chip";
    }
    return nullptr;   /* face / coil / pins fall through to the locked pager */
}
#endif
