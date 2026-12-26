#pragma once
/*
 * lv_core - cyd_livescan UI (portable: firmware src/live/lv_ui.cpp + host sim tools/livescan/sim_live.cpp).
 *
 * v1.2.28: no LOCKED clip plays any more. The old clip screens (BOOTbot, old GIBSONbot home, old TERMINALbot, old
 * SCANbot, old CONTROLbot), the TTY keyboard page, the Device Glossary and HOT COLD HUNT are physically removed, with
 * the live clip blob, the clip player, its masks / tints and the port layer. Every screen left draws itself: CALbot,
 * the big-bot pager home (LOGbot / BOTpheus / GIBSON / CONTROLbot / TERMINALbot / HACKbot), the GIBSON radar, the
 * Dojo, HACKbot DOWNLOAD and the G2 TERMINALbot typist.
 * Radios go through LvRadio: one radio at a time (WiFi scan, then radio off, then BLE scan, then BLE
 * deinit), never both.
 */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
/* v1.2.28: the inflate hook + its LK_INFL_CAP work buffer that the CONTROLbot strips and the pager decode use
 * (was src/lock/lock_core.h; the clip player and the live clip blob are removed). */
#define LK_INFL_CAP 16384u
typedef int (*lk_inflate_fn)(const uint8_t *src, uint32_t len, uint8_t *dst, uint32_t cap);
struct LkIo {
    lk_inflate_fn inflate;
    uint8_t *buf; /* LK_INFL_CAP bytes */
};
#include "lv_draw.h"
#include "lv_build_3locks.h"   /* fw-3locks-1116: CONTROLbot v6 + BOTpheus EB3 + HACKbot game switches */

#ifdef BOTCORPS_BUILD_ID
#define LV_VERSION "cyd-livescan v1.2.39 " BOTCORPS_BUILD_ID   /* v1.2.32: RADARbot page (real RSSI) + MOGOTCHIbot pet page (real Wi-Fi food) in the ATTACKbot slot, banner Stripe Slot back removed everywhere (left pin strip is Back on the pager sub-screens). v1.2.31: pin strips scroll the pager (arrow chips removed) + GIBSON tower-forward typed tower list + HUNT folder thermometer meter, hunt bar off the banner. v1.2.30: GIBSON radar frame cost (lock fly-in / folders) + touch read per band on the radar. v1.2.29: CONTROLbot is the post-CALbot start page (LV_PG_DEFAULT). v1.2.28: v1.2.27 with the unreachable screens physically removed (no clip blob, no TTY / glossary / HOT COLD HUNT / old TERM / old SCAN). v1.2.27: v1.2.26 + lossless flash packs (glossary layers, TERMINALbot no-rain colours). v1.2.26: LOGbot log subscreen, home order, CONTROLbot panel + EXIT, GIBSONbot size, LOGbot lag. v1.2.22: v1.2.21 + theme refresh (CYBER TEAL / VAPOR GRID / AMBER CRT in place of NEON GRAPE / CIRCUIT / SONAR, + SUNSET / TRON / ACID GRID, VAPOR GRID default, pager pips follow the theme) */
#else
#define LV_VERSION "cyd-livescan v1.2.39"
#endif

/* ---------- finds ---------- */
enum { LV_K_WIFI = 0, LV_K_BLE = 1 };
struct LvFind {
    char name[33];
    uint8_t mac[6];
    int8_t rssi;
    uint8_t ch;      /* WiFi channel */
    uint8_t auth;    /* WiFi wifi_auth_mode_t */
    uint8_t kind;    /* LV_K_* */
    uint16_t mfg;    /* BLE company id, 0xFFFF none */
    uint8_t apple;   /* Apple continuity type (mfg data byte 2), 0 none */
    uint16_t svc;    /* first 16-bit service UUID of interest, 0 none */
    uint8_t icon;    /* LvIcon */
    uint8_t alert;   /* matched the last hunt */
};
/* Background engine (BG STYLE / BG COLOR on the RAIN / RAIN COL chips, NVS lkbgs / lkbgc): DISABLED 2026-10-31 12:02 ET
 * (Mobandy: "get rid of the background changing ui for the gibson scan", "no extra background on the scan screen").
 * Kept in the source but compiled out: with 0 the radar, the CTL chips and NVS are exactly as in 7ecb753. */
#ifndef LV_BG_ENGINE
#define LV_BG_ENGINE 0
#endif
/* CONTROLbot value boxes (theme / focus names, BG MOTION and the 7 per-chip value badges): REMOVED 2026-10-31 12:04 ET
 * (Mobandy: "get rid of the blocks of changing text not redesign all the chips"). With 0 those rects are no longer masked
 * or overdrawn, so the locked CTL clip shows its own pixels there; chips, positions and taps are unchanged. */
#ifndef LV_CTL_VALUEBOX
#define LV_CTL_VALUEBOX 0
#endif
/* WiFi / BLE bot identity colours — fixed, not theme-tinted (Mobandy 2026-10-31 12:06 ET:
 * "Make WiFi bot orange and Bluetooth bot blue"). Distinct from SCANbot gold. */
#ifndef LV_WIFI_COL
#define LV_WIFI_COL 0xff7a00   /* ~#FF7A00 orange */
#endif
#ifndef LV_BLE_COL
#define LV_BLE_COL  0x2f6bff   /* ~#2F6BFF blue */
#endif
/* CONTROLbot UI-selection chips redrawn as BACKbot-form overlays (Mobandy 12:05-12:07 ET:
 * "make the chips shaped like the BACKbot", "just the ui selection chips", "keep controlbot the same"). */
#ifndef LV_CTL_CHIPBOT
#define LV_CTL_CHIPBOT 0   /* 2026-10-31 12:41 ET: Mobandy rejected face/eye bots ("shape of a bot, not a fuckin bot"). 0 = original 7ecb753/4273cb8 icon art + pin frames. */
#endif
#define LV_MAXF 48

/* ---------- radio + system hooks ---------- */
struct LvRadio {
    int (*wifi_start)(void);                     /* 0 = started */
    int (*wifi_poll)(LvFind *out, int max);      /* -1 running; else count, WiFi radio already OFF */
    int (*ble_start)(uint32_t ms);
    int (*ble_poll)(LvFind *out, int max);       /* -1 running; else count, BLE stack already deinit */
    int (*deauth_start)(uint32_t ms);            /* passive promiscuous monitor, no transmit */
    int (*deauth_poll)(uint32_t *deauth, uint32_t *mgmt, uint8_t *ch); /* -1 running; else done, radio OFF */
    void (*stop)(void);                          /* abort whatever runs, radios OFF */
    void (*sys)(int what, char *out, int n);     /* 0 heap, 1 chip, 2 reset reason, 3 flash, 4 touch cal */
    void (*save_theme)(int t);
    bool (*cal_save)(const uint16_t c8[8]);     /* apply the 8-point matrix + write NVS c0..c7, cv LAST; true = saved */
    void (*set_rot)(int flip);                   /* 0 = normal (setRotation 2, USB at the bottom), 1 = flipped (rot 0); saved */
    int (*mac_load)(const char *key, uint8_t *out, int max);        /* radar IGNORE / WATCH lists (6 bytes per MAC), NVS */
    void (*mac_save)(const char *key, const uint8_t *macs, int n);
#if LV_BG_ENGINE
    void (*bg_save)(int style, int col);         /* background engine: BG STYLE 0..4 (5 = OFF) + BG COLOR 0..5, NVS lkbgs / lkbgc */
#endif
    void (*kv_save)(const char *key, uint32_t v);          /* v1.2.38: persist a small uint (MOGOTCHIbot XP mgxp) in NVS "botcorps" */
    uint32_t (*kv_load)(const char *key, uint32_t def);    /* read it back on boot; def when the key is absent */
};

/* v1.2.28 (Mobandy 2026-11-28 "Physically remove the software"): BOOT, HOME_INTRO, old TERM, old SCAN, old CTL, TTY,
 * GLOSS, GLOSS_DESC and HOT COLD HUNT are gone from the build. The screens that stay keep their v1.2.27 numbers. */
enum LvScr { LV_SC_HOME = 2, LV_SC_CAL = 7, LV_SC_RADAR = 8
#ifndef LV_DL_GAME
#define LV_DL_GAME 1   /* MOCK 1112: SCANbot game DOWNLOAD, a NEW screen (lv_scanbot_download.h); 0 = none */
#endif
#if LV_DL_GAME
             , LV_SC_DL = 12
#endif
#ifndef LV_MO_INSIDE
#define LV_MO_INSIDE 1   /* MOCK 1112: MORPHEUSbot "The Construct" inside screen (lv_inside_towers.h); undef = none */
#endif
#if LV_MO_INSIDE
             , LV_SC_MO
#endif
#ifndef LV_CT_INSIDE
#define LV_CT_INSIDE 1   /* MOCK 1112: CONTROLbot "The Grid Plant" inside screen; undef = none */
#endif
#if LV_CT_INSIDE
             , LV_SC_CT
#endif
#ifndef LV_TR_INSIDE
#define LV_TR_INSIDE 1   /* MOCK 1112: TERMINALbot "The Relay Ring" inside screen; undef = none */
#endif
#if LV_TR_INSIDE
             , LV_SC_TR
#endif
#if LV_CB
             , LV_SC_CONTROLBOT   /* fw-3locks-1116: CONTROLbot v6 (controlbot/lv_controlbot_screen.h) */
#endif
#ifndef LV_TPS_G2_ONLY
#define LV_TPS_G2_ONLY 0   /* v1.2.23: 1 = G2 is THE TERMINALbot screen (every former TERM route opens G2). v1.2.28: the old LV_SC_TERM screen and the G2 control that opened it are removed. */
#endif
#ifndef LV_CYD22_G2
#define LV_CYD22_G2 1   /* v1.2.24: no Stripe Slot back on G2; ~1s long-press exits; Var F typist is the default G2 screen; list shows LIVE/empty-state */
#endif
#ifndef LV_G2_HOLD_MS
#define LV_G2_HOLD_MS 1000   /* CYD-22: long-press hold time on G2 (ms) */
#endif
#ifndef LV_TERM_PS
#define LV_TERM_PS 1   /* MOCK 2026-11-25: TERMINALbot PowerShell + Matrix area-scan (lv_term_ps.h); 0 = none */
#endif
#if LV_TERM_PS
             , LV_SC_TPS, LV_SC_TPSB, LV_SC_TPSC, LV_SC_TPSD, LV_SC_TPSE, LV_SC_TPSF, LV_SC_TPSG, LV_SC_TPSF2, LV_SC_TPSG2
#endif
};
#ifndef LV_TPS_ON
#define LV_TPS_ON (LV_TERM_PS && (lv_scr == LV_SC_TPS || lv_scr == LV_SC_TPSB || lv_scr == LV_SC_TPSC || lv_scr == LV_SC_TPSD || lv_scr == LV_SC_TPSE || lv_scr == LV_SC_TPSF || lv_scr == LV_SC_TPSG || lv_scr == LV_SC_TPSF2 || lv_scr == LV_SC_TPSG2))
#endif
#if !(LV_TERM_PS && LV_TPS_G2_ONLY)
#error "v1.2.28: the old TERMINALbot screen is removed; G2 (LV_TERM_PS + LV_TPS_G2_ONLY) is the only TERMINALbot screen"
#endif
#define LV_SC_TERMBOT LV_SC_TPSG2   /* v1.2.23: G2 replaces old TERM as the TERMINALbot screen */

#if (LV_MO_INSIDE || LV_CT_INSIDE || LV_TR_INSIDE) && !defined(LV_RD_SKINS)
#define LV_RD_SKINS 1   /* MOCK 1112: per-bot radar re-skin (lv_rd_skin); 0 everywhere = byte-identical */
#endif
#define LV_NTHEME 12
#if LV_CB   /* fw-3locks-1116 CONTROLbot v6: 12..21 = SECURITYbot v2 themes 1..10 (themes_spec_v2.h), 22..25 = v3 NEW
              * CIRCUIT / SONAR / HOLO FOIL / DIGI CAMO (new_themes_v3.h EXT 12..15). Inks copied from those headers. 0..11 unchanged.
              * LV_NTHEME stays 12 for the locked CONTROLbot / terminal theme cycle. */
#define LV_NTHEME_ALL 35   /* v1.2.22: + 26..28 SUNSET / TRON / ACID GRID (new_themes_v3.h EXT 16..18); split-themes mock 2026-11-29: + 29..34 two-colour splits (EXT 19..24) */
#else
#define LV_NTHEME_ALL LV_NTHEME
#endif
/* Issue 2: the full original CYD THEMES[11] (src/ui/botcorps_ui.cpp) on the live screens. 0..5 keep their NVS
 * meaning (lktheme) and their LOCKED clips: GRAPE = NEON GRAPE, MAGENTA = HOT PINK, TOXIC = TOXIC, ICE = ICE,
 * ORANGE = BLAZE ORANGE; BLUE is a live-only extra (no original is a solid blue). 6..11 are the originals the
 * live UI never had: they play the ICE clip and re-ink its cyan accent pixels (lv_multi_ink) - gold, silver and
 * pink art is never cyan, so SCANbot / TERMINALbot / BACKbot keep their own colours. LV_THEME_NAME fits the
 * 31 px THEME field; LV_THEME_FULL is the original name (terminal 'theme', CONTROLbot name plate). */
#define LV_THEME_ORIG 6          /* first re-inked theme */
#define LV_THEME_BASE 3          /* ICE: the clip the re-inked themes play */
/* v1.2.22 theme refresh (Mobandy 2026-11-25 9:00 PM ET): 0 = CYBER TEAL (was NEON GRAPE), 22 = VAPOR GRID (was CIRCUIT),
 * 23 = AMBER CRT (was SONAR), 26..28 = SUNSET / TRON / ACID GRID. Theme 0 has no clip of its own any more: it plays the ICE
 * clip re-inked like 6..11, so no purple T0 frame shows. 1..5 keep their LOCKED native clips. Boot / NVS default = VAPOR GRID. */
#if LV_CB
/* v1.2.33 (Mobandy 2026-11-29): NV WHITE PHOSPHOR (14, CONTROLbot slot 3) is removed; IR WHITE-HOT (17) is the only grey theme.
 * Indexes do NOT shift (every other theme keeps its NVS number). A saved / requested 14 maps to IR WHITE-HOT. */
#define LV_THEME_GONE    14
#define LV_THEME_GONE_TO 17
static inline int lv_theme_live(int t) { return t == LV_THEME_GONE ? LV_THEME_GONE_TO : t; }
#else
static inline int lv_theme_live(int t) { return t; }
#endif
#if LV_CB
#define LV_THEME_DEFAULT 22
#else
#define LV_THEME_DEFAULT 0
#endif
static inline bool lv_native_theme(int t) { return t >= 1 && t < LV_THEME_ORIG; }   /* plays its own LOCKED clip, no re-ink */
/* Theme inks sampled from the LOCKED SCANbot/TERMINALbot clips (frame 0 of each theme loop). 6..11: the
 * originals' accents (botcorps_rgb565 of ac); on the multi themes (7..10) these four values are sentinels
 * that lv_blit_theme re-inks per pixel, so every overlay stroke follows the fade / spectrum / split. */
static const uint32_t LV_ACC[LV_NTHEME_ALL] = {0x00e0a8, 0xdd00ac, 0x92ff02, 0x00ffff, 0x345efb, 0xfd6b00, 0xffda00, 0xff24fd, 0x20fe01, 0x00fe02, 0xfe0001, 0xff0052
#if LV_CB
    , 0x0096ff, 0x8cff3c, 0xe4eef6, 0xff7a10, 0xffe000, 0xd0d4d8, 0xff5a14, 0xff1418, 0xff1e2e, 0xb050ff, 0x00e8ff, 0xffb010, 0xc9a8ff, 0x9aa36a, 0xff7a18, 0x40f0ff, 0xa8ff20
    , 0xff2ea6, 0x9a2cff, 0xff7618, 0x00c8b4, 0xffc420, 0xff20d0
#endif
};
static const uint32_t LV_ACCD[LV_NTHEME_ALL] = {0x005c44, 0x68004f, 0x4a6010, 0x00636d, 0x0e5166, 0x61480f, 0x6a5a00, 0x690d69, 0x0d690d, 0x086908, 0x690405, 0x690022
#if LV_CB
    , 0x003d69, 0x396918, 0x5d6165, 0x693206, 0x695c00, 0x55575a, 0x692508, 0x690809, 0x690c13, 0x482068, 0x3b1866, 0x683c00, 0x4f3f72, 0x3a4a2a, 0x691808, 0x0a3a5c, 0x2a6908
    , 0x681244, 0x3f1268, 0x683009, 0x005249, 0x68500d, 0x680d55
#endif
};
static const uint32_t LV_HDR[LV_NTHEME_ALL] = {0x78ffd8, 0xdc4aac, 0xb9fb4f, 0x4afffc, 0x6891ff, 0xf4b24c, 0xffe86a, 0xff6afd, 0x6aff6b, 0x6afe6c, 0xff6a6b, 0xff6a96
#if LV_CB
    , 0x66c0ff, 0xbaff8a, 0xeff5f9, 0xffaf70, 0xffec66, 0xe2e5e7, 0xff9c72, 0xff7274, 0xff787f, 0xcf96ff, 0xff78e0, 0xffe082, 0xffc2ee, 0xd8cc98, 0xffc878, 0xc0ffff, 0xe0ff88
    , 0x82a6ff, 0xbaff78, 0x788ae4, 0xffa596, 0xb88aff, 0x8cffca
#endif
};
static const uint32_t LV_FRAME[LV_NTHEME_ALL] = {0x00e0a8, 0xdf00ae, 0x92fd00, 0x00feff, 0xfd22ff, 0xfd6b00, 0xffda00, 0xff24fd, 0x20fe01, 0x00fe02, 0xfe0001, 0xff0052
#if LV_CB
    , 0x0096ff, 0x8cff3c, 0xe4eef6, 0xff7a10, 0xffe000, 0xd0d4d8, 0xff5a14, 0xff1418, 0xff1e2e, 0xb050ff, 0x00e8ff, 0xffb010, 0xc9a8ff, 0x9aa36a, 0xff7a18, 0x40f0ff, 0xa8ff20
    , 0xff2ea6, 0x9a2cff, 0xff7618, 0x00c8b4, 0xffc420, 0xff20d0
#endif
};
#if LV_CB
static bool lv_multi_theme(int t) { return (t >= 7 && t <= 10) || (t >= 13 && t <= 21) || t >= 22; }   /* + SEC NVG..PERIM, + the 4 NEW patterns */
static uint32_t lv_theme_at_cb(int t, int x, int y);   /* lv_cb_themes (below lv_theme_at) */
#else
static bool lv_multi_theme(int t) { return t >= 7 && t <= 10; }
#endif
/* the theme's ink at screen pixel (x, y), 0xRRGGBB (originals: th_ink_at / sel_ink in botcorps_ui.cpp) */
static uint32_t lv_mix3(uint32_t a, uint32_t b, int num, int den)
{
    uint32_t o = 0;
    for (int sh = 0; sh <= 16; sh += 8) { const int ca = (a >> sh) & 255, cb = (b >> sh) & 255; o |= (uint32_t)(ca + (cb - ca) * num / den) << sh; }
    return o;
}
static uint32_t lv_theme_at(int t, int x, int y)
{
    switch (t) {
    case 7: return lv_mix3(0xff24ff, 0xff8918, y, 319);                                    /* SYNTHWAVE: magenta top -> sunset orange */
    case 8: {                                                                                 /* AURORA: ice sky -> green -> violet */
        const int k = y < 40 ? 40 : y > 280 ? 280 : y;
        return k < 160 ? lv_mix3(0x00daff, 0x20ff00, k - 40, 120) : lv_mix3(0x20ff00, 0xb400ff, k - 160, 120);
    }
    case 9: { static const uint32_t H[6] = {0xff24ff, 0xff8918, 0xffda00, 0x20ff00, 0x00ffff, 0x3161ff}; return H[((x + y) / 22) % 6]; } /* PRISM */
    case 10: return ((y / 3) % 4 == 1) ? 0x00ffff : 0xff0000;                                /* GLITCH: red, cyan split bands */
    default:
#if LV_CB
        if (t >= LV_NTHEME) return lv_theme_at_cb(t, x, y);
#endif
        return LV_ACC[t];
    }
}
#if LV_CB
#include "controlbot/themes_spec_v2.h"   /* VERBATIM copy: securitybot mocks/security-color-themes-v2 (SECURITYbot Color UI v2, locked 2b79d83) */
#include "controlbot/new_themes_v3.h"    /* VERBATIM copy: controlbot-colorui-1115 v6-cyd-ticker/sim (CIRCUIT / SONAR / HOLO FOIL / DIGI CAMO) */
static uint32_t lv_theme_at_cb(int t, int x, int y) { return t < 22 ? sec_theme_at(t - 11, x, y) : ext_theme_at(t - 10, x, y); }
#endif
#define LV_PROMPT_INK 0xdd00a7
#define LV_TAN 0xb39152
#define LV_PROMPT "user@botcorps:~$"

/* ---------- geometry (native portrait 240x320, measured on the LOCKED clips) ---------- */
/* ticker = the whole top bar inside the gold rim (item 3: the crown + top-left GIBSON icon are gone; the colour
 * swatches + counter were already hidden under the old two ticker masks) */
static const LvRect LV_R_TICK = {1, 1, 238, 23};
/* v1.2.8: built-in Stripe Slot back at the LEFT END of the hazard banner.
 * Visual is banner-tall (y=1..23). Touch is 40x40 around that left end.
 * The bottom-right corner BACKbot is removed. */
static const LvRect LV_R_BANNER_BACK = {1, 1, 32, 23};
static const LvRect LV_R_BANNER_BACK_HIT = {0, 0, 39, 39};
#ifndef LV_NO_BANNER_BACK
#define LV_NO_BANNER_BACK 0   /* v1.2.32 (Mobandy 2026-11-29): 1 = no Stripe Slot back in the top-left of the banner on any screen (not drawn, no 40x40 hit);
                               * on the pager sub-screens (LOGbot / RADARbot) the LEFT pin strip is Back. 0 = v1.2.31 behaviour. */
#endif
#if LV_CT_INSIDE
#define LV_BANNER_BACK_CT (lv_scr == LV_SC_CT)
#else
#define LV_BANNER_BACK_CT 0
#endif
#if LV_TR_INSIDE
#define LV_BANNER_BACK_TR (lv_scr == LV_SC_TR)
#else
#define LV_BANNER_BACK_TR 0
#endif
#ifndef LV_CYD27_LOGSUB
#define LV_CYD27_LOGSUB 0   /* CYD-27 LOGbot subscreen (v1.2.26: ON in env cyd_livescan via platformio.ini), a mode of the LOGbot pager page (pager/lv_pager_logsub.h) */
#endif
#ifndef LV_CYD27_LOGSUB_B
#define LV_CYD27_LOGSUB_B 0   /* CYD-27 variant B (v1.2.26: ON in env cyd_livescan): live log fills the face window; bottom plate is uniform filter/action chips. Needs LV_CYD27_LOGSUB. */
#endif
#ifndef LV_MOCK_RADARBOT
#define LV_MOCK_RADARBOT 0   /* MOCK ONLY (2026-11-28, RADARbot): 7th pager page + radar-blip subscreen (pager/lv_pager_radar.h). Not in any bin. */
#endif
#if LV_MOCK_RADARBOT
static bool lv_rs_on = false;
#endif
#if LV_CYD27_LOGSUB
static bool lv_ls_on = false;
#define LV_BANNER_BACK_LS (lv_scr == LV_SC_HOME && lv_ls_on)
#else
#define LV_BANNER_BACK_LS 0
#endif
#if LV_MOCK_RADARBOT
#define LV_BANNER_BACK_RS (lv_scr == LV_SC_HOME && lv_rs_on)   /* MOCK: back-arrow on the RADARbot sub; does NOT disable the theme-tinted banner (LOGbot's LS path still does) */
#else
#define LV_BANNER_BACK_RS 0
#endif
#ifndef LV_MOCK_MOGOTCHIBOT
#define LV_MOCK_MOGOTCHIBOT 0   /* MOCK ONLY (2026-11-29, MOGOTCHIbot): 7th pager page + pet face (pager/lv_pager_mogotchibot.h). Not in any bin. */
#endif
#ifndef LV_BANNER_BACK_ON
#define LV_BANNER_BACK_ON (     lv_scr == LV_SC_RADAR     || (LV_DL_GAME && lv_scr == LV_SC_DL)     || (LV_MO_INSIDE && lv_scr == LV_SC_MO)     || LV_BANNER_BACK_CT || LV_BANNER_BACK_TR || LV_BANNER_BACK_LS || LV_BANNER_BACK_RS     || (LV_TERM_PS && lv_scr == LV_SC_TPSG2 && !LV_CYD22_G2))
#endif

/* ---------- state ---------- */
static const LvRadio *lv_radio;
static lv_blit_fn lv_blit;
static lv_blit_fn lv_blit_hw;   /* the panel itself: final colours (lv_blit = lv_blit_theme in front of it) */
/* v1.2.17 dirty rows (Mobandy 2026-11-20 "do whats necessary"): the moving GIBSON / HACKbot scenes push only the panel rows
 * whose final pixels changed since they were last pushed. Defined after lv_blit_theme. */
static void lv_blit_dirty(int x, int y, int w, int h, const uint16_t *px);      /* theme re-ink, then changed rows only */
static void lv_blit_dirty_hw(int x, int y, int w, int h, const uint16_t *px);   /* final colours, changed rows only */
static void lv_dr_inval_all(void);
static int lv_scr = LV_SC_CAL, lv_theme = LV_THEME_DEFAULT;
static bool lv_motion = true, lv_enter = true;
static uint32_t lv_now, lv_clip_t, lv_boot_ms;
#include "lv_log.h"   /* v1.2.26: LOGbot subscreen real log ring (LV_CYD27_LOGSUB) */
/* v1.2.28 (radio scan failed, Mobandy 12:54 PM): the radio task (Core 0) used to free the pager slide cache and the CONTROLbot
 * panel itself (radio_heap_prep -> lv_pg_leave_cache) while the UI core could be drawing from them. Now it only raises
 * lv_heap_free_req and lv_heap_hold; the UI core frees at the top of its next lv_tick, and while lv_heap_hold is set the pager
 * does not take those buffers back (slide cache / panel buffer fall back to their no-heap paths) until the radio stack is up. */
static volatile bool lv_heap_free_req = false, lv_heap_hold = false;
static uint32_t lv_scan_seq = 0, lv_wifi_seq = 0, lv_wifi_eaten = 0;   /* v1.2.32: +1 per stored scan result set / per Wi-Fi set; total APs returned by Wi-Fi scans (RADARbot trend, MOGOTCHIbot food) */
static bool lv_scan_failed = false;   /* v1.2.28: the last scan failed (cleared by the next good one) -> LOGbot / G2 retry slower, G2 says so */

static LvFind lv_f[LV_MAXF];
static int lv_nf = 0;
static LvFind lv_tmp[LV_MAXF];

enum { LV_J_NONE, LV_J_WIFI, LV_J_BLE, LV_J_ALL, LV_J_DEAUTH };
static int lv_job = LV_J_NONE, lv_job_phase = 0, lv_hunt = -1;
static uint32_t lv_job_t0;
static uint32_t lv_deauth_n, lv_mgmt_n; static uint8_t lv_deauth_ch; static bool lv_deauth_have = false;
static uint32_t lv_store_t[2] = {0, 0}, lv_deauth_t = 0;   /* 2026-12-26 Dojo live folders: lv_now when each kind's finds / the deauth watch were last stored (LAST SEEN) */

/* scan view */
static int lv_mode = 0; /* 0 ALL 1 WIFI 2 BLE 3 DEAUTH */
static int lv_page = 0, lv_sel = -1;
static bool lv_detail = false;
static int lv_focus = 0; /* ticker focus: 0 all 1 wifi 2 ble 3 alerts */
static const char *const LV_FOCUS_NAME[4] = {"ALL", "WIFI", "BLE", "ALERTS"};

/* ---------- log text ----------
 * v1.2.28: the TTY page (its 80-line text ring, input line, history, keyboard) is removed. lv_print keeps feeding the
 * LOGbot log ring exactly as before (one LV_LOG_PUSH per line, before any wrap). */
static bool lv_dirty_box = true;   /* v1.2.28: the old SCANbot box flag; only lv_radar.h (locked, unchanged) still writes it */
static void lv_print(const char *fmt, ...)
{
    char buf[256];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    char *s = buf;
    while (1) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        LV_LOG_PUSH(-1, s);   /* v1.2.26: every TTY line is a LOGbot log line too */
        if (!nl) break;
        s = nl + 1;
        if (!*s) break;
    }
}

/* ---------- ticker ---------- */
#define LV_TKLEN 200
static char lv_tk_msg[LV_TKLEN] = "NO THREATS - TAP SCAN";
#ifdef MO_EB2
static float mo_eb2_k[64];   /* EB2: per-tower forward scale (0 = untouched) */
#endif
static int lv_tk_off = 0, lv_tk_item = 0;
static bool lv_tk_alert = false;
static char lv_evq[4][LV_TKLEN]; static uint8_t lv_evalert[4]; static int lv_nev = 0;
#if LV_CB
static void lv_cb_alert_chime(void);   /* fw-3locks-1116: CONTROLbot CHIME (controlbot/lv_controlbot_panel.h) */
#endif
static void lv_event(bool alert, const char *fmt, ...)
{
#if LV_CB
    if (alert) lv_cb_alert_chime();
#endif
    if (lv_nev >= 4) { memmove(lv_evq[0], lv_evq[1], sizeof lv_evq[0] * 3); memmove(lv_evalert, lv_evalert + 1, 3); lv_nev = 3; }
    va_list ap; va_start(ap, fmt); vsnprintf(lv_evq[lv_nev], LV_TKLEN, fmt, ap); va_end(ap);
    LV_LOG_PUSH(-1, lv_evq[lv_nev]);   /* v1.2.26: ticker events into the LOGbot log */
    lv_evalert[lv_nev++] = alert;
    if (!lv_tk_alert || alert) lv_tk_off = 1 << 14; /* cut over now unless an alert is mid-scroll */
}

/* ---------- classification (heuristic, from what the radio really reports) ---------- */
static bool lv_has(const char *h, const char *n)
{
    for (; *h; ++h) {
        const char *a = h, *b = n;
        while (*a && *b && ((*a | 32) == (*b | 32))) { ++a; ++b; }
        if (!*b) return true;
    }
    return false;
}
static const char *lv_auth_name(int a)
{
    static const char *const N[] = {"OPEN", "WEP", "WPA", "WPA2", "WPA/2", "ENT", "WPA3", "WPA2/3", "WAPI", "OWE", "ENT3", "ENT3", "ENT"};
    return a >= 0 && a < (int)(sizeof N / sizeof N[0]) ? N[a] : "?";
}
static const char *lv_mfg_name(uint16_t m)
{
    switch (m) {
    case 0x004C: return "APPLE"; case 0x0075: return "SAMSUNG"; case 0x0006: return "MICROSOFT"; case 0x00E0: return "GOOGLE";
    case 0x01AB: return "META"; case 0x058E: return "META"; case 0x0087: return "GARMIN"; case 0x0157: return "HUAWEI";
    case 0x038F: return "XIAOMI"; case 0x02E5: return "ESPRESSIF"; case 0x0059: return "NORDIC"; case 0x000D: return "TI";
    case 0x0171: return "AMAZON"; case 0x00D2: return "DIALOG"; case 0x0499: return "RUUVI"; case 0x0822: return "ADAFRUIT";
    default: return 0;
    }
}
static void lv_classify(LvFind &f)
{
    const char *n = f.name;
    if (f.kind == LV_K_WIFI) {
        if (lv_has(n, "DJI") || lv_has(n, "TELLO") || lv_has(n, "SKYDIO") || lv_has(n, "ANAFI") || lv_has(n, "MAVIC")) f.icon = LV_IC_DRONE;
        else if (lv_has(n, "FLOCK")) f.icon = LV_IC_CCTV;
        else if (lv_has(n, "DIRECT-") && (lv_has(n, "HP") || lv_has(n, "EPSON") || lv_has(n, "BROTHER") || lv_has(n, "CANON"))) f.icon = LV_IC_PRINTER;
        else if (lv_has(n, "PRINT")) f.icon = LV_IC_PRINTER;
        else if (lv_has(n, "TESLA") || lv_has(n, "MYCAR") || lv_has(n, "UCONNECT") || lv_has(n, "SYNC ")) f.icon = LV_IC_CAR;
        else if (lv_has(n, "IPHONE") || lv_has(n, "GALAXY") || lv_has(n, "PIXEL") || lv_has(n, "ANDROID")) f.icon = LV_IC_PHONE;
        else if (lv_has(n, "TV") || lv_has(n, "ROKU") || lv_has(n, "BRAVIA")) f.icon = LV_IC_TV;
        else f.icon = LV_IC_AP;
        return;
    }
    if (f.svc == 0xFFFA) f.icon = LV_IC_DRONE;                                      /* ASTM Remote ID */
    else if (lv_has(n, "FLIPPER")) f.icon = LV_IC_FLIPPER;
    else if (lv_has(n, "PENGUIN") || lv_has(n, "FS EXT BATTERY") || lv_has(n, "FLOCK")) f.icon = LV_IC_CCTV;
    else if (lv_has(n, "HC-05") || lv_has(n, "HC-06") || lv_has(n, "HC-08") || lv_has(n, "RNBT")) f.icon = LV_IC_SKIMMER;
    else if (f.mfg == 0x01AB || f.mfg == 0x058E || lv_has(n, "RAY-BAN")) f.icon = LV_IC_GLASSES;
    else if (f.mfg == 0x004C && f.apple == 0x12) f.icon = LV_IC_AIRTAG;            /* Find My (offline finding) */
    else if (f.svc == 0xFD5A || f.svc == 0xFD59 || lv_has(n, "SMART TAG") || lv_has(n, "SMARTTAG")) f.icon = LV_IC_GALAXYTAG;
    else if (f.svc == 0xFEED || f.svc == 0xFEEC || lv_has(n, "TILE")) f.icon = LV_IC_KEYFOB;
    else if (lv_has(n, "WATCH") || lv_has(n, "BAND") || lv_has(n, "FITBIT") || lv_has(n, "GARMIN")) f.icon = LV_IC_WATCH;
    else if (lv_has(n, "BUDS") || lv_has(n, "AIRPODS") || lv_has(n, "JBL") || lv_has(n, "BOSE") || lv_has(n, "SPEAKER") || lv_has(n, "ECHO") || lv_has(n, "SONOS")) f.icon = LV_IC_SPEAKER;
    else if (lv_has(n, "[TV]") || lv_has(n, " TV") || lv_has(n, "ROKU") || lv_has(n, "BRAVIA") || lv_has(n, "FIRE TV")) f.icon = LV_IC_TV;
    else if (lv_has(n, "MACBOOK") || lv_has(n, "LAPTOP") || lv_has(n, "DESKTOP-") || lv_has(n, "THINKPAD")) f.icon = LV_IC_LAPTOP;
    else if (lv_has(n, "TESLA") || lv_has(n, "CAR")) f.icon = LV_IC_CAR;
    else if (lv_has(n, "PRINT")) f.icon = LV_IC_PRINTER;
    else if (f.mfg == 0x004C || f.mfg == 0x0075 || f.mfg == 0x00E0 || lv_has(n, "PHONE") || lv_has(n, "GALAXY") || lv_has(n, "PIXEL")) f.icon = LV_IC_PHONE;
    else if (!n[0] && f.mfg == 0xFFFF) f.icon = LV_IC_UNKNOWN;
    else f.icon = LV_IC_BLE;
}

/* hunts = the TERMINALbot device chips */
enum { LV_H_DEAUTH, LV_H_META, LV_H_HACK, LV_H_SKIMMER, LV_H_FLOCK, LV_H_FLIPPER, LV_H_DRONE, LV_H_AIRTAG, LV_H_KEYFOB, LV_H_SAMSUNG, LV_NHUNT };
static const char *const LV_HUNT_NAME[LV_NHUNT] = {"deauth", "meta", "hack", "skimmer", "flock", "flipper", "drone", "airtag", "keyfob", "samsung"};
static const char *const LV_HUNT_DESC[LV_NHUNT] = {
    "passive deauth/disassoc frame watch",
    "BLE: Meta glasses (company 0x01AB/0x058E)",
    "WiFi: OPEN or WEP access points",
    "BLE: HC-05/06/08, RNBT serial modules",
    "WiFi+BLE: Flock SSIDs, Penguin/FS Ext Battery",
    "BLE: Flipper Zero advert names",
    "WiFi+BLE: DJI/Tello/Skydio/Anafi, Remote ID",
    "BLE: Apple Find My adverts (0x004C type 0x12)",
    "BLE: Tile trackers (FEED/FEEC). No sub-GHz radio",
    "BLE: Samsung SmartTag (FD5A/FD59)"};
static bool lv_hunt_match(int h, const LvFind &f)
{
    switch (h) {
    case LV_H_META: return f.icon == LV_IC_GLASSES;
    case LV_H_HACK: return f.kind == LV_K_WIFI && f.auth <= 1;
    case LV_H_SKIMMER: return f.icon == LV_IC_SKIMMER;
    case LV_H_FLOCK: return f.icon == LV_IC_CCTV;
    case LV_H_FLIPPER: return f.icon == LV_IC_FLIPPER;
    case LV_H_DRONE: return f.icon == LV_IC_DRONE;
    case LV_H_AIRTAG: return f.icon == LV_IC_AIRTAG;
    case LV_H_KEYFOB: return f.icon == LV_IC_KEYFOB;
    case LV_H_SAMSUNG: return f.icon == LV_IC_GALAXYTAG;
    }
    return false;
}

static void lv_macstr(const uint8_t *m, char *o) { snprintf(o, 18, "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]); }
static const char *lv_label(const LvFind &f, char *o, int n)
{
    if (f.name[0]) { snprintf(o, n, "%s", f.name); return o; }
    if (f.kind == LV_K_WIFI) { snprintf(o, n, "<hidden>"); return o; }
    char m[18]; lv_macstr(f.mac, m); snprintf(o, n, "%s", m); return o;
}

/* hunt target (item 0 A+D): the bot that hunts, what it hunts, its emoji; sticky after the job ends */
static const char *const LV_HUNT_BOT[LV_NHUNT] = {"DEAUTHbot", "METAbot", "HACKbot", "SKIMMERbot", "FLOCKbot", "FLIPPERbot", "DRONEbot", "AIRTAGbot", "KEYFOBbot", "SAMSUNGbot"};
static const char *const LV_HUNT_WHAT[LV_NHUNT] = {"DEAUTH FRAMES", "META GLASSES", "OPEN / WEP WIFI", "SERIAL SKIMMERS", "FLOCK CAMERAS", "FLIPPER ZERO", "DRONES", "FIND MY TAGS", "TILE TAGS", "SMARTTAGS"};
static int lv_hunt_last = -1;      /* the last hunt started from TERMINALbot / 'hunt' (cleared by a plain scan or 'clear') */
static void lv_upcase(char *p) { for (; *p; ++p) if (*p >= 'a' && *p <= 'z') *p -= 32; }
/* D: full-info line for one find, built only from fields LvFind really carries. k/m = match k of m (m 0 = not a hunt) */
static void lv_full_line(const LvFind &f, int k, int m, char *o, int n)
{
    char l[34], mac[18], tail[40] = ""; lv_label(f, l, sizeof l); lv_macstr(f.mac, mac);
    if (m && lv_hunt_last >= 0) { char up[16]; snprintf(up, sizeof up, "%s", LV_HUNT_NAME[lv_hunt_last]); lv_upcase(up); snprintf(tail, sizeof tail, "  %s MATCH %d/%d  %d SEEN", up, k, m, lv_nf); }
    const char *bang = f.alert ? "!! " : "";
    if (f.kind == LV_K_WIFI)
        snprintf(o, n, "%sWIFI: %s  CH%d  %ddBm  %s  BSSID %s  TYPE %s%s%s", bang, l, f.ch, f.rssi, lv_auth_name(f.auth), mac, LV_ICON_NAME[f.icon], tail, f.alert ? " !!" : "");
    else {
        const char *mn = lv_mfg_name(f.mfg); char mf[24];
        if (f.mfg == 0xFFFF) snprintf(mf, sizeof mf, "NO MFG DATA"); else snprintf(mf, sizeof mf, "%s %04X", mn ? mn : "MFG", f.mfg);
        char sv[16] = ""; if (f.svc) snprintf(sv, sizeof sv, "  SVC %04X", f.svc);
        snprintf(o, n, "%sBLE: %s  %ddBm  %s%s%s  MAC %s  TYPE %s%s%s", bang, l, f.rssi, mf, f.apple == 0x12 ? " FINDMY" : "", sv, mac, LV_ICON_NAME[f.icon], tail, f.alert ? " !!" : "");
    }
}

/* ---------- store results ---------- */
static void lv_sort(void)
{
    for (int i = 1; i < lv_nf; ++i) {
        LvFind t = lv_f[i]; int j = i - 1;
        while (j >= 0 && (lv_f[j].alert < t.alert || (lv_f[j].alert == t.alert && lv_f[j].rssi < t.rssi))) { lv_f[j + 1] = lv_f[j]; --j; }
        lv_f[j + 1] = t;
    }
}
/* v1.2.41 HUNT ARM (Mobandy 2026-12-26: "the arm control lives on each device bot's own screen" = the Dojo pillar's S1 SCAN sheet).
 * lv_hunt_arm = bit h set for every armed LV_H_* hunt, NVS "botcorps" key "hunta" (default: DEAUTH only, which keeps the old
 * deauth-watch chime). Every stored find that matches an armed hunt gets f.alert = 1 (the !! marker, the alert-first sort,
 * the red GIBSON tower). A MAC chimes ONCE: lv_alert_seen remembers the last LV_ALERT_RING alerted MACs (FNV-1a hash).
 * Receive-only: arming only changes how finds are flagged; no radio call is added. */
#define LV_ALERT_RING 16
static uint16_t lv_hunt_arm = 1u << LV_H_DEAUTH; static bool lv_hunt_arm_ok = false;
static uint32_t lv_alert_seen[LV_ALERT_RING]; static uint8_t lv_alert_n = 0, lv_alert_w = 0;
static void lv_hunt_arm_load(void)
{
    if (lv_hunt_arm_ok || !lv_radio) return;
    lv_hunt_arm_ok = true;
    if (lv_radio->kv_load) lv_hunt_arm = (uint16_t)(lv_radio->kv_load("hunta", 1u << LV_H_DEAUTH) & ((1u << LV_NHUNT) - 1));
}
static bool lv_hunt_armed(int h) { lv_hunt_arm_load(); return h >= 0 && h < LV_NHUNT && (lv_hunt_arm >> h & 1); }
static bool lv_armed_match(const LvFind &f)
{
    lv_hunt_arm_load();
    for (int h = 0; h < LV_NHUNT; ++h) if (h != LV_H_DEAUTH && (lv_hunt_arm >> h & 1) && lv_hunt_match(h, f)) return true;
    return false;
}
static void lv_hunt_arm_set(int h, bool on)
{
    if (h < 0 || h >= LV_NHUNT) return;
    lv_hunt_arm_load();
    if (on) lv_hunt_arm |= (uint16_t)(1u << h); else lv_hunt_arm &= (uint16_t)~(1u << h);
    if (lv_radio && lv_radio->kv_save) lv_radio->kv_save("hunta", lv_hunt_arm);
    lv_event(false, "%s %s: %s", LV_HUNT_BOT[h], on ? "ARMED" : "DISARMED", LV_HUNT_DESC[h]);   /* the hunt description on the ticker */
}
static uint32_t lv_mac_hash(const uint8_t *m) { uint32_t x = 2166136261u; for (int k = 0; k < 6; ++k) x = (x ^ m[k]) * 16777619u; return x; }
static bool lv_alert_first(const uint8_t *m)   /* true the first time this MAC alerts (then remembered) */
{
    const uint32_t x = lv_mac_hash(m);
    for (int k = 0; k < lv_alert_n; ++k) if (lv_alert_seen[k] == x) return false;
    lv_alert_seen[lv_alert_w] = x; lv_alert_w = (uint8_t)((lv_alert_w + 1) % LV_ALERT_RING); if (lv_alert_n < LV_ALERT_RING) ++lv_alert_n;
    return true;
}
static int lv_armed_hunt_of(const LvFind &f) { for (int h = 0; h < LV_NHUNT; ++h) if (h != LV_H_DEAUTH && (lv_hunt_arm >> h & 1) && lv_hunt_match(h, f)) return h; return -1; }
/* hunt fix (1109): the MAC a running GIBSON hunt re-scan must never lose to the LV_MAXF cap (nullptr = none) */
static const uint8_t *lv_store_keep = nullptr;
/* v1.2.41 BLE crowd-out fix: each radio kind is guaranteed up to LV_MIN_KIND of the LV_MAXF slots. Before, a WIFI+BLE pass
 * stored Wi-Fi first and BLE only got what was left, so 48+ APs meant 0 BLE finds (AirTag, Flipper, Meta never stored).
 * Now the weakest finds of the OTHER kind are dropped to make that room (lv_f is kept sorted alert-first, then by dBm,
 * so the tail is the weakest; the hunted lv_store_keep MAC is never dropped). Symmetric, so a BLE-dense room cannot
 * crowd out Wi-Fi either. 0 = the old behaviour. No new RAM: it works in place on lv_f. */
#ifndef LV_MIN_KIND
#define LV_MIN_KIND 16
#endif
static void lv_store(int kind, const LvFind *src, int n)
{
    int k = 0;
    for (int i = 0; i < lv_nf; ++i) if (lv_f[i].kind != kind) lv_f[k++] = lv_f[i];
    lv_nf = k;
    {   /* v1.2.41: free room for this kind's guaranteed share by dropping the other kind's weakest finds */
        int over = (n < LV_MIN_KIND ? n : LV_MIN_KIND) - (LV_MAXF - lv_nf);
        for (int i = lv_nf - 1; i >= 0 && over > 0; --i) {
            if (lv_store_keep && !memcmp(lv_f[i].mac, lv_store_keep, 6)) continue;
            memmove(&lv_f[i], &lv_f[i + 1], (size_t)(lv_nf - 1 - i) * sizeof(LvFind)); --lv_nf; --over;
        }
    }
    int keep = -1;   /* the hunted target goes in first, wherever the radio reported it */
    if (lv_store_keep) for (int i = 0; i < n; ++i) if (!memcmp(src[i].mac, lv_store_keep, 6)) { keep = i; break; }
    for (int q = -1; q < n && lv_nf < LV_MAXF; ++q) {
        const int i = q < 0 ? keep : q;
        if (i < 0 || (q >= 0 && i == keep)) continue;
        LvFind f = src[i]; f.kind = (uint8_t)kind; f.name[32] = 0;
        lv_classify(f);
        f.alert = ((lv_hunt >= 0 && lv_hunt_match(lv_hunt, f)) || lv_armed_match(f)) ? 1 : 0;   /* v1.2.41: + armed hunts */
        lv_f[lv_nf++] = f;
    }
    {   /* v1.2.41: one chime per newly alerted MAC (lv_event alert = the CONTROLbot chime), never again for the same MAC */
        int nnew = 0, first = -1;
        for (int i = 0; i < lv_nf; ++i) if (lv_f[i].kind == kind && lv_f[i].alert && lv_alert_first(lv_f[i].mac)) { if (first < 0) first = i; ++nnew; }
        if (first >= 0) {
            const LvFind &a = lv_f[first]; char l[34]; lv_label(a, l, sizeof l); const int h = lv_armed_hunt_of(a);
            char more[12] = ""; if (nnew > 1) snprintf(more, sizeof more, " +%d", nnew - 1);
            lv_event(true, "!! %s HIT: %s %ddBm%s", h >= 0 ? LV_HUNT_BOT[h] : "HUNT", l, a.rssi, more);
        }
    }
    ++lv_scan_seq;   /* v1.2.32 */
    lv_store_t[kind == LV_K_WIFI ? 0 : 1] = lv_now;
    if (kind == LV_K_WIFI) { ++lv_wifi_seq; lv_wifi_eaten += (uint32_t)n; }
    lv_sort();
    lv_page = 0; lv_sel = -1; lv_detail = false; lv_tk_item = 0;
}
static bool lv_in_mode(const LvFind &f, int mode)
{
    return mode == 0 || (mode == 1 && f.kind == LV_K_WIFI) || (mode == 2 && f.kind == LV_K_BLE);
}
static int lv_view(int *idx) /* finds shown in the SCANbot box for lv_mode */
{
    int n = 0;
    for (int i = 0; i < lv_nf; ++i) if (lv_in_mode(lv_f[i], lv_mode == 3 ? 0 : lv_mode)) idx[n++] = i;
    return n;
}

/* ---------- jobs ---------- */
/* GIBSON radar hunt (lv_radar.h, item 8) */
static bool lv_rd_is_trk(void);
static void lv_rd_track_done(void);
static bool lv_rd_hunt_tk(void);
struct LvBand; static bool lv_hunt_bar_on(void); static void lv_hunt_bar(LvBand &B);   /* issue 5 (MOCK): fixed hunt bar in the ticker */
static void lv_banner_back_draw(LvBand &B);
static void lv_rd_hunt_open(int i, int from);
static int lv_rd_unignore(const char *a);
static const char *lv_job_name(int j) { return j == LV_J_WIFI ? "WIFI" : j == LV_J_BLE ? "BLE" : j == LV_J_ALL ? "WIFI+BLE" : j == LV_J_DEAUTH ? "DEAUTH WATCH" : "-"; }
static void lv_job_start(int job, int hunt)
{
    if (lv_job != LV_J_NONE) { lv_print("busy: %s scan running (stop)", lv_job_name(lv_job)); return; }
    lv_hunt = hunt; lv_hunt_last = hunt;
    lv_job = job; lv_job_phase = 0; lv_job_t0 = lv_now;
    int r = 0;
    if (job == LV_J_WIFI || job == LV_J_ALL) { lv_print("> scan wifi: radio on, scanning"); r = lv_radio->wifi_start(); }
    else if (job == LV_J_BLE) { lv_print("> scan ble: NimBLE on, 5 s active scan"); r = lv_radio->ble_start(5000); }
    else if (job == LV_J_DEAUTH) { lv_print("> deauth watch: passive, 10 s, ch hop"); r = lv_radio->deauth_start(10000); lv_deauth_have = false; }
    if (r != 0) { char h[64]; lv_radio->sys(0, h, sizeof h); lv_print("radio start failed (%d) %s", r, h); lv_job = LV_J_NONE; lv_event(true, "RADIO START FAILED (%d)", r); }
    lv_tk_off = 1 << 14; /* show SCANNING now */
   
}
static void lv_job_stop(void)
{
    lv_radio->stop(); // STOP also releases a warm worker after the UI has consumed a one-shot scan.
    if (lv_job == LV_J_NONE) return;
    lv_print("stopped %s, radios off", lv_job_name(lv_job));
    lv_job = LV_J_NONE; lv_hunt = -1;
}
static void lv_job_tick(void)
{
    if (lv_job == LV_J_NONE) return;
    if (lv_job == LV_J_DEAUTH) {
        uint32_t d = 0, m = 0; uint8_t ch = 0;
        const int r = lv_radio->deauth_poll(&d, &m, &ch);
        if (r < -1) { lv_radio->stop(); lv_job = LV_J_NONE; lv_hunt = -1; lv_event(true, "RADIO START FAILED (DEAUTH)"); return; }
        if (d != lv_deauth_n || ch != lv_deauth_ch)
        lv_deauth_n = d; lv_mgmt_n = m; lv_deauth_ch = ch; lv_deauth_have = true;
        if (r >= 0) {
            lv_job = LV_J_NONE; lv_deauth_t = lv_now;
            lv_print("deauth watch done: %lu deauth/disassoc in %lu mgmt frames", (unsigned long)d, (unsigned long)m);
            if (d) lv_event(lv_hunt_armed(LV_H_DEAUTH), "DEAUTH ATTACK? %lu DEAUTH/DISASSOC FRAMES SEEN", (unsigned long)d);
            else lv_event(false, "DEAUTH WATCH: NO DEAUTH FRAMES (%lu MGMT)", (unsigned long)m);
            lv_hunt = -1;
        }
        return;
    }
    const bool wifi_phase = (lv_job == LV_J_WIFI) || (lv_job == LV_J_ALL && lv_job_phase == 0);
    const int r = wifi_phase ? lv_radio->wifi_poll(lv_tmp, LV_MAXF) : lv_radio->ble_poll(lv_tmp, LV_MAXF);
    if (r < -1) {   /* v1.2.28: the LOGbot log gets the failing call + heap from the radio task (sys 5), the ticker keeps its words */
        char why[64] = ""; lv_radio->sys(5, why, sizeof why);
        lv_radio->stop(); lv_job = LV_J_NONE; lv_hunt = -1;
        lv_print("RADIO FAIL %s", why[0] ? why : "no detail"); lv_scan_failed = true;
        lv_event(true, "RADIO SCAN FAILED"); return;
    }
    if (r < 0) return;
    lv_scan_failed = false;
    lv_store(wifi_phase ? LV_K_WIFI : LV_K_BLE, lv_tmp, r);
#if LV_CYD27_LOGSUB
    for (int i = 0; i < r && i < 16; ++i) {   /* v1.2.26: what the radio really reported, one LOGbot line per device (first 16) */
        const LvFind &f = lv_tmp[i]; char nm[24];
        if (f.name[0]) snprintf(nm, sizeof nm, "%s", f.name); else snprintf(nm, sizeof nm, "%02X:%02X:%02X:%02X", f.mac[2], f.mac[3], f.mac[4], f.mac[5]);
        if (wifi_phase) lv_log_pushf(LV_LOG_WIFI, "WIFI %d ch%u %s", f.rssi, (unsigned)f.ch, nm);
        else lv_log_pushf(LV_LOG_BLE, "BLE %d %s", f.rssi, nm);
    }
#endif
    if (lv_rd_is_trk()) { lv_job = LV_J_NONE; lv_rd_track_done(); return; }   /* radar hunt re-scan: no SCAN DONE event */
    lv_print("%s: %d found (%lu ms), radio off", wifi_phase ? "wifi" : "ble", r, (unsigned long)(lv_now - lv_job_t0));
    if (lv_job == LV_J_ALL && lv_job_phase == 0) {
        lv_job_phase = 1; lv_job_t0 = lv_now;
        lv_print("> scan ble: NimBLE on, 5 s active scan");
        if (lv_radio->ble_start(5000) != 0) { char h[64]; lv_radio->sys(0, h, sizeof h); lv_print("ble start failed %s", h); lv_job = LV_J_NONE; lv_event(true, "RADIO START FAILED (BLE)"); }
        return;
    }
    lv_job = LV_J_NONE;
    int nw = 0, nb = 0;
    for (int i = 0; i < lv_nf; ++i) (lv_f[i].kind == LV_K_WIFI ? nw : nb)++;
    lv_event(false, "SCAN DONE: %d WIFI  %d BLE", nw, nb);   /* v1.2.28: lv_hunt is always -1 now (the sweep / deauth-tile hunts left with SCANbot / TTY) */
    lv_hunt = -1;
   
}
/* ---------- commands ---------- */
static void lv_go(int s);
#if LV_CB
static void lv_set_theme_any(int t)   /* fw-3locks-1116: CONTROLbot v6 themes 0..25, same NVS key (lktheme) and repaint flags */
{
    lv_theme = lv_theme_live(((t % LV_NTHEME_ALL) + LV_NTHEME_ALL) % LV_NTHEME_ALL);   /* v1.2.33: never NV WHITE PHOSPHOR */
    if (lv_radio->save_theme) lv_radio->save_theme(lv_theme);
}
#endif
/* item 4: one theme step per 250 ms (a bouncy double contact on the theme bar / CONTROLbot face can't skip a theme or hammer NVS) */
static uint32_t lv_theme_tap_t = 0; static bool lv_theme_tapped = false;
static bool lv_theme_bounce(void)
{
    if (lv_theme_tapped && (uint32_t)(lv_now - lv_theme_tap_t) < 250) return true;
    lv_theme_tapped = true; lv_theme_tap_t = lv_now; return false;
}


/* ---------- overlay scenes ---------- */
static uint16_t lv_ink(const uint32_t *t) { return lv_hex(t[lv_theme]); }
static const char *lv_job_now(void) { return (lv_job == LV_J_ALL && lv_job_phase) ? "BLE" : (lv_job == LV_J_ALL ? "WIFI" : lv_job_name(lv_job)); }

/* CONTROLbot settings (item 5): every chip on CONTROLbot drives one of these */
static int lv_scanmix = 0;        /* MIX: what SCANbot's chip / crosshair scan: 0 WIFI+BLE, 1 WIFI, 2 BLE */
#if LV_BG_ENGINE
static int lv_rain = 1;       /* RAIN: GIBSON radar background layer on / off */
static int lv_bgstyle = 0;    /* BG STYLE (background engine, picked on the RAIN chip): 0 RAIN, 1 BOTS, 2 GIBSON, 3 FLYBY, 4 BOUNCE */
static int lv_raincol = 0;    /* BG COLOR (RAIN COL chip): 0 GREEN, 1 CYAN, 2 THEME, 3 MULTI, 4 PURPLE, 5 AMBER */
#else
static int lv_rain = 1;       /* RAIN: GIBSON radar code rain on / off */
static int lv_raincol = 0;    /* RAIN COL: 0 GREEN, 1 CYAN, 2 THEME */
#endif
static int lv_rainmode = 0;   /* RAIN MODE: radar camera 0 DRIFT, 1 SWEEP, 2 STILL */
static int lv_speed = 1;      /* MASHUP: ticker speed 0 SLOW, 1 MED, 2 FAST */
static int lv_auto = 0;       /* MULTI: auto re-scan 0 OFF, 1 30S, 2 60S */
static int lv_flip = 0;       /* ORIENT: 0 PORT (USB bottom, setRotation 2), 1 FLIP (rot 0) */
static uint32_t lv_auto_t = 0;
#if LV_BG_ENGINE
#define LV_NBGCOL 6
#define LV_NBGSTYLE 5
static const char *const LV_BGSTYLE_NAME[LV_NBGSTYLE] = {"RAIN", "BOTS", "GIBSON", "FLYBY", "BOUNCE"};
static const char *lv_bgstyle_name(void) { return lv_rain ? LV_BGSTYLE_NAME[lv_bgstyle] : "OFF"; }
static const char *lv_bgstyle_badge(void) { return lv_rain && lv_bgstyle == 0 ? "ON" : lv_bgstyle_name(); }   /* RAIN badge: the default keeps its old "ON" (0 px change) */
static void lv_bg_save(void) { if (lv_radio && lv_radio->bg_save) lv_radio->bg_save(lv_rain ? lv_bgstyle : LV_NBGSTYLE, lv_raincol); }
#else
#endif
static const char *const LV_RAINMODE_NAME[3] = {"DRIFT", "SWEEP", "STILL"};
static const char *const LV_FLIP_NAME[2] = {"PORT", "FLIP"};

#ifndef LV_RD_INFO
#define LV_RD_INFO 1
#endif
#if LV_RD_INFO
static bool lv_rd_info_on(void); static void lv_rd_info_draw(LvBand &B);   /* MOCK 1111, lv_radar.h */
#endif
static void lv_banner_back_chevron(LvBand &B, int cx, int cy, uint16_t c, uint16_t hi)
{
    for (int i = 0; i < 5; ++i) {
        const int tip = 4 - i;
        b_pix(B, cx - tip, cy - i, (i == 0) ? hi : c);
        b_pix(B, cx - tip, cy + i, c);
        if (i < 4) {
            b_pix(B, cx - tip + 1, cy - i, hi);
            b_pix(B, cx - tip + 1, cy + i, c);
        }
    }
    b_fill(B, cx, cy - 1, 5, 3, c);
    b_fill(B, cx, cy, 5, 1, hi);
}

/* v1.2.8 Stripe Slot: hazard rails stay as the button's top and bottom border;
 * a recessed gold-rim pill is cut between them, built into the banner. Text is
 * overpainted so it never shows through. */
static void lv_banner_back_draw(LvBand &B)
{
    if (LV_NO_BANNER_BACK || !LV_BANNER_BACK_ON) return;   /* v1.2.32: the Stripe Slot back is gone when LV_NO_BANNER_BACK */
    const int x0 = LV_R_BANNER_BACK.x0, y0 = LV_R_BANNER_BACK.y0;
    const int x1 = LV_R_BANNER_BACK.x1, y1 = LV_R_BANNER_BACK.y1;
    const bool flash = lv_tk_alert && ((lv_now / 350) & 1);
    const bool hunt = lv_hunt_bar_on();
    const uint16_t bg = hunt ? lv_hex(0x1a0012)
                      : (lv_tk_alert ? (flash ? lv_hex(0x6a0000) : lv_hex(0x3a0000)) : lv_hex(0x2a0400));
    const uint16_t red = hunt ? lv_hex(0xff2ad4) : lv_hex(flash ? 0xff2020 : 0xe00000);
    const uint16_t gold = lv_hex(0xffb000);
    const uint16_t ink = hunt ? lv_hex(0xff2ad4) : (lv_tk_alert ? lv_hex(0xffffff) : lv_hex(0xffc830));
    const int ph = (int)(lv_now / 40);
    auto stripe = [&](int x, int y) -> uint16_t {
        if (hunt) return (((x + (y <= 3 ? y : -y)) / 5) & 1) ? red : gold;
        return (((x + (y <= 3 ? y : -y) + ph) / 5) & 1) ? red : gold;
    };
    auto in_stripes = [&](int y) { return y <= 3 || y >= 21; };
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        uint16_t c = bg;
        if (in_stripes(y)) c = stripe(x, y);
        b_pix(B, x, y, c);
    }
    for (int y = y0; y <= y1; ++y) b_pix(B, x1, y, in_stripes(y) ? stripe(x1, y) : gold);
    const int sx = 4, sy = 6, sw = 25, sh = 12;
    for (int y = 0; y < sh; ++y) for (int x = 0; x < sw; ++x) {
        const int cap = (y < 2 || y >= sh - 2) ? (2 - ((y < 2) ? y : (sh - 1 - y))) : 0;
        if (x < cap || x >= sw - cap) continue;
        uint16_t c = lv_hex(0x100408);
        if (y == 0 || x == cap) c = lv_dim(gold, 4, 8);
        else if (y == sh - 1 || x == sw - cap - 1) c = gold;
        b_pix(B, sx + x, sy + y, c);
    }
    lv_banner_back_chevron(B, 15, 12, ink, lv_hex(0xffffff));
}

/* ticker: stripes + scrolling bold text over the whole top bar */
struct LvTickCtx { int span0, span1; };
#if LV_CB
#include "controlbot/lv_controlbot_tint.h"   /* fw-3locks-1116: CONTROLbot v6 tinted ticker (alert stays firmware red) */
#endif
#if LV_CB
static bool lv_cb_tint_active(void) { return !lv_hunt_bar_on() && !LV_BANNER_BACK_LS && (LV_CB_TICKER_ALL || lv_scr == LV_SC_CONTROLBOT || lv_scr == LV_SC_HOME); }   /* pager home uses the same tinted ticker */
#endif
#if LV_MOCK_RADARBOT
/* MOCK only: the same Stripe-Slot back geometry as lv_banner_back_draw, but every colour comes from the live
 * Color UI tint (lv_cb_tint_colors: LV_ACC / LV_HDR of the current theme). The locked red/gold
 * lv_banner_back_draw is left untouched so LOGbot, GIBSON radar, and the games stay pixel-identical. */
static void lv_rs_banner_back_draw(LvBand &B)
{
    if (LV_NO_BANNER_BACK || !lv_rs_on) return;   /* v1.2.32: no banner back; the left pin strip is Back on the RADARbot sub */
    const int x0 = LV_R_BANNER_BACK.x0, y0 = LV_R_BANNER_BACK.y0;
    const int x1 = LV_R_BANNER_BACK.x1, y1 = LV_R_BANNER_BACK.y1;
    const uint16_t acc = lv_hex(lv_cb_g_stripe_a), brt = lv_hex(lv_cb_g_stripe_b);
    const uint16_t ink = lv_hex(lv_cb_g_ink), bg = lv_hex(lv_cb_g_bg);
    const uint16_t hi = lv_hex(lv_mix3(lv_cb_g_ink, 0xffffff, 4, 5));
    const int ph = (int)(lv_now / 40);
    auto stripe = [&](int x, int y) -> uint16_t {
        return (((x + (y <= 3 ? y : -y) + ph) / 5) & 1) ? acc : brt;
    };
    auto in_stripes = [&](int y) { return y <= 3 || y >= 21; };
    for (int y = y0; y <= y1; ++y) for (int x = x0; x <= x1; ++x) {
        uint16_t c = bg;
        if (in_stripes(y)) c = stripe(x, y);
        b_pix(B, x, y, c);
    }
    for (int y = y0; y <= y1; ++y) b_pix(B, x1, y, in_stripes(y) ? stripe(x1, y) : brt);
    const int sx = 4, sy = 6, sw = 25, sh = 12;
    for (int y = 0; y < sh; ++y) for (int x = 0; x < sw; ++x) {
        const int cap = (y < 2 || y >= sh - 2) ? (2 - ((y < 2) ? y : (sh - 1 - y))) : 0;
        if (x < cap || x >= sw - cap) continue;
        uint16_t c = bg;
        if (y == 0 || x == cap) c = lv_dim(brt, 4, 8);
        else if (y == sh - 1 || x == sw - cap - 1) c = brt;
        b_pix(B, sx + x, sy + y, c);
    }
    lv_banner_back_chevron(B, 15, 12, ink, hi);
}
#endif
#ifndef LV_RD_SEL_BANNER_HOOK
#define LV_RD_SEL_BANNER_HOOK 1   /* mock/v1220 item 3 (lv_radar.h LV_RD_SEL_BANNER) */
#endif
#if LV_MOCK_MOGOTCHIBOT
static bool lv_mg_banner_active(void);   /* pager/lv_pager_mogotchibot.h, defined later in this TU */
static void lv_mg_banner_draw(LvBand &B);
static void lv_mg_tick(void);
static const char *lv_mg_feed_tk_line(void);   /* FEED ME / FEEDING TIME when hungry, else 0 */
#endif
#if LV_RD_SEL_BANNER_HOOK
static bool lv_rd_sel_banner(char *name, int n, uint16_t *col);   /* lv_radar.h */
#endif
static void lv_scene_ticker(LvBand &B, void *vctx)
{
    LvTickCtx *c = (LvTickCtx *)vctx;
#if LV_RD_INFO
    if (lv_scr == LV_SC_RADAR && lv_rd_info_on()) { lv_rd_info_draw(B); return; }   /* MOCK 1111 INFO: the file-drop chrome owns the top bar */
#endif
    if (lv_hunt_bar_on()) { lv_hunt_bar(B); return; }   /* hunting: the banner stops scrolling and becomes the hunt bar */
#if LV_MOCK_MOGOTCHIBOT
    if (lv_mg_banner_active()) { lv_mg_banner_draw(B); return; }   /* MOCK: special-edition pet banner, same LV_R_TICK size */
#endif
#if LV_CB
    if (lv_cb_tint_active()) { lv_cb_tint_colors(lv_theme); lv_scene_ticker_tint(B, c->span1);
#if LV_MOCK_RADARBOT
        lv_rs_banner_back_draw(B);   /* MOCK: theme-ink Stripe Slot on the RADARbot sub; no-op on every other HOME page */
#endif
        return; }   /* fw-3locks-1116 */
#endif
#if LV_RD_SEL_BANNER_HOOK
    { char nm[34]; uint16_t dc;   /* mock/v1220 item 3: GIBSON selected tower -> its name, held, in its colour */
      if (lv_rd_sel_banner(nm, 14, &dc)) {
        b_fill(B, B.x0, B.y0, B.w, B.h, lv_dim(dc, 2, 8));
        const int ph = (int)(lv_now / 40);
        for (int y = B.y0; y < B.y0 + B.h; ++y) {
            if (!(y <= 3 || y >= 21)) continue;
            for (int x = B.x0; x < B.x0 + B.w; ++x) { const bool red = (((x + (y <= 3 ? y : -y) + ph) / 5) & 1); b_pix(B, x, y, red ? lv_hex(0xe00000) : dc); }
        }
        /* 2026-12-02: highlighted device name is centered in the banner, not pinned at x=72. */
        { const int tw = nm[0] ? (int)strlen(nm) * 12 - 2 : 0;
          const int xL = (LV_NO_BANNER_BACK || !LV_BANNER_BACK_ON) ? LV_R_TICK.x0 : (LV_R_BANNER_BACK.x1 + 1);
          const int xR = LV_R_TICK.x1;
          int tx = xL + (xR - xL + 1 - tw) / 2; if (tx < xL) tx = xL;
          b_text(B, tx + 1, 6, nm, lv_hex(0x200000), 2);
          b_text(B, tx, 5, nm, dc, 2); }
        lv_banner_back_draw(B);
        return;
      } }
#endif
    const bool flash = lv_tk_alert && ((lv_now / 350) & 1);
    const uint16_t bg = lv_tk_alert ? (flash ? lv_hex(0x6a0000) : lv_hex(0x3a0000)) : lv_hex(0x2a0400);
    b_fill(B, B.x0, B.y0, B.w, B.h, bg);
    const int ph = (int)(lv_now / 40);
    for (int y = B.y0; y < B.y0 + B.h; ++y) {
        if (!(y <= 3 || y >= 21)) continue;
        for (int x = B.x0; x < B.x0 + B.w; ++x) {
            const bool red = (((x + (y <= 3 ? y : -y) + ph) / 5) & 1);
            b_pix(B, x, y, red ? lv_hex(flash ? 0xff2020 : 0xe00000) : lv_hex(0xffb000));
        }
    }
    const int tx = c->span1 + 1 - lv_tk_off;
    const uint16_t ink = lv_tk_alert ? lv_hex(0xffffff) : lv_hex(0xffc830);
    b_text(B, tx + 1, 6, lv_tk_msg, lv_hex(0x200000), 2);
    b_text(B, tx, 5, lv_tk_msg, ink, 2);
    lv_banner_back_draw(B);
}
static int lv_matches(void) { int m = 0; for (int i = 0; i < lv_nf; ++i) if (lv_f[i].alert) ++m; return m; }
static void lv_tk_next(void)
{
    lv_tk_off = 0;
    if (lv_rd_hunt_tk()) return;   /* radar HUNT: the target's live line stays on the ticker */
    if (lv_job != LV_J_NONE) {
        lv_tk_alert = false;
        if (lv_hunt >= 0) {       /* D: name the hunter + the target first, then what it is doing */
            char d[64]; snprintf(d, sizeof d, "%s", LV_HUNT_DESC[lv_hunt]); lv_upcase(d);
            snprintf(lv_tk_msg, sizeof lv_tk_msg, "%s HUNTS %s  SCANNING %s...  %s", LV_HUNT_BOT[lv_hunt], LV_HUNT_WHAT[lv_hunt],
                     lv_job == LV_J_DEAUTH ? "CH HOP" : (lv_job == LV_J_ALL && lv_job_phase) ? "BLE" : (lv_job == LV_J_ALL ? "WIFI" : lv_job_name(lv_job)), d);
            if (lv_job == LV_J_DEAUTH) { char t[48]; snprintf(t, sizeof t, "  CH%d %lu DEAUTH %lu MGMT", lv_deauth_ch, (unsigned long)lv_deauth_n, (unsigned long)lv_mgmt_n); strncat(lv_tk_msg, t, sizeof lv_tk_msg - strlen(lv_tk_msg) - 1); }
            lv_tk_off = 196;      /* start near the left edge so the target reads at once */
            return;
        }
        snprintf(lv_tk_msg, sizeof lv_tk_msg, "SCANNING %s...", (lv_job == LV_J_ALL && lv_job_phase) ? "BLE" : (lv_job == LV_J_ALL ? "WIFI" : lv_job_name(lv_job)));
        return;
    }
    if (lv_nev) {
        snprintf(lv_tk_msg, sizeof lv_tk_msg, "%s", lv_evq[0]); lv_tk_alert = lv_evalert[0];
        memmove(lv_evq[0], lv_evq[1], sizeof lv_evq[0] * 3); memmove(lv_evalert, lv_evalert + 1, 3); --lv_nev;
        return;
    }
    int idx[LV_MAXF], n = 0;
    const int m = lv_hunt_last >= 0 ? lv_matches() : 0;
    for (int i = 0; i < lv_nf; ++i) {
        const LvFind &f = lv_f[i];
        if (m ? f.alert : (lv_focus == 3 ? f.alert : lv_in_mode(f, lv_focus))) idx[n++] = i;
    }
    if (!n) { lv_tk_alert = false; snprintf(lv_tk_msg, sizeof lv_tk_msg, lv_nf ? "NO %s FINDS" : "NO THREATS - TAP SCAN", LV_FOCUS_NAME[lv_focus]); return; }
    if (lv_tk_item >= n) lv_tk_item = 0;
    const LvFind &f = lv_f[idx[lv_tk_item]];
    lv_full_line(f, lv_tk_item + 1, m, lv_tk_msg, sizeof lv_tk_msg);   /* D: each find's full info */
    lv_tk_alert = f.alert;
    ++lv_tk_item;
}
static void lv_ticker_tick(void)
{
#if LV_MOCK_MOGOTCHIBOT
    /* Drain / collect even off the MOGOTCHIbot page so the feed-time line can appear anywhere. */
    lv_mg_tick();
    char tk_save[LV_TKLEN];
    int tk_appended = 0;
    /* Additive, same banner style: the feed-time phrase rotates through at the end of the current line.
     * Not an alert flash. Locked CALbot never reaches here. Restore after draw unless lv_tk_next just replaced the line. */
    if (const char *f = lv_mg_feed_tk_line()) {
        memcpy(tk_save, lv_tk_msg, sizeof tk_save);
        snprintf(lv_tk_msg, sizeof lv_tk_msg, "%s   %s", f, tk_save);   /* feed-time leads, then the normal line scrolls in behind it */
        tk_appended = 1;
    }
#endif
    const LvRect r = LV_R_TICK;
    const int w = (int)strlen(lv_tk_msg) * 12;
    {   /* v1.2.35: time-based advance (was a fixed lv_speed+1 px per call, so banner speed = 2 x fps and changed with every screen's frame cost).
         * (lv_speed+1) px per 30 ms of real time (lv_now), remainder carried; a 30 ms frame steps exactly lv_speed+1 px as before. dt > 200 ms (a pause) restarts at 30. */
        static uint32_t tk_t = 0; static uint8_t tk_rem = 0;
        uint32_t dt = tk_t ? (uint32_t)(lv_now - tk_t) : 30u; tk_t = lv_now; if (dt > 200u) dt = 30u;
        const uint32_t acc = tk_rem + dt * (uint32_t)(lv_speed + 1); tk_rem = (uint8_t)(acc % 30u);
        if (!lv_hunt_bar_on()) lv_tk_off += (int)(acc / 30u);
    }
    if (lv_tk_off > (r.x1 - r.x0 + 1) + w) lv_tk_next();
    LvTickCtx c{r.x0, r.x1};
#if LV_CB
    lv_render(lv_cb_tint_active() ? lv_blit_hw : lv_blit, r, lv_scene_ticker, &c);   /* fw-3locks-1116: tinted banner = final colours */
#else
    lv_render(lv_blit, r, lv_scene_ticker, &c);
#endif
#if LV_MOCK_MOGOTCHIBOT
    if (tk_appended && lv_tk_off != 0) memcpy(lv_tk_msg, tk_save, sizeof tk_save);
#endif
}

/* ---------- SCANbot: device-emoji category grid + sublists (item 13) ----------
 * The four tabs under SCANbot (ALL / WIFI / BT / DEAUTH) are gone; their room and the old results box are one
 * grid of emoji categories. Tap a category -> its sublist (the Gibson-crew drop-down accordion rebuilt as a
 * paged list); tap a row -> ticker shows its full info; tap it again -> detail. BACKbot steps back out. */
#define LV_CAT_GRID -1
#define LV_CAT_DEAUTH 99
static int lv_cat = LV_CAT_GRID, lv_cpage = 0;
static int lv_cat_rows(int *idx) /* finds of the open category, view order */
{
    int all[LV_MAXF]; const int n = lv_view(all); int k = 0;
    for (int i = 0; i < n; ++i) if (lv_f[all[i]].icon == lv_cat) idx[k++] = all[i];
    return k;
}

/* ---------- BACKbot: the return control (replaces the crown; one level up, else GIBSONbot home) ----------
 * A nameless square bot: a black-framed hot-pink square face with two eyes (the SCANbot/TERMINALbot face style:
 * light top-left bevel, dark bottom-right, a diagonal shine) and one row of gold pins on every side.
 * 19x19 (15x15 face + 2 px pins each side), hugging the bottom-right corner on every non-home screen so the face covers
 * the right mounting-hole ring (228..234, 308..314); the top pins overlap the 5V pin art (allowed); GND, the 5V label
 * and the terminal box (right edge x209) stay clear. TTY keeps it top-right (CLOSE's slot). It is a deco tint: the art
 * around it is the real clip (from the shadow). BACKBOT_FACE is the one face-colour constant. */
#ifndef BACKBOT_FACE_SEL
#define BACKBOT_FACE_SEL 3          /* 0 orange, 1 hot red, 2 neon cyan, 3 hot pink (default) */
#endif
static const uint32_t BACKBOT_FACES[4][4] = {{0x8a3200, 0xe06000, 0xff8c1a, 0xffc878}, {0x780010, 0xd01022, 0xff3040, 0xff9a9a},
                                             {0x005e6c, 0x00b4cc, 0x1ef0ff, 0xb4ffff}, {0x780050, 0xd0208c, 0xff44b4, 0xffa8dc}};
static int lv_backbot_face = BACKBOT_FACE_SEL;
#define BACKBOT_FACE (BACKBOT_FACES[lv_backbot_face])
#define BACKBOT_FS 15                                             /* square face side (incl. black frame) */
#define BACKBOT_W (BACKBOT_FS + 4)                                /* + 2 px pins on each side */
#define BACKBOT_H (BACKBOT_FS + 4)
static const LvRect LV_R_BACKBOT = {240 - BACKBOT_W, 320 - BACKBOT_H, 239, 319}; /* {221,301,239,319}: bottom-right corner, over the hole ring */
static const LvRect LV_R_BACKBOT_HIT = {210, 289, 239, 319}; /* finger target incl. slop (30x31); corner buttons end x205 */
static void lv_draw_backbot(LvBand &B, int x0, int y0)
{
    (void)B; (void)x0; (void)y0; return;   /* v1.2.8: corner BACKbot removed */

    const uint16_t gold = lv_hex(0xc8a24a), gold_hi = lv_hex(0xf0d080);
    const int S = BACKBOT_FS, fx = x0 + 2, fy = y0 + (BACKBOT_H - S) / 2;
    /* one row of pins on each of the four sides: 2x2 gold, light top row, 1 px gaps */
    for (int i = 0; i < 5; ++i) {
        const int py = fy + 1 + i * 3;
        b_fill(B, x0, py, 2, 2, gold); b_fill(B, fx + S, py, 2, 2, gold);
        b_fill(B, x0, py, 2, 1, gold_hi); b_fill(B, fx + S, py, 2, 1, gold_hi);
        const int px = fx + 1 + i * 3;
        b_fill(B, px, y0, 2, 2, gold); b_fill(B, px, fy + S, 2, 2, gold); b_fill(B, px, y0, 2, 1, gold_hi); b_fill(B, px, fy + S, 2, 1, gold_hi);
    }
    /* face: black frame, pink square with bevel + diagonal shine, two black eyes */
    b_fill(B, fx, fy, S, S, 0x0000);
    const uint32_t *F = BACKBOT_FACE;
    const int n = S - 2;
    for (int y = 0; y < n; ++y) for (int x = 0; x < n; ++x) {
        uint32_t c;
        if (y == 0 || x == 0) c = F[3];
        else if (y == n - 1 || x == n - 1) c = F[0];
        else { const int d = x + y; c = (d >= 9 && d <= 10) ? F[3] : (d < 9 ? F[2] : F[1]); }
        b_pix(B, fx + 1 + x, fy + 1 + y, lv_hex(c));
    }
    b_fill(B, fx + 4, fy + 4, 3, 3, 0x0000); b_fill(B, fx + 8, fy + 4, 3, 3, 0x0000);
}

#ifndef LV_MO_BG
#define LV_MO_BG 1   /* MOCK dojo-10-pillars 2026-11-21 (Mobandy pick): brown grid on. MOCK dojo-white-bg 2026-11-21: Dojo floor + wall only. 0 = locked tatami / shoji; 1 = A: solid white, Dojo-brown grid (MO11_SEAM); 2 = B: solid white, black grid */
#endif
#include "lv_radar.h"
#include "lv_scanbot_game.h"   /* radar-world helpers shared by DOWNLOAD and the Dojo (HOT COLD HUNT itself removed in v1.2.28) */
#include "lv_scanbot_download.h"   /* MOCK 1112: SCANbot DOWNLOAD (LV_DL_GAME) */
#include "lv_inside_towers.h"   /* MOCK 1112: INSIDE TOWERS (LV_MO_INSIDE / LV_CT_INSIDE / LV_TR_INSIDE) */
#if LV_CB
static const char *lv_back(void);
static void lv_go_soon(int scr, const char *tty_cmd);
static void lv_pad_snap(const LvRect *R, int n, int &x, int &y);   /* v1.1: CONTROLbot panel taps snap like every other screen (defined below) */
#include "controlbot/lv_controlbot_screen.h"   /* fw-3locks-1116: CONTROLbot v6 */
#include "pager/lv_pager.h"                    /* fw-bigbot-1117: pager is the new home */
#endif
#if LV_TERM_PS
#include "lv_term_ps.h"   /* MOCK 2026-11-25: PowerShell + Matrix area-scan (LV_SC_TPS) */
#endif

/* v1.2.30 (Mobandy 2:22 PM "the folders are very slow responsive"): screens whose frame can run past one touch sample get the
 * touch panel read after every band (lv_ui.cpp ui_band_hook; the host sim's rtap model uses the same predicate). It was the Dojo
 * only; the GIBSON radar's folder frames run ~35-50 ms on the CYD, long enough to swallow a quick folder tap. */
static inline bool lv_band_touch_scr(void) { return lv_scr == LV_SC_RADAR
#if LV_MO_INSIDE
    || lv_scr == LV_SC_MO
#endif
#if LV_MOCK_MOGOTCHIBOT
    || lv_mg_active()   /* v1.2.33 field: awake pet page can run past one touch sample (rain + LCD banner + termlist) */
#endif
    ; }
/* ---------- flow ---------- */
static uint32_t lv_flash_t = 0;
static int lv_soon_kind = 0, lv_soon_scr = 0; static uint32_t lv_soon_t = 0;
static void lv_go(int s)
{
    lv_dr_inval_all();   /* v1.2.17: a new screen owns every panel row */
    const int prev = lv_scr;
    if (prev == LV_SC_RADAR && s != LV_SC_RADAR) lv_radar_leave();   /* leaving releases a lock and ends a hunt */
#if LV_DL_GAME
    if (prev == LV_SC_DL && s != LV_SC_DL) lv_dl_leave();
#endif
#if LV_MO_INSIDE
    if (prev == LV_SC_MO && s != LV_SC_MO) { mo_emb_free_all(); lv_tk_alert = false; lv_tk_next(); }   /* v1.2.1: the Dojo hands its emblem cache back; v1.2.10: and its banner text (it leaked onto GIBSON) */
    if (prev == LV_SC_TPSG2 && s != LV_SC_TPSG2 && s != LV_SC_MO)
        lv_term_from_mo = false;   /* v1.2.10/v1.2.23: left the Dojo's TERMINALbot screen some other way */
#endif
    /* item 14: tear the radio down when heading home so no scan/deauth/hunt is left running across screens */
    if (prev != s && lv_job != LV_J_NONE && s == LV_SC_HOME) lv_job_stop();
    if (s == LV_SC_RADAR && prev != LV_SC_RADAR) lv_rd_from = prev;
#if LV_CB
    if (s == LV_SC_CONTROLBOT) { lv_pg_set_page(LV_PG_CTL); s = LV_SC_HOME; }   /* go ctl / old chip -> pager CONTROLbot page */
    if (prev == LV_SC_HOME && s != LV_SC_HOME) lv_pg_leave_cache();      /* v1.2.1: leaving the pager hands its heap back */
#endif
    lv_scr = s; lv_enter = true;
    lv_flash_r = {0, 0, -1, -1}; lv_soon_kind = 0;
#if LV_CB
    if (s == LV_SC_HOME) lv_pg_enter();   /* pager draws itself; no home clip */
#endif
    if (s == LV_SC_RADAR) lv_radar_enter();
#if LV_DL_GAME
    if (s == LV_SC_DL && prev != LV_SC_DL) lv_dl_boot();   /* mock 2026-11-20: slot-picker intro. NEXT/RETRY and sim dllevel still call lv_dl_enter (level typist). */
#endif
#if LV_MO_INSIDE
    if (s == LV_SC_MO && prev != LV_SC_MO) itw_mo_enter();
#endif
#if LV_CB
    if (s == LV_SC_CONTROLBOT) lv_cb_enter();
#endif
#if LV_CT_INSIDE
    if (s == LV_SC_CT && prev != LV_SC_CT) itw_ct_enter();
#endif
#if LV_TR_INSIDE
    if (s == LV_SC_TR && prev != LV_SC_TR) itw_tr_enter();
#endif
#if LV_TERM_PS
    { const bool tp = (prev == LV_SC_TPS || prev == LV_SC_TPSB || prev == LV_SC_TPSC || prev == LV_SC_TPSD || prev == LV_SC_TPSE || prev == LV_SC_TPSF || prev == LV_SC_TPSG || prev == LV_SC_TPSF2 || prev == LV_SC_TPSG2);
      const bool ts = (s == LV_SC_TPS || s == LV_SC_TPSB || s == LV_SC_TPSC || s == LV_SC_TPSD || s == LV_SC_TPSE || s == LV_SC_TPSF || s == LV_SC_TPSG || s == LV_SC_TPSF2 || s == LV_SC_TPSG2);
      if (tp && !ts) lv_tps_leave();
      if (ts && prev != s) lv_tps_enter(); }
#endif
}
/* ---------- CALbot: power-on touch calibration screen (CALbot -> BOOTbot -> GIBSONbot home) ----------
 * The board is the user's approved CALbot design, replayed from src/live/lv_calbot_art.h (generated from the
 * LOCKED refs by tools/livescan/make_calbot_art.py): the CAL OK frame is the base image and every part that moves
 * (centre chip face, the four corner chips' faces / antennas / labels / gold traces, CAL n OF 4 status, rail
 * pins, tabs, cursor) is a variant picked from the cal state and the 100 ms beat since CALbot opened, exactly as
 * the reference flow. The two terminal lines are live glcd text ("cal 1/4 TOP LEFT" / "hold the chip 1.5s").
 * Capture order is clockwise as on the board: 1 TOP LEFT, 2 TOP RIGHT, 3 BOTTOM RIGHT, 4 BOTTOM LEFT.
 * A hold is 1.5 s: 32 raw XPT2046 samples >= 45 ms apart, rejected if the spread is >= 150 raw (old rule), else
 * the mean of the middle 16. The four chip centres are fitted with a least-squares affine screen->raw map and
 * extrapolated to the TRUE corners, so NVS keeps exactly the old 8-point LovyanGFX matrix (botcorps c0..c7, cv). */
#include "lv_calbot_art.h"
static const int16_t LV_CAL_PT[4][2] = {{52, 51}, {187, 51}, {187, 222}, {52, 222}};   /* face centres TL TR BR BL (match LVC_EL face1..4) */
static const char *const LV_CAL_NAME[4] = {"TOP LEFT", "TOP RIGHT", "BOTTOM RIGHT", "BOTTOM LEFT"};
enum { LV_CAL_NVS = 0, LV_CAL_RUN = 1, LV_CAL_OK = 2, LV_CAL_KEPT = 3 };
#define LV_CAL_NS 32                         /* samples per hold, >= 45 ms apart, hold done at 1.5 s */
#define LV_CAL_HOLD_MS 1500
static int lv_cal_phase = LV_CAL_RUN, lv_cal_n = 0, lv_cal_ns = 0, lv_cal_msg = 0;
static bool lv_cal_nvs = false, lv_cal_lift = false, lv_cal_saved = false, lv_cal_done = false;
static uint32_t lv_cal_open, lv_cal_t0, lv_cal_last, lv_cal_up_t, lv_cal_hold0, lv_cal_deadline, lv_cal_msg_t, lv_cal_lock_t[4];
static int lv_cal_sx[LV_CAL_NS], lv_cal_sy[LV_CAL_NS];
static uint16_t lv_cal_med[4][2], lv_cal_c8[8];
/* line-2 notices: 1 spread, 2 released early, 3 nvs save failed (shown for LV_CAL_MSG_MS[msg]) */
static const char *const LV_CAL_MSG[] = {"", "hold still - try again", "released early - hold ", "nvs save failed"};
/* (the reference draws "released early - hold" with a trailing blank: its scan rule starts one cell later) */
static const uint16_t LV_CAL_MSG_MS[] = {0, 700, 500, 1500};

/* 4 medians at the chip centres -> raw at the 4 true corners (c0..c7). Pure math, host-testable. */
/* rot2: the CALbot screen runs at setRotation(2) (portrait, USB at the bottom), which is the native panel turned
 * 180 deg. The c0..c7 LovyanGFX stores are for the NATIVE corners (rotation 0 order), so native corner (tx,ty) is
 * screen point (239-tx, 319-ty) here: evaluate the fit there. rot2 = 0 (ORIENT FLIP, setRotation 0) is identity. */
static void lv_cal_solve(const uint16_t med[4][2], uint16_t out[8], int rot2)
{
    for (int ax = 0; ax < 2; ++ax) {          /* fit raw = a + b*sx + c*sy (least squares over 4 points) */
        double S[3][4] = {{0}};
        for (int i = 0; i < 4; ++i) {
            const double v[3] = {1.0, (double)LV_CAL_PT[i][0], (double)LV_CAL_PT[i][1]};
            for (int r = 0; r < 3; ++r) { for (int c = 0; c < 3; ++c) S[r][c] += v[r] * v[c]; S[r][3] += v[r] * med[i][ax]; }
        }
        for (int p = 0; p < 3; ++p) {         /* Gauss-Jordan, the 3x3 is well conditioned (rectangle) */
            for (int r = 0; r < 3; ++r) if (r != p) {
                const double f = S[r][p] / S[p][p];
                for (int c = p; c < 4; ++c) S[r][c] -= f * S[p][c];
            }
        }
        const double a = S[0][3] / S[0][0], b = S[1][3] / S[1][1], c = S[2][3] / S[2][2];
        for (int i = 0; i < 4; ++i) {
            const int tx = (i & 2) ? 239 : 0, ty = (i & 1) ? 319 : 0;   /* LovyanGFX corner order (native) */
            const int sx = rot2 ? 239 - tx : tx, sy = rot2 ? 319 - ty : ty;
            double v = a + b * sx + c * sy + 0.5;
            if (v < 0) v = 0; if (v > 4095) v = 4095;
            out[i * 2 + ax] = (uint16_t)v;
        }
    }
}
static void lv_cal_start_run(uint32_t now)
{
    lv_cal_phase = LV_CAL_RUN; lv_cal_n = 0; lv_cal_ns = 0; lv_cal_lift = true; lv_cal_msg = 0; lv_cal_done = false;
    lv_cal_deadline = now + 15000;
    for (int i = 0; i < 4; ++i) lv_cal_lock_t[i] = 0;
}
static void lv_cal_note(int m, uint32_t now) { lv_cal_msg = m; lv_cal_msg_t = now; }
static void lv_cal_finish(uint32_t now)
{
    lv_cal_solve(lv_cal_med, lv_cal_c8, lv_flip ? 0 : 1);
    const bool ok = lv_radio && lv_radio->cal_save && lv_radio->cal_save(lv_cal_c8);
    if (ok) { lv_cal_phase = LV_CAL_OK; lv_cal_saved = true; lv_cal_t0 = now; lv_cal_msg = 0; return; }
    if (lv_cal_nvs) { lv_cal_phase = LV_CAL_KEPT; lv_cal_t0 = now; lv_cal_note(3, now); return; }  /* old cal still applied */
    lv_cal_start_run(now); lv_cal_note(3, now);
}
/* the held chip: hold the samples, lock it 100 ms after the hold completes (100% shown for one beat) */
static void lv_cal_lock_due(uint32_t now)
{
    if (lv_cal_phase != LV_CAL_RUN || !lv_cal_done || (int32_t)(now - lv_cal_hold0) < LV_CAL_HOLD_MS + 100) return;
    lv_cal_done = false; lv_cal_ns = 0;
    lv_cal_lock_t[lv_cal_n] = lv_cal_hold0 + LV_CAL_HOLD_MS + 100;
    lv_cal_deadline = now + 15000;
    if (++lv_cal_n == 4) lv_cal_finish(now);
}
/* Firmware feeds the RAW touch every loop while lv_scr == LV_SC_CAL. */
static void lv_cal_raw(bool down, int rx, int ry, uint32_t now)
{
    if (lv_scr != LV_SC_CAL) return;
    if (lv_cal_phase == LV_CAL_NVS) {                 /* saved cal: hold the glass 1 s to redo it */
        if (!down) { lv_cal_hold0 = 0; return; }
        if (!lv_cal_hold0) lv_cal_hold0 = now ? now : 1;
        if ((int32_t)(now - lv_cal_hold0) >= 1000) lv_cal_start_run(now);
        return;
    }
    if (lv_cal_phase != LV_CAL_RUN) return;
    lv_cal_lock_due(now);
    if (lv_cal_phase != LV_CAL_RUN || lv_cal_done) return;
    if (lv_cal_lift) { if (!down) lv_cal_lift = false; return; }
    if (!down) {                                      /* resistive drop-outs: > 40 ms up ends the hold early */
        if (lv_cal_ns && (int32_t)(now - lv_cal_up_t) > 40) { lv_cal_ns = 0; lv_cal_note(2, now); }
        return;
    }
    lv_cal_up_t = now;
    if (!lv_cal_ns) { lv_cal_hold0 = now; if (lv_cal_msg == 2) lv_cal_msg = 0; }
    else if ((int32_t)(now - lv_cal_last) < 45) goto check;
    if (lv_cal_ns < LV_CAL_NS) { lv_cal_last = now; lv_cal_sx[lv_cal_ns] = rx; lv_cal_sy[lv_cal_ns] = ry; ++lv_cal_ns; }
check:
    if (lv_cal_ns < LV_CAL_NS || (int32_t)(now - lv_cal_hold0) < LV_CAL_HOLD_MS) return;
    {
        int sx[LV_CAL_NS], sy[LV_CAL_NS];
        for (int k = 0; k < LV_CAL_NS; ++k) { sx[k] = lv_cal_sx[k]; sy[k] = lv_cal_sy[k]; }
        for (int a = 0; a < LV_CAL_NS - 1; ++a) for (int b = a + 1; b < LV_CAL_NS; ++b) {
            if (sx[a] > sx[b]) { int t = sx[a]; sx[a] = sx[b]; sx[b] = t; }
            if (sy[a] > sy[b]) { int t = sy[a]; sy[a] = sy[b]; sy[b] = t; }
        }
        lv_cal_lift = true;
        if (sx[LV_CAL_NS - 1] - sx[0] >= 150 || sy[LV_CAL_NS - 1] - sy[0] >= 150) { lv_cal_ns = 0; lv_cal_note(1, now); return; }
        int mx = 0, my = 0;                           /* mean of the middle half (outliers dropped) */
        for (int k = LV_CAL_NS / 4; k < LV_CAL_NS * 3 / 4; ++k) { mx += sx[k]; my += sy[k]; }
        lv_cal_med[lv_cal_n][0] = (uint16_t)((mx + LV_CAL_NS / 4) / (LV_CAL_NS / 2)); lv_cal_med[lv_cal_n][1] = (uint16_t)((my + LV_CAL_NS / 4) / (LV_CAL_NS / 2));
        lv_cal_done = true;                           /* 100% + lime antenna for one beat, then locked */
    }
}

/* ---- what the board shows at time now: one variant per art element + the two terminal lines ---- */
struct LvCalView { uint8_t v[LVC_NE]; uint16_t rule; char l1[24], l2[24]; };
static LvCalView lv_cal_view;
static void lv_cal_compute(LvCalView &V, uint32_t now)
{
    const uint32_t ms = now - lv_cal_open, f = ms / 100;
    const int pb = (int)(((f + 2) / 9) & 1);
    const bool run = lv_cal_phase == LV_CAL_RUN;
    const int n = run ? lv_cal_n : (lv_cal_phase == LV_CAL_KEPT ? lv_cal_n : 4);
    const int32_t e = (run && (lv_cal_ns || lv_cal_done)) ? (int32_t)(now - lv_cal_hold0) : -1;
    static const uint8_t LBL_BLINK[7] = {1, 1, 2, 1, 2, 1, 2};
    V.v[LVC_E_CTR] = (uint8_t)pb;
    for (int i = 0; i < 4; ++i) {
        const int b = LVC_E_FACE1 + i * 4;            /* face, ant, lbl, tr */
        V.v[b] = (uint8_t)((i <= n ? 2 : 0) + pb);
        uint8_t a = 0, t;
        if (i < n) { a = 15; t = 17; }
        else if (i > n) t = 0;
        else if (e >= LV_CAL_HOLD_MS) { a = 15; t = 2; }
        else if (e >= 100) { a = (uint8_t)(e / 100); t = (uint8_t)(2 + e / 100); }
        else t = (f % 5) >= 3 ? 2 : 1;
        V.v[b + 1] = a; V.v[b + 3] = t;
        const uint32_t d = (i < n && lv_cal_lock_t[i]) ? (now - lv_cal_lock_t[i]) / 100 : 99;
        V.v[b + 2] = d < 7 ? LBL_BLINK[d] : 0;
    }
    V.v[LVC_E_STATUS] = (uint8_t)n;
    static const uint8_t PIN_OFF[5] = {12, 16, 20, 32, 36};
    for (int j = 0; j < 5; ++j) V.v[LVC_E_PIN1 + j] = (uint8_t)(((f + 48 * 8 - PIN_OFF[j]) % 48) < 4);
    const int g = (int)(f % 16);
    V.v[LVC_E_TAB1] = g >= 8 && g < 12; V.v[LVC_E_TAB2] = g >= 12; V.v[LVC_E_TAB3] = g >= 4; V.v[LVC_E_TAB4] = g >= 4 && g < 8;
    V.v[LVC_E_CURSOR] = ((ms + 920) % 1058) < 545;
    V.rule = LVC_RULE[f % (sizeof LVC_RULE / sizeof LVC_RULE[0])];
    const bool msg = lv_cal_msg && (int32_t)(now - lv_cal_msg_t) < LV_CAL_MSG_MS[lv_cal_msg];
    if (lv_cal_phase == LV_CAL_NVS) { snprintf(V.l1, 24, "saved cal loaded 4/4"); snprintf(V.l2, 24, "hold 1s to recal"); }
    else if (lv_cal_phase == LV_CAL_OK) { snprintf(V.l1, 24, "touch cal ok 4/4 saved"); snprintf(V.l2, 24, "starting BOOTbot"); }
    else if (lv_cal_phase == LV_CAL_KEPT) { snprintf(V.l1, 24, msg ? "nvs save failed" : "cal timeout 15s"); snprintf(V.l2, 24, "saved cal kept"); }
    else {
        snprintf(V.l1, 24, "cal %d/4 %s", n + 1, LV_CAL_NAME[n]);
        if (e >= 100) snprintf(V.l2, 24, "holding %d%%", e >= LV_CAL_HOLD_MS ? 100 : (int)(e / 15));
        else if (n && (int32_t)(now - lv_cal_lock_t[n - 1]) < 700) snprintf(V.l2, 24, "cal %d locked", n);
        else if (msg) snprintf(V.l2, 24, "%s", LV_CAL_MSG[lv_cal_msg]);
        else snprintf(V.l2, 24, "hold the chip 1.5s");
    }
}
/* palette-RLE decode of one element variant into the band (255 = leave the base) */
static void lv_cal_el(LvBand &B, int el, int var)
{
    const LvcElem &E = LVC_EL[el];
    if (E.y1 < B.y0 || E.y0 >= B.y0 + B.h || E.x1 < B.x0 || E.x0 >= B.x0 + B.w) return;
    const int w = E.x1 - E.x0 + 1;
    const uint8_t *p = LVC_VAR + LVC_VOFF[E.v0 + var], *end = LVC_VAR + LVC_VOFF[E.v0 + var + 1];
    for (int k = 0; p < end; p += 2) {
        const int cnt = p[0], c = p[1];
        if (c != 255) for (int j = 0; j < cnt; ++j) b_pix(B, E.x0 + (k + j) % w, E.y0 + (k + j) / w, LVC_PAL[c]);
        k += cnt;
    }
}
static void lv_scene_cal(LvBand &B, void *)
{
    for (int y = B.y0; y < B.y0 + B.h; ++y) {         /* base = the approved CAL OK frame */
        const uint8_t *p = LVC_BASE + LVC_BASE_ROW[y];
        uint16_t *row = B.px + (y - B.y0) * B.w;
        for (int x = 0; x < 240; p += 2) {
            const int x1 = x + p[0];
            const int a = x > B.x0 ? x : B.x0, b = x1 < B.x0 + B.w ? x1 : B.x0 + B.w;
            for (int xx = a; xx < b; ++xx) row[xx - B.x0] = LVC_PAL[p[1]];
            x = x1;
        }
    }
    const LvCalView &V = lv_cal_view;
    for (int el = 0; el < LVC_NE; ++el) lv_cal_el(B, el, V.v[el]);
    if (B.y0 > 290 || B.y0 + B.h <= 275) return;      /* terminal: two glcd lines + the scan rule */
    b_fill(B, 37, 275, 139, 16, 0);
    b_text(B, 39, 275, V.l1, LVC_INK); b_text(B, 39, 283, V.l2, LVC_INK);
    const int r = V.rule, x = 39 + 6 * (int)strlen(r <= 282 ? V.l1 : V.l2);
    b_fill(B, 37, r, 2, 1, LVC_RULE_C);
    if (x <= 175) b_fill(B, x, r, 176 - x, 1, LVC_RULE_C);
}
static const LvRect LV_R_CAL_TERM = {37, 275, 175, 290};
/* v1.2.1 (Mobandy 2026-11-17 8:26 AM ET "get rid of the morpheus intro"): after CALbot the CYD goes straight to the pager.
 * The MORPHEUSbot BOOTING / ACCESS GRANTED / GIBSONbot JACK IN clip (LK_S_BOOT) no longer plays at power-on; "go boot" still replays it. */
#if LV_CB
#define LV_CAL_EXIT LV_SC_HOME
#else
#define LV_CAL_EXIT LV_SC_BOOT
#endif
static void lv_cal_tick(uint32_t now)
{
    lv_cal_lock_due(now);
    if (lv_cal_phase == LV_CAL_NVS && !lv_cal_hold0 && (int32_t)(now - lv_cal_t0) >= 2000) { lv_go(LV_CAL_EXIT); lv_clip_t = now; return; }
    if ((lv_cal_phase == LV_CAL_OK || lv_cal_phase == LV_CAL_KEPT) && (int32_t)(now - lv_cal_t0) >= 1300) { lv_go(LV_CAL_EXIT); lv_clip_t = now; return; }
    if (lv_cal_phase == LV_CAL_RUN && lv_cal_nvs && !lv_cal_ns && !lv_cal_done && (int32_t)(now - lv_cal_deadline) >= 0) {
        lv_cal_phase = LV_CAL_KEPT; lv_cal_saved = false; lv_cal_msg = 0; lv_cal_t0 = now;   /* old cal untouched */
    }
    LvCalView V; memset(&V, 0, sizeof V);
    lv_cal_compute(V, now);
    const LvCalView old = lv_cal_view;
    lv_cal_view = V;
    if (lv_enter) { lv_render(lv_blit, {0, 0, 239, 319}, lv_scene_cal, 0); lv_enter = false; return; }
    for (int el = 0; el < LVC_NE; ++el)
        if (V.v[el] != old.v[el]) { const LvcElem &E = LVC_EL[el]; lv_render(lv_blit, {E.x0, E.y0, E.x1, E.y1}, lv_scene_cal, 0); }
    if (V.rule != old.rule || strcmp(V.l1, old.l1) || strcmp(V.l2, old.l2)) lv_render(lv_blit, LV_R_CAL_TERM, lv_scene_cal, 0);
}

/* item 2: brief brighten flash on whatever was pressed. v1.2.28: every screen left redraws itself (RADAR, DL, Dojo,
 * pager, CONTROLbot, G2 returned early from the old lv_flash_repaint; CALbot never presses), so a press only records
 * the rect + time that those screens read; the clip tints / overlays it used to repaint are removed. */
static void lv_press(LvRect r)
{
    lv_flash_r = r; lv_flash_t = lv_now;
}
static void lv_go_soon(int scr, const char *tty_cmd)   /* navigate after the flash has been seen (~110 ms) */
{
    if (tty_cmd) return;   /* v1.2.28: the TTY page is removed; a TTY command route does nothing */
    lv_soon_kind = 1; lv_soon_scr = scr; lv_soon_t = lv_now;
}

/* public API */
/* cal_valid: a cv=3 8-point cal (cv 3: targets moved to face centres, forces one recal) is already in NVS (and was applied at display begin). flip: NVS ORIENT setting. */
/* Issue 2: on the multi themes (SYNTHWAVE / AURORA / PRISM / GLITCH) every overlay pixel drawn in the theme's
 * LV_ACC / LV_FRAME / LV_HDR / LV_ACCD sentinel takes the theme ink at its screen position on the way out. The
 * pixels are always lv_bandbuf or a line buffer of ours, consumed by this one blit, so they are re-inked in place. */
static void lv_theme_ink(int x, int y, int w, int h, const uint16_t *px)   /* v1.2.17: lv_blit_theme's re-ink, unchanged, split out */
{
    if (lv_multi_theme(lv_theme)) {
        const int t = lv_theme;
        const uint16_t sa = lv_hex(LV_ACC[t]), sf = lv_hex(LV_FRAME[t]), sh = lv_hex(LV_HDR[t]), sd = lv_hex(LV_ACCD[t]);
        uint16_t *p = (uint16_t *)px;
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) {
            uint16_t &v = p[r * w + c];
            if (v != sa && v != sf && v != sh && v != sd) continue;
            const uint32_t T = lv_theme_at(t, x + c, y + r);
            v = (v == sh) ? lv_hex(lv_mix3(T, 0xffffff, 2, 5)) : (v == sd) ? lv_hex(lv_mix3(T, 0x000000, 59, 100)) : lv_hex(T);
        }
    }
}
static void lv_blit_theme(int x, int y, int w, int h, const uint16_t *px) { lv_theme_ink(x, y, w, h, px); lv_blit_hw(x, y, w, h, px); }
/* ---- v1.2.17 dirty rows ----
 * lv_dr_h[y] = hash of the 240 final pixels last pushed to panel row y by a dirty blit; lv_dr_ok bit y = that row on the
 * panel is still exactly those pixels. EVERY other way onto the panel (lv_blit_hw, which lv_blit_theme and every other
 * render use) is wrapped to clear the rows it touches; lv_go and ORIENT clear all.
 * A dirty blit pushes runs of changed rows straight from the band (same zero-copy DMA path) and skips the rest, so the
 * panel ends every frame with the same pixels as a full push. Insurance against a hash collision: each row is pushed
 * anyway once every 32 frames (1/32 of the rows per frame). RAM: 1,280 B hashes + 40 B bits (BSS). No panel readback (there is no MISO). */
/* v1.2.17 build: lv_dr_h lives on the heap (calloc in lv_begin), not BSS: with the SD slot I/O linked, dram0 overflowed by
 * 1,088 B. No heap -> every dirty blit is a plain full push (same pixels). */
static uint32_t *lv_dr_h = nullptr; static uint8_t lv_dr_ok[40]; static uint32_t lv_dr_n = 0; static bool lv_dr_in = false;
static lv_blit_fn lv_blit_panel;
static inline void lv_dr_inval(int y0, int y1)
{
    if (lv_dr_in) return;
    if (y0 < 0) y0 = 0; if (y1 > 319) y1 = 319;
    for (int y = y0; y <= y1; ++y) lv_dr_ok[y >> 3] &= (uint8_t)~(1u << (y & 7));
}
static void lv_dr_inval_all(void) { memset(lv_dr_ok, 0, sizeof lv_dr_ok); }
static void lv_hw_tracked(int x, int y, int w, int h, const uint16_t *px) { lv_dr_inval(y, y + h - 1); lv_blit_panel(x, y, w, h, px); }
static inline uint32_t lv_dr_hash(const uint16_t *p, int y)   /* 2-lane FNV-1a over the row's 120 words + final mix */
{   /* each lane step is a bijection of its state, so a row that differs in any ONE word always hashes differently */
    const uint32_t *q = (const uint32_t *)p; uint32_t a = 0x811c9dc5u ^ (uint32_t)y, b = 0x9747b28cu;
    for (int i = 0; i < 120; i += 2) { a = (a ^ q[i]) * 0x01000193u; b = (b ^ q[i + 1]) * 0x01000193u; }
    a ^= (b << 16) | (b >> 16); a ^= a >> 16; a *= 0x85ebca6bu; a ^= a >> 13; return a;
}
static void lv_dr_push(int x, int y, int w, int h, const uint16_t *px)
{
    if (!lv_dr_h || x != 0 || w != 240 || ((uintptr_t)px & 3)) { lv_hw_tracked(x, y, w, h, px); return; }   /* not whole rows (or no hash table): plain push */
    { static uint32_t t = 0; if (lv_now != t) { t = lv_now; ++lv_dr_n; } }   /* one count per frame (lv_tick sets lv_now once) */
    int run = -1;
    for (int r = 0; r <= h; ++r) {
        bool need = false;
        if (r < h) {
            const int yy = y + r; const uint32_t hv = lv_dr_hash(px + r * 240, yy);
            const bool ok = lv_dr_ok[yy >> 3] >> (yy & 7) & 1;
            need = !ok || lv_dr_h[yy] != hv || ((uint32_t)yy & 31) == (lv_dr_n & 31);
            lv_dr_h[yy] = hv; lv_dr_ok[yy >> 3] |= (uint8_t)(1u << (yy & 7));
        }
        if (need && run < 0) run = r;
        if (!need && run >= 0) { lv_dr_in = true; lv_blit_panel(0, y + run, 240, r - run, px + run * 240); lv_dr_in = false; run = -1; }
    }
}
static void lv_blit_dirty(int x, int y, int w, int h, const uint16_t *px) { lv_theme_ink(x, y, w, h, px); lv_dr_push(x, y, w, h, px); }
static void lv_blit_dirty_hw(int x, int y, int w, int h, const uint16_t *px) { lv_dr_push(x, y, w, h, px); }
static void lv_begin(const LvRadio *radio, lv_blit_fn blit, int theme, uint32_t now, bool cal_valid)
{
    lv_radio = radio; lv_blit_panel = blit; lv_blit_hw = lv_hw_tracked; lv_blit = lv_blit_theme; lv_dr_inval_all();
    if (!lv_dr_h) lv_dr_h = (uint32_t *)calloc(320, sizeof(uint32_t));   /* v1.2.17 build: 1,280 B heap, was BSS */   /* v1.2.17: tracked panel writes */
    lv_theme = lv_theme_live((theme >= 0 && theme < LV_NTHEME_ALL) ? theme : LV_THEME_DEFAULT);   /* v1.2.33: 14 -> 17; fw-3locks-1116: the boot NVS theme may be a CONTROLbot v6 theme (12..25) */
    lv_now = lv_boot_ms = now; lv_clip_t = now; lv_auto_t = now;
    lv_print("BOTCORPS %s", LV_VERSION);
    lv_print("live log: radios scan on LOGbot, GIBSON, Dojo, G2");   /* v1.2.28: the TTY ('help', 'scan') is gone */
    lv_cal_nvs = cal_valid; lv_cal_t0 = lv_cal_open = now; lv_cal_hold0 = 0;
    if (cal_valid) lv_cal_phase = LV_CAL_NVS; else lv_cal_start_run(now);
    lv_go(LV_SC_CAL);
}
#if LV_CB
/* v1.2.12 CONTROLbot RECAL TOUCH: the boot CALbot run, on demand. The current cal stays applied until 4 new corners
 * save (c0..c7, cv LAST, r_cal_save); a timeout keeps the old cal. CALbot exits to the pager, still on CONTROLbot. */
static void lv_cb_recal_go(void)
{
    lv_cal_nvs = true; lv_cal_saved = false; lv_cal_t0 = lv_cal_open = lv_now; lv_cal_hold0 = 0;
    lv_cal_start_run(lv_now); lv_go(LV_SC_CAL);
}
/* v1.2.12 CONTROLbot ROTATE: the old CTL ORIENT (PORT = setRotation 2, FLIP = setRotation 0), saved as lkrot; LovyanGFX turns
 * the touch with the panel, so the native-order c0..c7 cal stays valid. Full repaint after the flip. */
static void lv_cb_rotate_go(void)
{
    lv_flip = !lv_flip; if (lv_radio && lv_radio->set_rot) lv_radio->set_rot(lv_flip); lv_dr_inval_all();
    lv_pg_dirty = true; lv_cb_dirty = true; lv_go(LV_SC_HOME);
}
#endif
/* call every ~30 ms. io = the inflate hook + its buffer (CONTROLbot strips, pager decode). */
static void lv_tick(const LkIo &io, uint32_t now)
{
    lv_now = now;
    if (lv_heap_free_req) { lv_pg_leave_cache(); lv_pg_dirty = true; lv_heap_free_req = false; }   /* v1.2.28: UI core frees for the radio */
#if LV_MO_INSIDE
    mo_emb_service();   /* v1.2.28: Dojo emblem free for the radio, on every screen (was serviced only on the Dojo, so off it the radio task sat out its 2 s timeout before every init) */
#endif
#if LV_CB
    lv_cb_io = &io;
    lv_cb_sound_tick(now);   /* CONTROLbot TONE sequencer */
    lv_cb_idle_tick(now);
#endif
    if (lv_scr == LV_SC_CAL) { lv_cal_tick(now); return; }
    lv_job_tick();
#if LV_CYD19_LOGBOT && !defined(LV_GATE_NO_AUTOSCAN)   /* LV_GATE_NO_AUTOSCAN: sim-only, keeps the v1.2.27 data timeline for the 0 px gate */
    /* v1.2.28 (LOGbot not generating, Mobandy 12:53 / 12:56 PM): nothing started a scan on the LOGbot page or its subscreen, so the
     * log only grew when GIBSON / Dojo / G2 had been opened. While LOGbot is up the radios feed it: a WIFI+BLE pass on arrival,
     * then another 8 s after each start (20 s while the last pass failed, so a broken radio is retried, logged, not hammered). */
    {
        static uint32_t lb_scan_t = 0; static bool lb_was = false;
        bool on = lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_LOGBOT && !lv_pg_anim && !lv_pg_dragging;
#if LV_MOCK_RADARBOT && !LV_RS_SAMPLE
        if (lv_rs_active() && !lv_pg_anim) on = true;   /* v1.2.32: the RADARbot sub is fed by the same scan law (real RSSI) */
#endif
        if (on && lv_job == LV_J_NONE && (!lb_was || (uint32_t)(now - lb_scan_t) >= (lv_scan_failed ? 20000u : 8000u))) {
            lb_scan_t = now;
            lv_job_start(lv_scanmix == 1 ? LV_J_WIFI : lv_scanmix == 2 ? LV_J_BLE : LV_J_ALL, -1);
        }
        lb_was = on;
    }
#endif
    /* MULTI: auto re-scan */
    if (lv_job != LV_J_NONE) lv_auto_t = now;
    else if (lv_auto && (int32_t)(now - lv_auto_t) >= (lv_auto == 1 ? 30000 : 60000)) {
        lv_auto_t = now; lv_job_start(lv_scanmix == 1 ? LV_J_WIFI : lv_scanmix == 2 ? LV_J_BLE : LV_J_ALL, -1);
    }
    /* press flash end, then any deferred navigation */
    if (lv_flash_r.x1 >= lv_flash_r.x0 && (int32_t)(now - lv_flash_t) >= 130) lv_flash_r = {0, 0, -1, -1};
    if (lv_soon_kind && (int32_t)(now - lv_soon_t) >= 100) { lv_soon_kind = 0; lv_go(lv_soon_scr); }
#if LV_DL_GAME
    if (lv_scr == LV_SC_DL) {   /* MOCK 1112: DOWNLOAD frames like the radar / Hot-Cold game */
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
        { lv_clip_t = now; lv_dl_frame(); }
#else
        if ((int32_t)(now - lv_clip_t) >= 30) { lv_clip_t = now; lv_dl_frame(); }
#endif
        if (lv_enter) { lv_enter = false; LvRect e = {0, 0, 239, 0}; lv_render(lv_blit, e, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0);
            lv_render(lv_blit, {0, 0, 0, 23}, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0); lv_render(lv_blit, {239, 0, 239, 23}, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0); }
        return;
    }
#endif
#if LV_MO_INSIDE
    if (lv_scr == LV_SC_MO) {
        if ((int32_t)(now - lv_clip_t) >= 30 || lv_enter) {
            /* v1.2.5: keep 30 ms cadence (catch up at most one frame) so a slow draw does not jump the camera */
            if (!lv_enter && (int32_t)(now - lv_clip_t) < 90) lv_clip_t += 30; else lv_clip_t = now;
            lv_enter = false; itw_mo_frame();
        }
        return;
    }
#endif
#if LV_CB
    if (lv_scr == LV_SC_CONTROLBOT) { if ((int32_t)(now - lv_clip_t) >= 30 || lv_enter) { lv_clip_t = now; const bool f = lv_enter; lv_enter = false; lv_cb_frame(f); } return; }
    if (lv_scr == LV_SC_HOME) { if ((int32_t)(now - lv_clip_t) >= 30 || lv_enter) { lv_clip_t = now; const bool f = lv_enter; lv_enter = false; lv_pg_frame(f); } return; }
#endif
#if LV_CT_INSIDE
    if (lv_scr == LV_SC_CT) { if ((int32_t)(now - lv_clip_t) >= 30 || lv_enter) { lv_clip_t = now; lv_enter = false; itw_ct_frame(); } return; }
#endif
#if LV_TR_INSIDE
    if (lv_scr == LV_SC_TR) { if ((int32_t)(now - lv_clip_t) >= 30 || lv_enter) { lv_clip_t = now; lv_enter = false; itw_tr_frame(); } return; }
#endif
#if LV_TERM_PS
    if (LV_TPS_ON) {   /* MOCK 2026-11-25: low-power 120 ms refresh, dirty rows */
        if ((int32_t)(now - lv_clip_t) >= LV_TPS_PERIOD || lv_enter) { lv_clip_t = now; lv_enter = false; lv_tps_frame(); }
        return;
    }
#endif
    if (lv_scr == LV_SC_RADAR) {
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
        { lv_clip_t = now; lv_radar_frame(); } // firmware loop already owns the frame deadline
#else
        if ((int32_t)(now - lv_clip_t) >= 30) { lv_clip_t = now; lv_radar_frame(); }
#endif
        if (lv_enter) { lv_enter = false; LvRect e = {0, 0, 239, 0}; lv_render(lv_blit, e, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0);
            lv_render(lv_blit, {0, 0, 0, 23}, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0); lv_render(lv_blit, {239, 0, 239, 23}, [](LvBand &B, void *) { b_fill(B, B.x0, B.y0, B.w, B.h, 0); }, 0); }
        lv_ticker_tick();
        return;
    }
}

/* one level up: LOGbot subscreen -> LOGbot page; radar INFO -> radar; radar -> where it was opened; G2 -> the Dojo when
 * opened from it, else the pager; everything else -> the pager */
static const char *lv_back(void)
{
#if LV_MOCK_MOGOTCHIBOT
    if (lv_mg_active()) { lv_mg_sleep(); return "backbot-mogosub"; }   /* v1.2.33: MOGOTCHIbot awake -> still home page */
#endif
#if LV_MOCK_RADARBOT
    if (lv_scr == LV_SC_HOME && lv_rs_on) { lv_rs_leave(); return "backbot-radarsub"; }   /* MOCK: RADARbot subscreen -> RADARbot page */
#endif
#if LV_CYD27_LOGSUB
    if (lv_scr == LV_SC_HOME && lv_ls_on) { lv_ls_leave(); return "backbot-logsub"; }   /* CYD-27 mock: LOGbot subscreen -> LOGbot pager page */
#endif
#if LV_RD_INFO
    if (lv_scr == LV_SC_RADAR && lv_rd_info) { lv_rd_info_close(); return "backbot-radar-info"; }   /* MOCK 1111: INFO -> radar, same tower */
#endif
    if (lv_scr == LV_SC_RADAR) { const int f = lv_rd_from; lv_go_soon(f == LV_SC_RADAR || f == LV_SC_CAL ? LV_SC_HOME : f, 0); return "backbot-radar"; }
    if (LV_TPS_ON && lv_term_from_mo) { lv_term_from_mo = false; lv_pg_set_page(LV_PG_BOTPHEUS); lv_go_soon(LV_SC_MO, 0); return "backbot-g2-dojo"; }
    if (LV_TPS_ON) { lv_go_soon(LV_SC_HOME, 0); return "backbot-g2-home"; }   /* v1.2.23: G2 back = pager, same as other sub-screens */
    lv_go_soon(LV_SC_HOME, 0); return "backbot-home";
}

/* Touch padding (hit-list item 1): a tap that lands in no target but within LV_TAP_PAD px of one or more is
 * moved onto the target whose centre is nearest, so every target grows ~8 px without any two overlapping.
 * Draw rects are untouched; only the tap point moves. */
#define LV_TAP_PAD 8
static void lv_pad_snap(const LvRect *R, int n, int &x, int &y)
{
    int best = -1; long bd = 0;
    for (int i = 0; i < n; ++i) {
        if (lv_in(R[i], x, y)) return;   /* direct hit: never moved */
        const LvRect p = {(int16_t)(R[i].x0 - LV_TAP_PAD), (int16_t)(R[i].y0 - LV_TAP_PAD), (int16_t)(R[i].x1 + LV_TAP_PAD), (int16_t)(R[i].y1 + LV_TAP_PAD)};
        if (!lv_in(p, x, y)) continue;
        const long dx = 2 * x - (R[i].x0 + R[i].x1), dy = 2 * y - (R[i].y0 + R[i].y1), d = dx * dx + dy * dy;
        if (best < 0 || d < bd) { best = i; bd = d; }
    }
    if (best < 0) return;
    const LvRect &r = R[best];
    x = x < r.x0 ? r.x0 : x > r.x1 ? r.x1 : x;
    y = y < r.y0 ? r.y0 : y > r.y1 ? r.y1 : y;
}
/* Touch state every loop (portrait coords, down = finger on glass). Only the radar uses it (hold to lock on). */
static void lv_touch(bool down, int x, int y) {
#if LV_CB
    lv_cb_finger(down);
    if (lv_cb_slp) return;   /* asleep or eating the wake gesture: do not start a swipe / radar lock */
#endif
#if LV_TERM_PS && LV_CYD22_G2
    if (lv_scr == LV_SC_TPSG2) lv_tps_g2_touch(down, x, y);   /* CYD-22: ~1s hold exits the same way the old back button did */
#endif
    if (lv_scr == LV_SC_RADAR) lv_radar_touch(down, x, y);
#if LV_DL_GAME && LV_DL_DECK
    if (lv_scr == LV_SC_DL) lv_dl_touch(down, x, y);   /* v1.2.14: deck key held state */
#endif
#if LV_CB
    if (lv_scr == LV_SC_HOME) lv_pg_touch(down, x, y);
#endif
}

/* Tap at portrait (x,y). Returns a short name of what it did (for logs / the sim). */
static const char *lv_tap(int x, int y)
{
    if (lv_scr == LV_SC_CAL) return "cal-raw-only";
#if LV_TERM_PS && LV_CYD22_G2
    if (lv_tps_g2_eat_tap()) return "g2-hold-eat";   /* swallow the release tap after a long-press exit, as swipe does */
#endif
#if LV_CB
    if (lv_cb_eat()) return "sleep-wake";   /* first tap after SLEEP blank must not fire a control */
    lv_cb_idle_t = lv_now;
#endif
    if (lv_soon_kind) return "busy-nav";
    /* v1.2.5: tapping the top banner returns to the big-bot pager from any sub screen.
     * Existing corner BACK pads are unchanged. */
    if (lv_scr == LV_SC_MO || lv_scr == LV_SC_RADAR || lv_scr == LV_SC_DL) {
        if (y <= 23 || (!LV_NO_BANNER_BACK && lv_in(LV_R_BANNER_BACK_HIT, x, y))) { lv_go_soon(LV_SC_HOME, 0); return "banner-home"; }   /* v1.2.32: banner tap stays; the 40x40 corner hit below the banner is gone with the button */
    }
    if (!LV_NO_BANNER_BACK && LV_BANNER_BACK_ON && lv_in(LV_R_BANNER_BACK_HIT, x, y)) return lv_back();
#if LV_DL_GAME
    if (lv_scr == LV_SC_DL) return lv_dl_tap(x, y);    /* MOCK 1112: SCANbot DOWNLOAD */
#endif
#if LV_MO_INSIDE
    if (lv_scr == LV_SC_MO) return itw_mo_tap(x, y);   /* MOCK 1112: MORPHEUSbot Construct */
#endif
#if LV_CB
    if (lv_scr == LV_SC_CONTROLBOT) return lv_controlbot_tap(x, y);  /* fw-3locks-1116: CONTROLbot v6 */
    if (lv_scr == LV_SC_HOME) return lv_pg_tap(x, y);                 /* fw-bigbot-1117: pager home */
#endif
#if LV_CT_INSIDE
    if (lv_scr == LV_SC_CT) return itw_ct_tap(x, y);   /* MOCK 1112: CONTROLbot Grid Plant */
#endif
#if LV_TR_INSIDE
    if (lv_scr == LV_SC_TR) return itw_tr_tap(x, y);   /* MOCK 1112: TERMINALbot Relay Ring */
#endif
#if LV_TERM_PS
    if (LV_TPS_ON) return lv_tps_tap(x, y);  /* MOCK 2026-11-25: A/B typist, any tap exits */
#endif
    if (lv_scr == LV_SC_RADAR && y > 23) return y >= LV_RD_Y0 ? lv_radar_tap(x, y) : "none";
    return "none";
}
