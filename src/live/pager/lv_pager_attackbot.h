/* MOCK ONLY (2026-11-29, ATTACKbot, sim-only, NOT in any bin): layout of a self-audit page.
 * Off by default: LV_MOCK_ATTACKBOT is 0, so v1.2.31 renders stay byte-identical (every hook compiles away).
 * This file only DRAWS plates, labels and EX.DATA sample figures. It does not implement or describe any radio path.
 *
 * MAIN page: locked pager board (pins, coil, bezel, banner, pips) + typist panel (placeholder name).
 *   Face is the stock 110x110 chip-plate (blob 2). No new bot face (name / face / placement TBD).
 * SUBSCREEN (tap the chip; theme-tinted banner + Stripe-Slot back, same recipe as RADARbot):
 *   the centre square (65,88)-(174,197) never moves. It shows a network list, a confirm plate, or a progress plate.
 *   Lower typist panel is replaced by LOGbot-style chips (SCAN / TEST-A / TEST-B / LOG) in the locked chip rects.
 *   Every figure on screen is stamped EX.DATA. */
#pragma once
#if LV_MOCK_ATTACKBOT
enum { LV_AB_LIST = 0, LV_AB_CONFIRM, LV_AB_PROG, LV_AB_SAVED };
enum { LV_AB_SCAN = 0, LV_AB_TESTA, LV_AB_TESTB, LV_AB_LOG, LV_AB_NCHIP };
static uint32_t lv_ab_t0 = 0, lv_ab_flash_t = 0, lv_ab_prog_t0 = 0;
static int lv_ab_view = LV_AB_LIST, lv_ab_chip = LV_AB_SCAN, lv_ab_flash_id = -1;
static int lv_ab_sel = 1, lv_ab_pending = LV_AB_TESTA;
#define LV_AB_NNET 4
#define LV_AB_PROG_MS 2000
struct LvAbNet { const char *name; const char *id; int ch; int bars; int clients; };
/* SAMPLE art only (EX.DATA). Not live readings. */
static const LvAbNet LV_AB_NET[LV_AB_NNET] = {
    { "HOME-WIFI", "EX.A1B2",  6, 4, 3 },
    { "LAB-NET",   "EX.C3D4", 11, 3, 1 },
    { "IOT-AP",    "EX.E5F6",  1, 2, 5 },
    { "GUEST",     "EX.G7H8",  6, 1, 0 },
};
static const char *const LV_AB_CLAB[LV_AB_NCHIP] = { "SCAN", "TEST-A", "TEST-B", "LOG" };
/* Same x/y as RADARbot / LOGbot filter-row x and the taller RADARbot chip height. Drawn rects == tap rects. */
static const LvRect LV_AB_TAB[LV_AB_NCHIP] = {
    { 49, 240,  82, 285 }, { 86, 240, 119, 285 }, { 123, 240, 156, 285 }, { 160, 240, 193, 285 }
};
/* YES / NO on the confirm plate, in screen coords. 45 x 40, inside the locked square. */
static const LvRect LV_AB_YES = { 73, 150, 117, 189 };
static const LvRect LV_AB_NO  = { 123, 150, 167, 189 };
static inline bool lv_ab_active(void) { return lv_ab_on && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_ATTACK; }
static void lv_ab_enter(void)
{
    lv_ab_on = true; lv_ab_t0 = lv_now; lv_ab_view = LV_AB_LIST; lv_ab_chip = LV_AB_SCAN;
    lv_ab_flash_id = -1; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true;
}
static void lv_ab_leave(void) { lv_ab_on = false; lv_c17_key = 0xFFFFFFFFu; lv_pg_dirty = true; }
static int lv_ab_pct(void)
{
    if (lv_ab_view == LV_AB_SAVED) return 100;
    if (lv_ab_view != LV_AB_PROG) return 0;
    uint32_t dt = (uint32_t)(lv_now - lv_ab_prog_t0);
    int p = (int)((dt * 100u) / LV_AB_PROG_MS);
    if (p < 0) p = 0; if (p > 100) p = 100; return p;
}
static void lv_ab_tick(void)
{
    if (!lv_ab_active()) return;
    if (lv_ab_view == LV_AB_PROG && lv_ab_pct() >= 100) { lv_ab_view = LV_AB_SAVED; lv_pg_dirty = true; }
}
static inline uint16_t lv_ab_ink(int role, int x, int y) { return lv_c17_role_px(role, lv_theme_at(lv_theme, x, y)); }
static void lv_ab_text35(uint16_t *row, int y, int x, int gy, const char *s, uint16_t c)
{
    if (y < gy - 1 || y > gy + 5) return;
    for (int pass = (c == 0 ? 1 : 0); pass < 2; ++pass)
        for (int i = 0; s[i]; ++i) {
            int uc = (unsigned char)s[i]; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) continue;
            const uint16_t g = LV_F35[uc - 32];
            for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
                const int px = x + i * 4 + cc, py = gy + bb;
                if (pass == 0) { if (y >= py - 1 && y <= py + 1) { for (int ox = -1; ox <= 1; ++ox) { const int qx = px + ox; if (qx >= LV_PG_FX_X0 + 2 && qx < LV_PG_FX_X0 + LV_PG_FX_S - 2 && (ox == 0 || y == py)) row[qx] = 0; } } }
                else if (y == py && px >= LV_PG_FX_X0 + 2 && px < LV_PG_FX_X0 + LV_PG_FX_S - 2) row[px] = c;
            }
        }
}
/* 5x7 into the face row (YES/NO labels). 6 px advance. */
static void lv_ab_text57(uint16_t *row, int y, int x, int gy, const char *s, uint16_t c)
{
    if (y < gy || y > gy + 6) return;
    const int r = y - gy;
    for (int i = 0; s[i]; ++i) {
        int uc = (unsigned char)s[i]; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) continue;
        const uint8_t *col5 = &LV_GLCD[(uc - 32) * 5];
        for (int cc = 0; cc < 5; ++cc) if (col5[cc] >> r & 1) {
            const int px = x + i * 6 + cc;
            if (px >= LV_PG_FX_X0 + 2 && px < LV_PG_FX_X0 + LV_PG_FX_S - 2) row[px] = c;
        }
    }
}
static void lv_ab_flat_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (fr) memcpy(row + LV_PG_FX_X0, fr, LV_PG_FACE_S * 2);
}
static void lv_ab_rim_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    if (ly < 2 || ly > LV_PG_FX_S - 3) {
        for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = lv_ab_ink((ly == 0 || ly == LV_PG_FX_S - 1) ? C17_T1 : C17_MID, x, y);
    } else {
        row[X0] = row[X0 + LV_PG_FX_S - 1] = lv_ab_ink(C17_T1, X0, y);
        row[X0 + 1] = row[X0 + LV_PG_FX_S - 2] = lv_ab_ink(C17_MID, X0 + 1, y);
    }
}
static void lv_ab_bars_row(uint16_t *row, int y, int x0, int gy, int n, uint16_t on, uint16_t off)
{
    /* 4 rising bars, 2 px wide, 1 px gap, heights 2/4/6/8. gy is the baseline (bottom of tallest). */
    if (y < gy - 8 || y > gy) return;
    for (int i = 0; i < 4; ++i) {
        const int h = 2 + i * 2, bx = x0 + i * 3;
        const int top = gy - h;
        if (y >= top && y <= gy) {
            const uint16_t c = (i < n) ? on : off;
            if (bx >= LV_PG_FX_X0 + 2 && bx < LV_PG_FX_X0 + LV_PG_FX_S - 2) row[bx] = c;
            if (bx + 1 >= LV_PG_FX_X0 + 2 && bx + 1 < LV_PG_FX_X0 + LV_PG_FX_S - 2) row[bx + 1] = c;
        }
    }
}
static void lv_ab_list_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const int y0 = 8, pitch = 44;
    for (int ri = 0; ri < LV_AB_NNET; ++ri) {
        const int ry0 = y0 + ri * pitch, ry1 = ry0 + pitch - 2;
        if (ly < ry0 || ly > ry1) continue;
        if (ly > LV_PG_FX_S - 3) continue;
        const LvAbNet &n = LV_AB_NET[ri];
        const int hi = (ri == lv_ab_sel);
        if (hi) {
            for (int x = X0 + 3; x <= X0 + LV_PG_FX_S - 4; ++x) row[x] = lv_ab_ink(C17_HOT, x, y);
        }
        const uint16_t fg = hi ? lv_hex(0x000000) : lv_ab_ink(C17_LEAD, X0 + 4, y);
        const uint16_t dim = hi ? lv_hex(0x000000) : lv_ab_ink(C17_TAG, X0 + 4, y);
        const uint16_t mid = hi ? lv_hex(0x202020) : lv_ab_ink(C17_MID, X0 + 4, y);
        const int gy1 = LV_PG_FX_Y0 + ry0 + 8;
        const int gy2 = LV_PG_FX_Y0 + ry0 + 22;
        lv_ab_text35(row, y, X0 + 5, gy1, n.name, fg);
        char cnt[8]; snprintf(cnt, sizeof cnt, "%d", n.clients);
        const int cx = X0 + LV_PG_FX_S - 6 - 4 * (int)strlen(cnt);
        lv_ab_text35(row, y, cx, gy1, cnt, fg);
        lv_ab_bars_row(row, y, cx - 16, gy1 + 4, n.bars, fg, mid);
        lv_ab_text35(row, y, X0 + 5, gy2, n.id, dim);
        char chs[8]; snprintf(chs, sizeof chs, "CH%d", n.ch);
        lv_ab_text35(row, y, X0 + LV_PG_FX_S - 6 - 4 * (int)strlen(chs), gy2, chs, dim);
    }
}
static void lv_ab_btn_row(uint16_t *row, int y, const LvRect &R, const char *lab)
{
    if (y < R.y0 || y > R.y1) return;
    const uint16_t ink = lv_ab_ink(C17_LEAD, (R.x0 + R.x1) / 2, y);
    for (int x = R.x0; x <= R.x1; ++x) {
        if (x < LV_PG_FX_X0 + 2 || x >= LV_PG_FX_X0 + LV_PG_FX_S - 2) continue;
        const int e = (x == R.x0 || x == R.x1 || y == R.y0 || y == R.y1);
        row[x] = e ? lv_ab_ink(C17_HOT, x, y) : lv_rgb(0, 0, 0);
    }
    const int lw = (int)strlen(lab) * 6 - 1, cx = (R.x0 + R.x1 - lw) / 2, cy = (R.y0 + R.y1 - 6) / 2;
    lv_ab_text57(row, y, cx, cy, lab, ink);
}
static void lv_ab_confirm_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0;
    for (int x = X0 + 2; x < X0 + LV_PG_FX_S - 2; ++x) row[x] = lv_rgb(0, 0, 0);
    /* inner plate frame */
    const int ly = y - LV_PG_FX_Y0;
    if (ly == 6 || ly == LV_PG_FX_S - 7) {
        for (int x = X0 + 6; x < X0 + LV_PG_FX_S - 6; ++x) row[x] = lv_ab_ink(C17_HOT, x, y);
    } else if (ly > 6 && ly < LV_PG_FX_S - 7) {
        row[X0 + 6] = row[X0 + LV_PG_FX_S - 7] = lv_ab_ink(C17_HOT, X0 + 6, y);
    }
    const char *l1 = "AUTHORIZED";
    const char *l2 = "NETWORK ONLY";
    const int w1 = (int)strlen(l1) * 4 - 1, w2 = (int)strlen(l2) * 4 - 1;
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - w1) / 2, LV_PG_FX_Y0 + 16, l1, lv_ab_ink(C17_LEAD, X0 + 20, y));
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - w2) / 2, LV_PG_FX_Y0 + 28, l2, lv_ab_ink(C17_LEAD, X0 + 20, y));
    const char *nm = LV_AB_NET[lv_ab_sel].name;
    const int wn = (int)strlen(nm) * 4 - 1;
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - wn) / 2, LV_PG_FX_Y0 + 42, nm, lv_ab_ink(C17_TAG, X0 + 20, y));
    lv_ab_text35(row, y, X0 + 34, LV_PG_FX_Y0 + 52, "EX.DATA", lv_ab_ink(C17_MID, X0 + 34, y));
    lv_ab_btn_row(row, y, LV_AB_YES, "YES");
    lv_ab_btn_row(row, y, LV_AB_NO,  "NO");
}
static void lv_ab_prog_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0, pct = lv_ab_pct();
    for (int x = X0 + 2; x < X0 + LV_PG_FX_S - 2; ++x) row[x] = lv_rgb(0, 0, 0);
    const char *lab = (lv_ab_pending == LV_AB_TESTB) ? "TEST-B" : "TEST-A";
    const int wl = (int)strlen(lab) * 4 - 1;
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - wl) / 2, LV_PG_FX_Y0 + 14, lab, lv_ab_ink(C17_LEAD, X0 + 20, y));
    const char *nm = LV_AB_NET[lv_ab_sel].name;
    const int wn = (int)strlen(nm) * 4 - 1;
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - wn) / 2, LV_PG_FX_Y0 + 26, nm, lv_ab_ink(C17_TAG, X0 + 20, y));
    char ps[8]; snprintf(ps, sizeof ps, "%d PCT", pct);
    const int wp = (int)strlen(ps) * 4 - 1;
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - wp) / 2, LV_PG_FX_Y0 + 38, ps, lv_ab_ink(C17_HOT, X0 + 20, y));
    /* labeled bar, local x 10..99, y 54..66 */
    const int bx0 = 10, bx1 = 99, by0 = 54, by1 = 66;
    if (ly >= by0 && ly <= by1) {
        for (int lx = bx0; lx <= bx1; ++lx) {
            const int edge = (ly == by0 || ly == by1 || lx == bx0 || lx == bx1);
            row[X0 + lx] = edge ? lv_ab_ink(C17_MID, X0 + lx, y) : lv_rgb(0, 0, 0);
        }
        if (ly > by0 && ly < by1 && pct > 0) {
            const int fill = bx0 + 1 + (bx1 - bx0 - 2) * pct / 100;
            for (int lx = bx0 + 1; lx <= fill && lx < bx1; ++lx) row[X0 + lx] = lv_ab_ink(C17_LEAD, X0 + lx, y);
        }
    }
    const char *sv = "SAVED > /SD";
    const int ws = (int)strlen(sv) * 4 - 1;
    const uint16_t sc = (lv_ab_view == LV_AB_SAVED) ? lv_ab_ink(C17_LEAD, X0 + 20, y) : lv_ab_ink(C17_MID, X0 + 20, y);
    lv_ab_text35(row, y, X0 + (LV_PG_FX_S - ws) / 2, LV_PG_FX_Y0 + 78, sv, sc);
    lv_ab_text35(row, y, X0 + 34, LV_PG_FX_Y0 + 94, "EX.DATA", lv_ab_ink(C17_MID, X0 + 34, y));
}
static void lv_ab_fill_row(uint16_t *row, int y)
{
    const int X0 = LV_PG_FX_X0;
    const uint16_t fill = lv_rgb(0, 0, 0);
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = fill;
}
static void lv_ab_mode_row(uint16_t *row, int y)
{
    lv_ab_fill_row(row, y);
    if (lv_ab_view == LV_AB_CONFIRM) lv_ab_confirm_row(row, y);
    else if (lv_ab_view == LV_AB_PROG || lv_ab_view == LV_AB_SAVED) lv_ab_prog_row(row, y);
    else lv_ab_list_row(row, y);
    lv_ab_rim_row(row, y);
}
static void lv_ab_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (lv_ab_active()) lv_ab_mode_row(row, y); else lv_ab_flat_face_row(row, y, fr);
}
/* lower-panel chips: same recipe as LOGbot (D-grey frame, black well, theme-ink when selected, 160 ms invert flash).
 * Labels are 3x5 so TEST-A / TEST-B fit the locked 34 px chip width (5x7 at 6 px advance overflows by 1 px). */
static void lv_ab_pchar35(int x, int y, char ch, uint16_t c)
{
    int uc = (unsigned char)ch; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) return;
    const uint16_t g = LV_F35[uc - 32];
    for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
        const int px = x + cc, py = y + bb;
        const int bx = px - LV_CB_PX0, by = py - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
}
static void lv_ab_btn(int x0, int y0, int x1, int y1, const char *lab, int lit, int flash)
{
    const uint16_t fr = lv_rgb(41, 52, 66);
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        const int o = (x == x0 || x == x1 || y == y0 || y == y1);
        uint16_t c = o ? fr : lv_rgb(0, 0, 0);
        if (lit && o) c = lv_ab_ink(C17_HOT, x, y);
        else if (lit && !o) c = lv_ab_ink(C17_T1, x, y);
        if (flash) c = lv_hi(c);
        const int bx = x - LV_CB_PX0, by = y - LV_CB_PY0;
        if (bx >= 2 && bx <= LV_CB_PW - 3 && by >= 2 && by <= LV_CB_PH - 3) lv_c17_buf[by][bx] = c;
    }
    if (!lab) return;
    const int lw = (int)strlen(lab) * 4 - 1, cx = (x0 + x1 - lw) / 2, cy = (y0 + y1 - 4) / 2;
    const uint16_t ink = lit ? lv_ab_ink(C17_LEAD, cx, cy) : lv_ab_ink(C17_BODY, cx, cy);
    for (int i = 0; lab[i]; ++i) lv_ab_pchar35(cx + i * 4, cy, lab[i], ink);
}
static void lv_ab_panel_render(void)
{
    for (int by = 0; by < LV_CB_PH; ++by) {
        uint16_t tmp[240]; memset(tmp, 0, sizeof tmp);
        lv_pg_pan_plate(tmp, LV_CB_PY0 + by, lv_pg_fx_acc(), lv_rgb(0, 0, 0));
        memcpy(lv_c17_buf[by], tmp + LV_CB_PX0, LV_CB_PW * 2);
    }
    const int PX0 = LV_CB_PX0;
    char st[28] = "";
    if (lv_ab_view == LV_AB_CONFIRM) snprintf(st, sizeof st, "%s  AUTH", LV_AB_NET[lv_ab_sel].name);
    else if (lv_ab_view == LV_AB_PROG) snprintf(st, sizeof st, "%s  %d PCT", (lv_ab_pending == LV_AB_TESTB) ? "TEST-B" : "TEST-A", lv_ab_pct());
    else if (lv_ab_view == LV_AB_SAVED) snprintf(st, sizeof st, "SAVED > /SD");
    else snprintf(st, sizeof st, "%s  CH%d", LV_AB_NET[lv_ab_sel].name, LV_AB_NET[lv_ab_sel].ch);
    st[16] = 0;
    for (int i = 0; st[i]; ++i) lv_c17_char(PX0 + 6 + i * 6, 224, st[i], C17_TAG, C17_T1, C17_NONE);
    const char *EX = "EX.DATA";
    for (const char *p = EX; *p; ++p) lv_c17_char(PX0 + 104 + (int)(p - EX) * 6, 224, *p, C17_MID, C17_NONE, C17_NONE);
    int lit = lv_ab_chip;
    if (lv_ab_view == LV_AB_CONFIRM || lv_ab_view == LV_AB_PROG || lv_ab_view == LV_AB_SAVED) lit = lv_ab_pending;
    if (lv_ab_view == LV_AB_LIST) lit = lv_ab_chip;
    for (int i = 0; i < LV_AB_NCHIP; ++i) {
        const int flash = (lv_ab_flash_id == i && (int32_t)(lv_ab_flash_t - lv_now) > 0);
        lv_ab_btn(LV_AB_TAB[i].x0, LV_AB_TAB[i].y0, LV_AB_TAB[i].x1, LV_AB_TAB[i].y1, LV_AB_CLAB[i], lit == i, flash);
    }
}
static void lv_ab_panel_row(uint16_t *row, int y)
{
    if (y < LV_CB_PY0 || y >= LV_CB_PY0 + LV_CB_PH || !lv_c17_bufp) return;
    if (y == LV_CB_PY0) lv_ab_panel_render();
    memcpy(row + LV_CB_PX0, lv_c17_buf[y - LV_CB_PY0], LV_CB_PW * 2);
}
static const char *lv_ab_tap(int x, int y)
{
    if (lv_ab_view == LV_AB_CONFIRM) {
        if (lv_in(LV_AB_YES, x, y)) {
            lv_ab_view = LV_AB_PROG; lv_ab_prog_t0 = lv_now; lv_pg_dirty = true; return "ab-yes";
        }
        if (lv_in(LV_AB_NO, x, y)) {
            lv_ab_view = LV_AB_LIST; lv_ab_chip = LV_AB_SCAN; lv_pg_dirty = true; return "ab-no";
        }
        return "ab-confirm-none";
    }
    for (int i = 0; i < LV_AB_NCHIP; ++i) if (lv_in(LV_AB_TAB[i], x, y)) {
        lv_ab_flash_id = i; lv_ab_flash_t = lv_now + 160; lv_pg_dirty = true;
        if (i == LV_AB_SCAN) { lv_ab_view = LV_AB_LIST; lv_ab_chip = LV_AB_SCAN; return "ab-scan"; }
        if (i == LV_AB_LOG)  { lv_ab_view = LV_AB_LIST; lv_ab_chip = LV_AB_LOG;  return "ab-log"; }
        lv_ab_pending = i; lv_ab_chip = i; lv_ab_view = LV_AB_CONFIRM; return (i == LV_AB_TESTA) ? "ab-testa" : "ab-testb";
    }
    if (lv_ab_view == LV_AB_LIST) {
        const int ly = y - (LV_PG_FX_Y0 + 8);
        if (ly >= 0 && ly < LV_AB_NNET * 44 && x >= LV_PG_FX_X0 + 3 && x <= LV_PG_FX_X0 + LV_PG_FX_S - 4) {
            int ri = ly / 44; if (ri < 0) ri = 0; if (ri >= LV_AB_NNET) ri = LV_AB_NNET - 1;
            /* only rows that are actually visible in the square (sliver of row 2 is selectable if tapped) */
            lv_ab_sel = ri; lv_pg_dirty = true; return "ab-sel";
        }
    }
    return "ab-none";
}
#else
#define lv_ab_active() false
#endif
