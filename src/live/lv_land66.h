#pragma once
/*
 * BOTcyd v1.2.37 on Cardputer Adv, landscape dual, LOCKED layout rev6.6
 * (mock tag lock/botcyd-adv-landscape-rev6.6 = e51e3bf, approved by Mobandy 2026-12-10 "ok lock those in and build it").
 *
 * The UI runs unchanged in its portrait 240x320 space (lv_core.h). This compositor turns each HOME pager page into
 *   EXT 320x240: rev6.6 chrome (L66_TPL), banner interior x1-318 y1-23 = the live ticker scene rendered 318 wide,
 *                face window x86-233 y46-193: CONTROLbot = its LV_CB_FACE (53,78)-(187,212) nearest-scaled 135 -> 148;
 *                other bots = CONTROLbot rim + black border (template) with their 110 px art (65,88)-(174,197) mapped into
 *                the 121 px interior x99-219 y57-177; face text (MOGOTCHIbot HUN / HS) pasted back 1:1.
 *   INT 240x135: the bot's 152x71 terminal / control panel at portrait (45,220), text-free panel nearest-stretched
 *                edge to edge, every text label pasted back with its original 1:1 glyph pixels (rev6.4 rollout rule;
 *                CONTROLbot = rev5 cell-anchor rule).
 * Shared by the firmware (lv_adv.cpp) and the host gate (tools/adv_land66/gate66.cpp). Include after lv_core.h.
 */
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "lv_land66_data.h"
#include "lv_land68_chrome.h"   /* rev6.8: theme-following EXT chrome (pins / leads / chip row) */

#define L66_EW 320
#define L66_EH 240
#define L66_IW 240
#define L66_IH 135
/* portrait sources */
#define L66_FX 53
#define L66_FY 78
#define L66_FS 135
#define L66_AX 65
#define L66_AY 88
#define L66_AS 110
#define L66_PX 45
#define L66_PY 220
#define L66_PW 152
#define L66_PH 71
/* EXT destinations */
#define L66_WX 86
#define L66_WY 46
#define L66_WS 148
#define L66_NX 99
#define L66_NY 57
#define L66_NS 121

/* heap buffers (l66_init): ~94 KB always, + 24 KB text-free art while MOGOTCHIbot is on the glass */
static uint16_t *l66_face = nullptr;    /* [135 * 135] portrait LV_CB_FACE, as on the glass (text on) */
static uint16_t *l66_artnt = nullptr;   /* [110 * 110] text-free art (MOGOTCHIbot pass), lazy */
static bool l66_artnt_ok = false;
static uint16_t *l66_pan = nullptr;     /* [71 * 152] panel as on the glass */
static uint16_t *l66_pannt = nullptr;   /* [71 * 152] text-free panel */
static uint16_t *l66_ban = nullptr;     /* [23 * 318] banner interior, 318 wide */
static uint16_t *l66_chv = nullptr;     /* rev6.8: [L66C_NV] current colour of every theme-dependent EXT chrome px (6.3 KB) */
static int l66_lead_slot = -1;           /* CONTROLbot slot the face-lead colours were computed for */
static void *(*l66_alloc)(size_t) = nullptr;
static bool l66_init(void *(*alloc_fn)(size_t))
{
    l66_alloc = alloc_fn;
    l66_face = (uint16_t *)alloc_fn(L66_FS * L66_FS * 2); l66_pan = (uint16_t *)alloc_fn(L66_PH * L66_PW * 2);
    l66_pannt = (uint16_t *)alloc_fn(L66_PH * L66_PW * 2); l66_ban = (uint16_t *)alloc_fn(23 * 318 * 2);
    l66_chv = (uint16_t *)alloc_fn(L66C_NV * 2);
    if (!l66_face || !l66_pan || !l66_pannt || !l66_ban || !l66_chv) return false;
    for (int y = 0, v = 0; y < L66_EH; ++y) for (int i = L66C_DROW[y]; i < L66C_DROW[y + 1]; ++i, ++v) l66_chv[v] = L66_TPL[y * L66_EW + L66C_DX[i]];   /* = rev6.6 VAPOR */
    memset(l66_face, 0, L66_FS * L66_FS * 2); memset(l66_pan, 0, L66_PH * L66_PW * 2); memset(l66_pannt, 0, L66_PH * L66_PW * 2); memset(l66_ban, 0, 23 * 318 * 2);
    return true;
}
enum { L66_D_FACE = 1, L66_D_PAN = 2, L66_D_BAN = 4, L66_D_TPL = 8 };   /* TPL (rev6.8): themed EXT chrome changed */
static uint8_t l66_dirty = 0;

struct L66Lab { int16_t sx, sy, w, h, dx, dy; };
static L66Lab l66_ilab[32]; static int l66_nilab = 0;   /* INT: src rect in panel coords -> dst in INT */
static L66Lab l66_flab[8]; static int l66_nflab = 0;    /* EXT face: src rect in art coords -> dst in the 121 interior */

static inline uint16_t l66_art(int x, int y) { return l66_face[(y + (L66_AY - L66_FY)) * L66_FS + x + (L66_AX - L66_FX)]; }
static inline uint16_t l66_artn(int x, int y) { return l66_artnt_ok ? l66_artnt[y * L66_AS + x] : l66_art(x, y); }
static inline int l66_round(double v) { return (int)nearbyint(v); }   /* = Python round(): half to even */

/* Every portrait pixel that reaches the panel also lands here (the firmware blit and the gate both call it). */
static void l66_port_blit(int x, int y, int w, int h, const uint16_t *px)
{
    if (!l66_face) return;
    for (int r = 0; r < h; ++r) {
        const int py = y + r; const uint16_t *s = px + r * w;
        if (py >= L66_FY && py < L66_FY + L66_FS) {
            const int a = x > L66_FX ? x : L66_FX, b = x + w < L66_FX + L66_FS ? x + w : L66_FX + L66_FS;
            uint16_t *d = &l66_face[(py - L66_FY) * L66_FS + (a - L66_FX)];
            if (a < b && memcmp(d, s + (a - x), (b - a) * 2)) { memcpy(d, s + (a - x), (b - a) * 2); l66_dirty |= L66_D_FACE; }
        }
        if (py >= L66_PY && py < L66_PY + L66_PH) {
            const int a = x > L66_PX ? x : L66_PX, b = x + w < L66_PX + L66_PW ? x + w : L66_PX + L66_PW;
            uint16_t *d = &l66_pan[(py - L66_PY) * L66_PW + (a - L66_PX)];
            if (a < b && memcmp(d, s + (a - x), (b - a) * 2)) { memcpy(d, s + (a - x), (b - a) * 2); l66_dirty |= L66_D_PAN; }
        }
        if (py >= 1 && py <= 23 && x + w > 1 && x < 239) l66_dirty |= L66_D_BAN;
        if (py >= 0 && py < 320) for (int i = L66C_SROW[py]; i < L66C_SROW[py + 1]; ++i) {   /* rev6.8: themed chrome sources */
            const int sx = L66C_SX[i]; if (sx < x || sx >= x + w) continue;
            const uint16_t v = s[sx - x]; uint16_t &c = l66_chv[L66C_SV[i]]; if (c != v) { c = v; l66_dirty |= L66_D_TPL; }
        }
    }
}

/* ---- text-free pass: the same pager scene, glyph painters off ---- */
static int l66_nt_tgt = 0;   /* 1 panel, 2 art */
static void l66_nt_blit(int x, int y, int w, int h, const uint16_t *px)
{
    for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) {
        const int X = x + c, Y = y + r; const uint16_t v = px[r * w + c];
        if (l66_nt_tgt == 1 && X >= L66_PX && X < L66_PX + L66_PW && Y >= L66_PY && Y < L66_PY + L66_PH) l66_pannt[(Y - L66_PY) * L66_PW + X - L66_PX] = v;
        if (l66_nt_tgt == 2 && l66_artnt && X >= L66_AX && X < L66_AX + L66_AS && Y >= L66_AY && Y < L66_AY + L66_AS) l66_artnt[(Y - L66_AY) * L66_AS + X - L66_AX] = v;
    }
}
struct L66Txt { int16_t x, y, n; };
static L66Txt l66_txt[24]; static int l66_ntxt = 0;
static void l66_rec(int x, int y, const char *s)
{
    if (x < L66_PX || y < L66_PY || x >= L66_PX + L66_PW || y >= L66_PY + L66_PH) return;
    const int n = (int)strlen(s); if (!n) return;
    for (int i = 0; i < l66_ntxt; ++i) if (l66_txt[i].x == x && l66_txt[i].y == y && l66_txt[i].n == n) return;
    if (l66_ntxt < 24) l66_txt[l66_ntxt++] = {(int16_t)x, (int16_t)y, (int16_t)n};
}
static void l66_c17_dirty(void)
{
#if LV_CYD17_PANEL_TERM
    lv_c17_key = 0xFFFFFFFFu; lv_c17_settled = 0;
#endif
#if LV_CYD19_LOGBOT
    lv_lb_key = 0xFFFFFFFFu;
#endif
}
static void l66_notext_pass(int page, bool pan, bool art)
{
    LvPgCtx c{page, page, 0};
    const LvRect PR{L66_PX, L66_PY, L66_PX + L66_PW - 1, L66_PY + L66_PH - 1};
    if (pan) {
        if (page == LV_PG_CTL) {
            l66_ntxt = 0; lv_text_rec = l66_rec; lv_notext = 1;
            const bool built = lv_cb_pan != nullptr && lv_cb_panel_build(lv_cb_slot());
            l66_nt_tgt = 1; lv_render(l66_nt_blit, PR, lv_pg_scene, &c);
            lv_notext = 0; lv_text_rec = nullptr;
            if (built) lv_cb_panel_build(lv_cb_slot());
        } else {
            /* Re-raster at the time the glass raster was drawn (cached panels keep their raster time), text off, then
             * re-raster with text so the caches hold exactly the glass panel again. */
            const uint32_t now = lv_now;
#if LV_CYD19_LOGBOT
            if (page == LV_PG_LOGBOT) lv_now = lv_lb_rt;
            else
#endif
#if LV_MOCK_MOGOTCHIBOT
            if (page == LV_PG_MOGOTCHI) lv_now = now;
            else
#endif
#if LV_CYD17_PANEL_TERM
                lv_now = lv_c17_rt;
#else
                lv_now = now;
#endif
            l66_c17_dirty(); lv_notext = 1;
            l66_nt_tgt = 1; lv_render(l66_nt_blit, PR, lv_pg_scene, &c);
            lv_notext = 0; l66_c17_dirty();
            l66_nt_tgt = 0; lv_render(l66_nt_blit, PR, lv_pg_scene, &c);
            lv_now = now;
        }
    }
    if (art && !l66_artnt && l66_alloc) l66_artnt = (uint16_t *)l66_alloc(L66_AS * L66_AS * 2);
    if (art && l66_artnt) {
        lv_notext = 1; l66_nt_tgt = 2;
        lv_render(l66_nt_blit, LvRect{L66_AX, L66_AY, L66_AX + L66_AS - 1, L66_AY + L66_AS - 1}, lv_pg_scene, &c);
        lv_notext = 0; l66_artnt_ok = true;
    }
    l66_nt_tgt = 0;
}

/* ---- layouts ---- */
static void l66_add_ilab(int sx, int sy, int w, int h, int dx, int dy)
{
    if (dx < 0) dx = 0; if (dy < 0) dy = 0;
    if (dx + w > L66_IW) dx = L66_IW - w; if (dy + h > L66_IH) dy = L66_IH - h;
    if (l66_nilab < 32) l66_ilab[l66_nilab++] = {(int16_t)sx, (int16_t)sy, (int16_t)w, (int16_t)h, (int16_t)dx, (int16_t)dy};
}
static inline bool l66_pm(int x, int y) { return l66_pan[y * L66_PW + x] != l66_pannt[y * L66_PW + x]; }
/* rev6.4 rollout rule (pager bots): each glyph row band = one label, left anchor at round(x0 * 240/152);
 * LOGbot tab strip (panel y < 12) = three centred cells SCAN | SYS | EX.DATA. */
static void l66_layout_pager(int page)
{
    const double SX = (double)L66_IW / L66_PW, SY = (double)L66_IH / L66_PH;
    int y = 0;
    while (y < L66_PH) {
        bool any = false; for (int x = 0; x < L66_PW && !any; ++x) any = l66_pm(x, y);
        if (!any) { ++y; continue; }
        const int y0 = y; int y1 = y;
        for (;;) { int yy = y1 + 1; if (yy >= L66_PH) break; bool a2 = false; for (int x = 0; x < L66_PW && !a2; ++x) a2 = l66_pm(x, yy); if (!a2) break; y1 = yy; }
        y = y1 + 1;
        const int h = y1 - y0 + 1;
        bool col[L66_PW]; int cmin = L66_PW, cmax = -1;
        for (int x = 0; x < L66_PW; ++x) { col[x] = false; for (int r = y0; r <= y1; ++r) if (l66_pm(x, r)) { col[x] = true; break; } if (col[x]) { if (x < cmin) cmin = x; cmax = x; } }
        const int dy = l66_round((y0 + h / 2.0) * SY - h / 2.0);
#if LV_CYD19_LOGBOT
        if (page == LV_PG_LOGBOT && y0 + L66_PY < 232) {
            static const int A[3] = {6, 36, 104}, B[3] = {6 + 4 * 6 - 1, 36 + 3 * 6 - 1, 104 + 7 * 6 - 1};
            for (int k = 0; k < 3; ++k) {
                int a = -1, b = -1; for (int x = A[k] - 1; x <= B[k] + 1 && x < L66_PW; ++x) if (x >= 0 && col[x]) { if (a < 0) a = x; b = x; }
                if (a < 0) continue;
                const int w = b - a + 1;
                l66_add_ilab(a, y0, w, h, l66_round((a + w / 2.0) * SX - w / 2.0), dy);
            }
            continue;
        }
#endif
        const int w = cmax - cmin + 1;
        l66_add_ilab(cmin, y0, w, h, l66_round(cmin * SX), dy);
    }
}
/* rev5 rule (CONTROLbot): each label keeps its offset to the nearest edge of its own cell (bar / button / value box),
 * or stays centred, inside the stretched cell. */
static void l66_dspan(const uint8_t *m, int n, int a, int b, int *d0, int *d1)
{
    *d0 = -1; *d1 = -1;
    for (int i = 0; i < n; ++i) { if (m[i] == a && *d0 < 0) *d0 = i; if (m[i] == b) *d1 = i; }
}
static void l66_layout_ctl(void)
{
    struct C { int x0, y0, x1, y1; };
    C cells[16]; int nc = 0;
    cells[nc++] = {1, 1, 68, 22}; cells[nc++] = {1, 24, 68, 45}; cells[nc++] = {1, 47, 68, 68};                 /* BAR1-3 */
    cells[nc++] = {71, 1, 109, 34}; cells[nc++] = {112, 1, 150, 34}; cells[nc++] = {71, 36, 150, 69};           /* RECAL ROTATE EXIT */
    cells[nc++] = {116 + 3 - 45, 221 + 12 - 220, 116 + 3 + 33 - 1 - 45, 221 + 12 + 19 - 1 - 220};                /* RECAL inner */
    cells[nc++] = {157 + 3 - 45, 221 + 12 - 220, 157 + 3 + 33 - 1 - 45, 221 + 12 + 19 - 1 - 220};                /* ROTATE inner */
    cells[nc++] = {116 + 3 - 45, 256 + 12 - 220, 116 + 3 + 74 - 1 - 45, 256 + 12 + 19 - 1 - 220};                /* EXIT inner */
    for (int i = 0; i < l66_ntxt; ++i) {   /* CONTRST value badge (lv_cb_bar box = true): {vx-1, ty-1} .. {vx+vw, ty+7} */
        const L66Txt &t = l66_txt[i]; const int rx = t.x - L66_PX, ry = t.y - L66_PY;
        const int w = 6 * t.n - 1;
        if (ry == 221 + 3 - L66_PY && rx > 1 + 3 && rx + w - 1 <= 68 && nc < 16) cells[nc++] = {rx - 1, ry - 1, rx + w, ry + 7};   /* BAR1 value only */
    }
    for (int i = 0; i < l66_ntxt; ++i) {
        const L66Txt &t = l66_txt[i];
        const int rx = t.x - L66_PX, ry = t.y - L66_PY, w = 6 * t.n - 1, h = 7;
        int best = -1; long ba = 0;
        for (int k = 0; k < nc; ++k) {
            const C &c = cells[k];
            if (rx < c.x0 || ry < c.y0 || rx + w - 1 > c.x1 || ry + h - 1 > c.y1) continue;
            const long ar = (long)(c.x1 - c.x0 + 1) * (c.y1 - c.y0 + 1);
            if (best < 0 || ar < ba) { best = k; ba = ar; }
        }
        C c = best >= 0 ? cells[best] : C{0, 0, L66_PW - 1, L66_PH - 1};
        const int dl = rx - c.x0, dr = c.x1 - (rx + w - 1), dt = ry - c.y0, db = c.y1 - (ry + h - 1);
        int DX0, DX1, DY0, DY1;
        l66_dspan(L66_I240, L66_IW, c.x0, c.x1, &DX0, &DX1); l66_dspan(L66_I135, L66_IH, c.y0, c.y1, &DY0, &DY1);
        int px, py;
        if (abs(dl - dr) <= 1) px = (DX0 + DX1 + 1 - w) / 2; else if (dl < dr) px = DX0 + dl; else px = DX1 - dr - w + 1;
        if (abs(dt - db) <= 1) py = (DY0 + DY1 + 1 - h) / 2; else if (dt < db) py = DY0 + dt; else py = DY1 - db - h + 1;
        /* rev6.8b MOCK (Mobandy 2026-12-11 9:23 AM ET: "Bring the texts down so they aren't touching the edge of the button"):
         * a label whose top sits 1 px under its cell's 2 px top border (dt == 3 in the portrait cell) moves DOWN 2 px, so the gap
         * to the border is 3 px. x, font, size, colour unchanged. CONTROLbot panel only (this layout). */
        if (dt == 3) py += 2;
        l66_add_ilab(rx, ry, w, h, px, py);
    }
}
/* rev6.6 face labels: text-free art scaled, each glyph band pasted 1:1 at (bx[x0], round((y0 + h/2) * 148/135 - h/2)). */
static void l66_layout_face(void)
{
    l66_nflab = 0;
    if (!l66_artnt_ok) return;
    const double S = 148.0 / 135.0;
    int y = 0;
    auto dm = [](int x, int yy) { return l66_art(x, yy) != l66_artnt[yy * L66_AS + x]; };
    while (y < L66_AS) {
        bool any = false; for (int x = 0; x < L66_AS && !any; ++x) any = dm(x, y);
        if (!any) { ++y; continue; }
        const int y0 = y; int y1 = y;
        for (;;) { int yy = y1 + 1; if (yy >= L66_AS) break; bool a2 = false; for (int x = 0; x < L66_AS && !a2; ++x) a2 = dm(x, yy); if (!a2) break; y1 = yy; }
        y = y1 + 1;
        int x0 = L66_AS, x1 = -1;
        for (int x = 0; x < L66_AS; ++x) for (int r = y0; r <= y1; ++r) if (dm(x, r)) { if (x < x0) x0 = x; if (x > x1) x1 = x; break; }
        const int h = y1 - y0 + 1, w = x1 - x0 + 1;
        int dx = 0; while (dx < L66_NS && L66_AX121[dx] < x0) ++dx;   /* = bx[x0], first interior column of source column x0 */
        const int dy = l66_round((y0 + h / 2.0) * S - h / 2.0);
        if (l66_nflab < 8) l66_flab[l66_nflab++] = {(int16_t)x0, (int16_t)y0, (int16_t)w, (int16_t)h, (int16_t)dx, (int16_t)dy};
    }
}

/* rev6.8: face leads = lv_cb_reink role 4 of the selected CONTROLbot theme at x 120 (rev6.2 sampling), the 1 px shade = nearest RGB565
 * of round(0.62 x ink) in RGB888 (the rev6.7 mock's to565). */
static uint16_t l66_shade565(uint16_t v)
{
    static const uint8_t bits[3] = {5, 6, 5}; const int sh[3] = {11, 5, 0}; uint16_t o = 0;
    for (int ch = 0; ch < 3; ++ch) {
        const int n = bits[ch], l = (v >> sh[ch]) & ((1 << n) - 1), e = n == 5 ? (l << 3) | (l >> 2) : (l << 2) | (l >> 4);
        const int t = l66_round(e * 0.62); int best = 0, bd = 1 << 20;
        for (int k = 0; k < (1 << n); ++k) { const int ek = n == 5 ? (k << 3) | (k >> 2) : (k << 2) | (k >> 4), dd = ek > t ? ek - t : t - ek; if (dd < bd) { bd = dd; best = k; } }
        o |= (uint16_t)(best << sh[ch]);
    }
    return o;
}
static bool l66_leads_update(void)
{
    const int slot = lv_cb_slot();
    if (slot == l66_lead_slot) return false;
    l66_lead_slot = slot;
    const int save = lv_cb_g_t; lv_cb_g_t = LV_CB_REINK_T[slot];
    uint16_t ink[7];
    for (int k = 0; k < 7; ++k) ink[k] = lv_cb_reink(4, 0, 120, L66C_LEAD_PY[k], 120, L66C_LEAD_PY[k]);
    lv_cb_g_t = save;
    bool ch = false;
    for (int i = 0; i < L66C_NL; ++i) {
        const uint8_t k = L66C_LK[i]; const uint16_t v = (k & 0x80) ? l66_shade565(ink[k & 7]) : ink[k & 7];
        if (l66_chv[L66C_LV[i]] != v) { l66_chv[L66C_LV[i]] = v; ch = true; }
    }
    return ch;
}

/* Run once per frame on HOME after the UI drew. Returns the dirty mask it consumed. */
static uint8_t l66_update(int page, bool settled)
{
    if (!settled || !l66_face) return 0;
    if (l66_leads_update()) l66_dirty |= L66_D_TPL;
    const uint8_t d = l66_dirty;
    l66_dirty = 0;
#if LV_MOCK_MOGOTCHIBOT
    const bool mog = page == LV_PG_MOGOTCHI;
#else
    const bool mog = false;
#endif
    if (!mog) { l66_artnt_ok = false; if (l66_artnt) { free(l66_artnt); l66_artnt = nullptr; } }   /* only MOGOTCHIbot has face text */
    if ((d & L66_D_PAN) || (mog && (d & L66_D_FACE))) l66_notext_pass(page, (d & L66_D_PAN) != 0, mog && (d & L66_D_FACE));
    if (d & L66_D_PAN) { l66_nilab = 0; if (page == LV_PG_CTL) l66_layout_ctl(); else l66_layout_pager(page); }
    if (d & L66_D_FACE) { if (mog) l66_layout_face(); else l66_nflab = 0; }
    if (d & L66_D_BAN) { LvTickCtx c{1, 318}; LvBand B{l66_ban, 1, 1, 318, 23}; lv_scene_ticker(B, &c); }
    return d;
}

/* ---- rows ---- */
static void l66_ext_row(int y, uint16_t *o, int page)
{
    memcpy(o, &L66_TPL[y * L66_EW], L66_EW * 2);
    for (int i = L66C_DROW[y]; i < L66C_DROW[y + 1]; ++i) o[L66C_DX[i]] = l66_chv[i];   /* rev6.8: themed chrome */
    if (y >= 1 && y <= 23) memcpy(o + 1, &l66_ban[(y - 1) * 318], 318 * 2);
    if (y < L66_WY || y >= L66_WY + L66_WS) return;
    if (page == LV_PG_CTL) {
        const uint16_t *fr = &l66_face[L66_F148[y - L66_WY] * L66_FS];
        for (int i = 0; i < L66_WS; ++i) o[L66_WX + i] = fr[L66_F148[i]];
        return;
    }
    if (y < L66_NY || y >= L66_NY + L66_NS) return;
    const int j = y - L66_NY, sj = L66_AY121[j];
    for (int i = 0; i < L66_NS; ++i) o[L66_NX + i] = l66_artn(L66_AX121[i], sj);
    for (int k = 0; k < l66_nflab; ++k) {
        const L66Lab &L = l66_flab[k];
        if (j < L.dy || j >= L.dy + L.h) continue;
        const int sy = L.sy + (j - L.dy);
        for (int c = 0; c < L.w; ++c) { const uint16_t s = l66_art(L.sx + c, sy); if (s != l66_artnt[sy * L66_AS + L.sx + c]) o[L66_NX + L.dx + c] = s; }
    }
}
static void l66_int_row(int y, uint16_t *o)
{
    const uint16_t *r = &l66_pannt[L66_I135[y] * L66_PW];
    for (int x = 0; x < L66_IW; ++x) o[x] = r[L66_I240[x]];
    for (int k = 0; k < l66_nilab; ++k) {
        const L66Lab &L = l66_ilab[k];
        if (y < L.dy || y >= L.dy + L.h) continue;
        const int sy = L.sy + (y - L.dy);
        for (int c = 0; c < L.w; ++c) { const int i = sy * L66_PW + L.sx + c; if (l66_pan[i] != l66_pannt[i]) o[L.dx + c] = l66_pan[i]; }
    }
}
