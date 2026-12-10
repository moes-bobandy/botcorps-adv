#pragma once
/*
 * lv_draw - band renderer for the cyd_livescan overlays (portable: firmware + host sim).
 * An overlay region is drawn as horizontal bands into one RGB565 buffer (native
 * endian) and handed to blit(); nothing outside the region is touched, so the
 * LOCKED clip around it is never redrawn and a region repaint does not flicker.
 */
#include <stdint.h>
#include <string.h>
#include "lv_font.h"
#include "lv_icons.h"

typedef void (*lv_blit_fn)(int x, int y, int w, int h, const uint16_t *px);

#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
static int lv_band_rows = 24;
#define LV_BAND_PX (240 * lv_band_rows)
/* v1.2.11 (Mobandy 2026-11-20 "Lets get it done properly"): ping-pong bands. When lv_band_pp is set, lv_bandbuf holds
 * TWO bands of lv_band_rows; lv_render draws band N+1 into one half while the panel DMA still reads band N from the
 * other. lv_band_zc is true only inside lv_render's own blit (the band is final and never read again), so the panel
 * may byte-swap it in place and DMA straight from it. lv_band_drain waits for the last transfer before lv_render
 * returns, so every other user of lv_bandbuf (scratch rows between frames) still sees an idle buffer. */
static bool lv_band_pp = false, lv_band_zc = false;
static void (*lv_band_drain)(void) = nullptr;
#else
#ifndef LV_HOST_BAND_ROWS
#define LV_HOST_BAND_ROWS 24
#endif
#define LV_BAND_PX (240 * LV_HOST_BAND_ROWS)
#endif
struct LvBand { uint16_t *px; int x0, y0, w, h; };
#ifdef LV_LAND66
/* Adv landscape rev6.6 (lv_land66.h): 1 = glyph painters draw nothing (text-free panel / face pass); lv_text_rec sees every
 * CONTROLbot panel label (x, y, text) while it is set. Both idle (0 / nullptr) = v1.2.37 behaviour. */
static int lv_notext = 0;
static void (*lv_text_rec)(int x, int y, const char *s) = nullptr;
#endif

static inline uint16_t lv_rgb(uint8_t r, uint8_t g, uint8_t b) { return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)); }
static inline uint16_t lv_hex(uint32_t v) { return lv_rgb((uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v); }
static inline uint16_t lv_dim(uint16_t c, int num, int den)
{
    int r = (c >> 11) * num / den, g = ((c >> 5) & 63) * num / den, b = (c & 31) * num / den;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

static inline void b_fill(LvBand &B, int x, int y, int w, int h, uint16_t c)
{
    int x0 = x > B.x0 ? x : B.x0, y0 = y > B.y0 ? y : B.y0;
    int x1 = x + w < B.x0 + B.w ? x + w : B.x0 + B.w, y1 = y + h < B.y0 + B.h ? y + h : B.y0 + B.h;
    for (int yy = y0; yy < y1; ++yy) {
        uint16_t *p = B.px + (yy - B.y0) * B.w + (x0 - B.x0);
        for (int xx = x0; xx < x1; ++xx) *p++ = c;
    }
}
static inline void b_pix(LvBand &B, int x, int y, uint16_t c)
{
    if (x >= B.x0 && x < B.x0 + B.w && y >= B.y0 && y < B.y0 + B.h) B.px[(y - B.y0) * B.w + (x - B.x0)] = c;
}
/* v1.2.11 speed: true when rows ya..yb (inclusive) touch this band. Every scene runs once per band and its
 * primitives clip per pixel, so a primitive wholly outside the band is skipped (it would draw nothing). */
static inline int lv_ifloor(float v) { const int i = (int)v; return (float)i > v ? i - 1 : i; }   /* v1.2.11: == (int)floorf(v) for |v| < 2^31, no libm call */
static inline bool b_yhit(const LvBand &B, int ya, int yb) { return yb >= B.y0 && ya < B.y0 + B.h; }
static inline int b_ylo(const LvBand &B, int y) { return y > B.y0 ? y : B.y0; }             /* first row to visit */
static inline int b_yhi(const LvBand &B, int y) { return y < B.y0 + B.h - 1 ? y : B.y0 + B.h - 1; }   /* last row to visit */
static inline void b_frame(LvBand &B, int x, int y, int w, int h, uint16_t c)
{
    b_fill(B, x, y, w, 1, c); b_fill(B, x, y + h - 1, w, 1, c); b_fill(B, x, y, 1, h, c); b_fill(B, x + w - 1, y, 1, h, c);
}
/* glcd 5x7, advance 6*s. Returns end x. */
static inline int b_text(LvBand &B, int x, int y, const char *s, uint16_t c, int sc = 1)
{
    for (; *s; ++s, x += 6 * sc) {
        int ch = (uint8_t)*s; if (ch < 0x20 || ch > 0x7e) ch = '?';
        if (x >= B.x0 + B.w || x + 5 * sc <= B.x0 || y >= B.y0 + B.h || y + 8 * sc <= B.y0) continue;
        const uint8_t *g = LV_GLCD + (ch - 0x20) * 5;
        for (int cx = 0; cx < 5; ++cx)
            for (int cy = 0; cy < 8; ++cy)
                if (g[cx] >> cy & 1) { if (sc == 1) b_pix(B, x + cx, y + cy, c); else b_fill(B, x + cx * sc, y + cy * sc, sc, sc, c); }
    }
    return x;
}
/* 3x5 caps, advance 4. */
static inline int b_text35(LvBand &B, int x, int y, const char *s, uint16_t c)
{
    for (; *s; ++s, x += 4) {
        int ch = (uint8_t)*s; if (ch < 0x20 || ch > 0x7e) ch = '?';
        if (y >= B.y0 + B.h || y + 5 <= B.y0) continue;   /* v1.2.11 speed: glyph rows outside the band */
        const uint16_t g = LV_F35[ch - 0x20];
        for (int k = 0; k < 15; ++k) if (g >> (14 - k) & 1) b_pix(B, x + k % 3, y + k / 3, c);
    }
    return x;
}
static inline int lv_w35(const char *s) { return (int)strlen(s) * 4 - 1; }
static inline void b_icon(LvBand &B, int x, int y, int id, int num = 1, int den = 1)
{
    if (id < 0 || id >= LV_IC_N) return;
    if (y >= B.y0 + B.h || y + 16 <= B.y0) return;
    for (int r = 0; r < 16; ++r)
        for (int k = 0; k < 16; ++k) {
            const char ch = LV_ICON_ART[id][r][k];
            if (ch == '.') continue;
            uint16_t c = lv_icon_ink(id, ch);
            if (num != den) c = lv_dim(c, num, den);
            b_pix(B, x + k, y + r, c);
        }
}

struct LvRect { int16_t x0, y0, x1, y1; };  /* inclusive */
static inline bool lv_in(const LvRect &r, int x, int y) { return x >= r.x0 && x <= r.x1 && y >= r.y0 && y <= r.y1; }

/* brighten toward white by k/8 (press flash) */
static inline uint16_t lv_lift(uint16_t c, int k)
{
    int r = c >> 11, g = (c >> 5) & 63, b = c & 31;
    r += (31 - r) * k / 8; g += (63 - g) * k / 8; b += (31 - b) * k / 8;
    return (uint16_t)((r << 11) | (g << 5) | b);
}
static inline uint16_t lv_boost(uint16_t c, int num, int den) /* scale up, clamp */
{
    int r = (c >> 11) * num / den, g = ((c >> 5) & 63) * num / den, b = (c & 31) * num / den;
    if (r > 31) r = 31; if (g > 63) g = 63; if (b > 31) b = 31;
    return (uint16_t)((r << 11) | (g << 5) | b);
}
template <int N> static inline uint16_t lv_mix_n(uint16_t a, uint16_t b, int k)   /* perf-all 2026-11-21: lv_mix with a constant divisor */
{   /* same C truncating division, so the same result; the compiler turns /N into shifts with the sign fix-up */
    const int r = (a >> 11) + (((b >> 11) - (a >> 11)) * k) / N, g = ((a >> 5) & 63) + ((((b >> 5) & 63) - ((a >> 5) & 63)) * k) / N,
              bl = (a & 31) + (((b & 31) - (a & 31)) * k) / N;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}
static inline uint16_t lv_mix(uint16_t a, uint16_t b, int k, int n) /* a -> b by k/n */
{
    if (n == 256) return lv_mix_n<256>(a, b, k);   /* perf-all: the alpha blends (/256), Gibson glows (/8), ramps (/64) */
    if (n == 8) return lv_mix_n<8>(a, b, k);
    if (n == 64) return lv_mix_n<64>(a, b, k);
    const int r = (a >> 11) + (((b >> 11) - (a >> 11)) * k) / n, g = ((a >> 5) & 63) + ((((b >> 5) & 63) - ((a >> 5) & 63)) * k) / n,
              bl = (a & 31) + (((b & 31) - (a & 31)) * k) / n;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}
/* MOCK only (backup/cyd-neon-banner-2026-12-02): neon halo around the same 5x7 glyphs b_text draws.
 * Same advance and clip. glow = live theme accent, core = lifted accent (bright tube).
 * gk = 1..8 faint flicker gain (callers modulate this; scroll timing is untouched).
 * Radius-2 max-stamp into a band-sized alpha pad, then one mix onto the already-drawn plate, then the core fill.
 * Does not paint outside the band. */
static inline int b_text_neon(LvBand &B, int x, int y, const char *s, uint16_t glow, uint16_t core, int sc, int gk)
{
    if (sc < 1) sc = 1;
    if (gk < 1) gk = 1;
    if (gk > 8) gk = 8;
    if (B.w <= 0 || B.h <= 0 || B.w > 240 || B.h > 24) return b_text(B, x, y, s, core, sc);
    static uint8_t A[240 * 24];   /* v1.2.35: 5,760 B (was 240x32 = 7,680). Banner bands are lv_band_rows=24; same pixels. */
    memset(A, 0, (size_t)B.w * (size_t)B.h);
    auto stamp = [&](int px, int py, uint8_t a) {
        if ((unsigned)(px - B.x0) >= (unsigned)B.w || (unsigned)(py - B.y0) >= (unsigned)B.h) return;
        uint8_t &c = A[(py - B.y0) * B.w + (px - B.x0)];
        if (a > c) c = a;
    };
    const int x_start = x;
    for (const char *p = s; *p; ++p, x += 6 * sc) {
        int ch = (uint8_t)*p; if (ch < 0x20 || ch > 0x7e) ch = '?';
        if (x >= B.x0 + B.w + 2 || x + 5 * sc + 2 <= B.x0 || y >= B.y0 + B.h + 2 || y + 8 * sc + 2 <= B.y0) continue;
        const uint8_t *g = LV_GLCD + (ch - 0x20) * 5;
        for (int cx = 0; cx < 5; ++cx)
            for (int cy = 0; cy < 8; ++cy) {
                if (!((g[cx] >> cy) & 1)) continue;
                const int x0 = x + cx * sc, y0 = y + cy * sc;
                for (int dy = -2; dy < sc + 2; ++dy)
                    for (int dx = -2; dx < sc + 2; ++dx) {
                        if (dx >= 0 && dx < sc && dy >= 0 && dy < sc) continue;
                        const int qx = dx < 0 ? -dx : (dx >= sc ? dx - (sc - 1) : 0);
                        const int qy = dy < 0 ? -dy : (dy >= sc ? dy - (sc - 1) : 0);
                        const int d2 = qx * qx + qy * qy;
                        uint8_t a = 0;
                        if      (d2 == 1) a = 14;
                        else if (d2 == 2) a = 11;
                        else if (d2 == 4) a = 8;
                        else if (d2 == 5) a = 5;
                        else if (d2 == 8) a = 3;
                        else continue;
                        a = (uint8_t)((a * gk + 4) / 8);
                        if (a) stamp(x0 + dx, y0 + dy, a);
                    }
            }
    }
    for (int row = 0; row < B.h; ++row) {
        uint8_t *ap = A + row * B.w;
        uint16_t *pp = B.px + row * B.w;
        for (int col = 0; col < B.w; ++col)
            if (ap[col]) pp[col] = lv_mix(pp[col], glow, ap[col], 16);
    }
    return b_text(B, x_start, y, s, core, sc);
}
/* perf-all 2026-11-21: lroundf without the libm call (round half away from zero, the same value for |v| < 2^31). */
static inline long lv_lroundf(float v) { long i = (long)v; const float d = v - (float)i; if (d >= 0.5f) ++i; else if (d <= -0.5f) --i; return i; }

/* Press highlight (hit-list item 5): brighten the element's OWN artwork ~35 % with its hue kept. Pure scale while
 * the brightest channel has headroom (gold 181,146,82 -> 244,197,111: the ramp stays a ramp, never flattened);
 * once a channel would clip, scale to full and lift the rest toward white by what is left of the 35 %.
 * Near-black pixels (board / box background, max channel < 12/63) are left alone, so there is no haze. */
static inline uint16_t lv_hi(uint16_t c)
{
    int r = (c >> 11) << 1, g = (c >> 5) & 63, b = (c & 31) << 1;   /* all on a 0..63 scale */
    const int mx = r > g ? (r > b ? r : b) : (g > b ? g : b);
    if (mx < 12) return c;
    if (mx * 27 <= 63 * 20) { r = r * 27 / 20; g = g * 27 / 20; b = b * 27 / 20; }
    else {
        const int rem = mx * 27 - 63 * 20;   /* left-over lift, over 1260 */
        r = r * 63 / mx; g = g * 63 / mx; b = b * 63 / mx;
        r += (63 - r) * rem / 1260; g += (63 - g) * rem / 1260; b += (63 - b) * rem / 1260;
    }
    r = (r + 1) >> 1; b = (b + 1) >> 1;
    if (r > 31) r = 31; if (g > 63) g = 63; if (b > 31) b = 31;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

/* Press flash: whatever renders inside lv_flash_r (overlays, live-tinted clip art, BACKbot) is lifted toward
 * brightened by lv_hi for ~130 ms after a tap (artwork only, no haze). No border is ever drawn. */
static LvRect lv_flash_r = {0, 0, -1, -1};
#define LV_FLASH_LIFT 4

/* Render region r band by band through scene(B, ctx). */
typedef void (*lv_scene_fn)(LvBand &B, void *ctx);
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
static uint16_t *lv_bandbuf = nullptr; // allocated once before the first render
#else
static uint16_t lv_bandbuf[LV_BAND_PX];
#endif
static inline void lv_flash_band(LvBand &B)
{
    const LvRect &f = lv_flash_r;
    const int x0 = f.x0 > B.x0 ? f.x0 : B.x0, x1 = f.x1 < B.x0 + B.w - 1 ? f.x1 : B.x0 + B.w - 1;
    const int y0 = f.y0 > B.y0 ? f.y0 : B.y0, y1 = f.y1 < B.y0 + B.h - 1 ? f.y1 : B.y0 + B.h - 1;
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) { uint16_t &p = B.px[(y - B.y0) * B.w + (x - B.x0)]; p = lv_hi(p); }
}
/* v1.2.10 (Dojo fix): called after every band is pushed. lv_ui.cpp sets it to read the touch panel between
 * bands while the Dojo renders (its frame is long on the CYD); nullptr = nothing, as before. Never draws. */
static void (*lv_band_hook)(void) = nullptr;
static inline void lv_render(lv_blit_fn blit, const LvRect &r, lv_scene_fn scene, void *ctx)
{
    const int w = r.x1 - r.x0 + 1, h = r.y1 - r.y0 + 1;
    if (w <= 0 || h <= 0) return;
    int rows = LV_BAND_PX / w; if (rows > h) rows = h;
    int k = 0;
    for (int y = r.y0; y <= r.y1; y += rows) {
        const int bh = (y + rows - 1 <= r.y1) ? rows : r.y1 - y + 1;
        uint16_t *buf = lv_bandbuf;
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
        if (lv_band_pp) buf += (k & 1) * LV_BAND_PX;
        lv_band_zc = true;
#endif
        ++k;
        LvBand B{buf, r.x0, y, w, bh};
        scene(B, ctx);
        if (lv_flash_r.x1 >= lv_flash_r.x0) lv_flash_band(B);
        blit(r.x0, y, w, bh, buf);
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
        lv_band_zc = false;
#endif
        if (lv_band_hook) lv_band_hook();
    }
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
    if (lv_band_drain) lv_band_drain();
#endif
    (void)k;
}
