/* fw-3locks-1116: CONTROLbot v6 ticker tint (LOCKED a87fe22 / 585810c, v6-cyd-ticker/sim/cyd_ticker.cpp).
 * set_tint_colors + lv_scene_ticker_tint are the lock sim's 1:1 port of the firmware lv_scene_ticker: same geometry, motion and
 * text; only the colours come from the selected theme. Alert = the firmware red flash, untinted, on every theme. The lock sim's
 * selftest proves the tint path with the firmware palette is pixel-identical to the verbatim lv_scene_ticker. Included from
 * lv_core.h just before lv_scene_ticker. */
#pragma once
#ifndef LV_CB_TICKER_ALL
#define LV_CB_TICKER_ALL 0   /* fw-3locks default 0: keeps every other locked screen (and the BOTpheus amber banner) pixel-identical at the default theme; 1 = the theme carries into the top banner on every CYD screen (LOCK.md); 0 = only on CONTROLbot */
#endif
static uint32_t lv_cb_g_bg, lv_cb_g_stripe_a, lv_cb_g_stripe_b, lv_cb_g_ink, lv_cb_g_shadow = 0x200000;
static int lv_cb_lum(uint32_t c) { const int r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255; return (r * 3 + g * 6 + b) / 10; }
static uint32_t lv_cb_dark_shade(uint32_t c) { uint32_t o = 0; for (int sh = 0; sh <= 16; sh += 8) o |= (uint32_t)(((c >> sh) & 255) * 40 / 100) << sh; return o; }
/* == cyd_ticker.cpp set_tint_colors(theme, false) with theme_palette = this firmware's LV_ACC / LV_ACCD / LV_HDR[lv_theme]
 *    (the lock sim's SEC_* / EXT_* inks; 0..11 = the original CYD table, 12..21 = SEC 1..10, 22..25 = EXT 12..15). */
static void lv_cb_tint_colors(int theme)
{
    const bool flash = lv_tk_alert && ((lv_now / 350) & 1);
    if (lv_tk_alert) {
        lv_cb_g_bg = flash ? 0x6a0000 : 0x3a0000; lv_cb_g_stripe_a = flash ? 0xff2020 : 0xe00000; lv_cb_g_stripe_b = 0xffb000;
        lv_cb_g_ink = 0xffffff; lv_cb_g_shadow = 0x200000; return;
    }
    const uint32_t acc = LV_ACC[theme], accd = LV_ACCD[theme], hdr = LV_HDR[theme];
    lv_cb_g_bg = lv_cb_dark_shade(accd);
    lv_cb_g_stripe_b = hdr;                 /* amber phase -> theme bright */
    lv_cb_g_stripe_a = acc;                 /* red phase -> theme accent */
    if (lv_cb_lum(lv_cb_g_stripe_a) - lv_cb_lum(lv_cb_g_stripe_b) < 40 && lv_cb_lum(lv_cb_g_stripe_b) - lv_cb_lum(lv_cb_g_stripe_a) < 40)
        lv_cb_g_stripe_a = lv_mix3(acc, accd, 1, 2);   /* low-contrast themes: pull the dark phase toward ACCD */
    lv_cb_g_ink = hdr;
    lv_cb_g_shadow = 0x200000;
}
/* == cyd_ticker.cpp lv_scene_ticker_tint (hunt bar first, exactly like lv_scene_ticker) */
static void lv_scene_ticker_tint(LvBand &B, int span1)
{
    const uint16_t bg = lv_hex(lv_cb_g_bg);
    b_fill(B, B.x0, B.y0, B.w, B.h, bg);
    const int ph = (int)(lv_now / 40);
    for (int y = B.y0; y < B.y0 + B.h; ++y) {
        if (!(y <= 3 || y >= 21)) continue;
        for (int x = B.x0; x < B.x0 + B.w; ++x) {
            const bool red = (((x + (y <= 3 ? y : -y) + ph) / 5) & 1);
            b_pix(B, x, y, red ? lv_hex(lv_cb_g_stripe_a) : lv_hex(lv_cb_g_stripe_b));
        }
    }
    const int tx = span1 + 1 - lv_tk_off;
#ifndef LV_MOCK_NEON_BANNER
#define LV_MOCK_NEON_BANNER 1   /* mock branch backup/cyd-neon-banner-2026-12-02; 0 = stock shadow+ink text */
#endif
#if LV_MOCK_NEON_BANNER
    /* Neon tube: bright core + soft accent halo. Color = live LV_ACC (split themes use their accent, never the
     * second-color HDR). Plate / stripes / font / position / scroll speed unchanged. Alert stays white-hot. */
    {
        const uint32_t acc = lv_tk_alert ? 0xffffffu : LV_ACC[lv_theme];
        const uint16_t glow = lv_hex(acc);
        const uint16_t core = lv_lift(glow, 6);
        const int wave = (int)(lv_now % 480);
        const int tri = wave < 240 ? wave : 480 - wave;
        const int gk = 6 + (tri * 2) / 240;   /* 6..8, ~480 ms breathe; does not touch lv_tk_off / lv_speed */
        b_text_neon(B, tx, 5, lv_tk_msg, glow, core, 2, gk);
    }
#else
    const uint16_t ink = lv_hex(lv_cb_g_ink);
    b_text(B, tx + 1, 6, lv_tk_msg, lv_hex(lv_cb_g_shadow), 2);
    b_text(B, tx, 5, lv_tk_msg, ink, 2);
#endif
}
/* the tinted banner is final colour (the lock renders it with no per-pixel theme re-ink): bypass lv_blit_theme for it */
static bool lv_cb_tint_active(void);
