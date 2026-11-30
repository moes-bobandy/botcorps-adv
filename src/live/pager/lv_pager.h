/* fw-bigbot-1117: the five v3.1 big-bot screens are the new CYD home (the pager).
 * LV_SC_HOME draws the locked v6 board of the current theme (same stills as CONTROLbot),
 * with BACKbot replaced by the restored mounting-hole chrome, the page's identity face
 * and instrument panel (CONTROLbot keeps the locked v6 live panel), and LV_PG_N theme-ink pips.
 * v1.2.2: arrow-chip cycle buttons (theme-ink accent); page order HACKbot, BOTpheus,
 * GIBSONbot, CONTROLbot (starts on GIBSONbot; v1.2.6 dropped the TERMINALbot page).
 * v1.2.31 pin-scroll (Mobandy 2026-11-28): arrow chips removed. The whole left / right
 * pin-rail is the cycle control (LEFT = cycle left, RIGHT = cycle right — same action
 * as the old chips, never back/forward). Pin artwork is the v6 board stills at full
 * length, pixel-mask identical to pre-arrow 9f01f0a. No press glow.
 * LV_PG_TERMINAL_PAGE (mock/v1219, default 1): restore the v1.2.5 gold TERMINALbot page as
 * slot 3 in the 5-page order BOTpheus, HACKbot, GIBSONbot, TERMINALbot, CONTROLbot. Swipe on the coil strip
 * (LV_PG_COIL) or tap a chip flips pages, 233 ms ease-in-out cubic, no wrap (edge bounce
 * ~18 px). Center taps: BOTpheus -> EB3, HACKbot -> game, GIBSONbot -> radar,
 * TERMINALbot -> TERM, CONTROLbot cycles the theme (whole pager follows). BACKbot on
 * every sub-screen returns here. go ctl lands on the CONTROLbot page.
 */
#pragma once
#include <math.h>
#include "lv_pager_data.h"
#if !defined(ARDUINO)
#include <time.h>
#define LV_PG_PROF 1
#else
#define LV_PG_PROF 0
#endif

#ifndef LV_PG_TERMINAL_PAGE
#define LV_PG_TERMINAL_PAGE 1   /* mock/v1219: restore v1.2.5 TERMINALbot pager page; set 0 to drop this layer */
#endif
#ifndef LV_CYD19_LOGBOT
#define LV_CYD19_LOGBOT 0   /* CYD-19 mock (sim-only, NOT in any bin): LOGbot pager page between TERMINALbot and CONTROLbot */
#endif
#if LV_PG_TERMINAL_PAGE && LV_CYD19_LOGBOT
/* v1.2.26 (Mobandy 2026-11-28): home row left -> right LOGbot, BOTpheus, GIBSONbot, CONTROLbot, TERMINALbot, HACKbot.
 * Every page table / tap / pip / slide is keyed by these ids (lv_pg_art, lv_c17_ix), so the order lives here only. */
#define LV_PG_N        6
#define LV_PG_LOGBOT   0
#define LV_PG_BOTPHEUS 1
#define LV_PG_GIBSON   2
#define LV_PG_CTL      3
#define LV_PG_TERMINAL 4
#define LV_PG_HACKBOT  5
/* v1.2.32: MOGOTCHIbot takes the ATTACKbot slot (page 6), RADARbot follows (page 7). Each flag alone keeps its mock's 7-page layout. */
#if LV_MOCK_MOGOTCHIBOT && LV_MOCK_RADARBOT
#undef LV_PG_N
#define LV_PG_N         8
#define LV_PG_MOGOTCHI  6
#define LV_PG_RADAR     7
#elif LV_MOCK_MOGOTCHIBOT
#undef LV_PG_N
#define LV_PG_N         7
#define LV_PG_MOGOTCHI  6   /* MOGOTCHIbot, takes the ATTACKbot slot */
#elif LV_MOCK_RADARBOT
#undef LV_PG_N
#define LV_PG_N        7
#define LV_PG_RADAR    6   /* RADARbot alone: last page (mock layout) */
#endif
#elif LV_PG_TERMINAL_PAGE
#define LV_PG_N        5
#define LV_PG_BOTPHEUS 0
#define LV_PG_HACKBOT  1
#define LV_PG_GIBSON   2
#define LV_PG_TERMINAL 3
#define LV_PG_CTL      4
#else
#define LV_PG_N        4
#define LV_PG_HACKBOT  0
#define LV_PG_BOTPHEUS 1
#define LV_PG_GIBSON   2
#define LV_PG_CTL      3
#endif
#define LV_PG_DEFAULT  LV_PG_CTL   /* v1.2.29 (Mobandy 12:51 PM "control bot to be the main startup bot"): after CALbot the pager opens on CONTROLbot. Applies to every layout above (LV_PG_CTL is 3, 4, or 3). Was LV_PG_GIBSON. */
#ifndef LV_PG_MS
#define LV_PG_MS       100   /* v1.2.20 (Mobandy "then build", hit-list item 2): 233 -> 100 ms, ~3 slide frames instead of ~8: each 240x296 slide frame is ~30 ms of SPI (no TE sync), so fewer frames = fewer torn frames */
#endif
#define LV_PG_BOUNCE   18
#define LV_PG_TICK_Y1  29  /* banner + pip band: taps here do nothing on the pager */
#define LV_PG_SLIDE_CAP 45056u  /* 44 KB: board RLE (~33 KB) + second 8 KB decode set, under the ~50 KB HOME heap */

static int lv_pg_page = LV_PG_DEFAULT;
static bool lv_pg_dirty = true;
static bool lv_pg_swiped = false;     /* swallow the tap that follows a swipe */

/* slide / bounce */
static int lv_pg_anim = 0;            /* 0 still, 1 slide, 2 bounce */
static int lv_pg_from = LV_PG_DEFAULT, lv_pg_to = LV_PG_DEFAULT, lv_pg_dir = 1;
static uint32_t lv_pg_t0 = 0;
static int lv_pg_drag = 0;            /* live finger dx while down on the coil */
static bool lv_pg_dragging = false;
static int lv_pg_dx0 = 0, lv_pg_dy0 = 0;

/* v1.2.1 heap/chunk notes still apply. v1.2.2 smoothness: each 233 ms flip was re-inflating all
 * 20 board strips plus every face/panel chunk, and malloc/free of the second decode set, on every
 * frame (keys and lv_cb_cached were reset in lv_pg_blit). The slide cache inflates the board once
 * into a budgeted RLE, pre-decodes as many overlays as the same budget allows, keeps the second
 * set and the live CONTROLbot panel for the flip, and does not touch BOTpheus Dojo internals. */
#define LV_PG_FCH_B  (LV_PG_CH * LV_PG_FACE_S * 2)   /* 3,520 B: one face chunk */
#define LV_PG_PCH_B  (LV_PG_CH * LV_PG_PAN_W * 2)    /* 4,864 B: one panel chunk */
#define LV_PG_GAP    32                              /* guard bytes between regions */
#define LV_PG_SET_B  (LV_PG_FCH_B + LV_PG_GAP + LV_PG_PCH_B)
#define LV_PG_TAIL   (240 * LV_CB_STRIP * 2 + 64)    /* io->buf offset past the board strip */
static_assert(LV_PG_TAIL + LV_PG_SET_B <= LK_INFL_CAP, "pager decode set must fit the io->buf tail");
struct LvPgSet { uint8_t *mem; int fkey, pkey; };
static LvPgSet lv_pg_set[2] = {{nullptr, -1, -1}, {nullptr, -1, -1}};
static uint8_t *lv_pg_set1_heap = nullptr;
static uint16_t *lv_pg_corner = nullptr;   /* 722 B, freed when HOME is left */
static int lv_pg_corner_key = -1;
static bool lv_pg_heap_warned = false;
static uint8_t *lv_pg_rle = nullptr;
static uint16_t lv_pg_rle_off[320];
static uint32_t lv_pg_rle_n = 0, lv_pg_rle_cap = 0;
static int lv_pg_rle_slot = -1;
static uint32_t lv_pg_slide_used = 0;
static bool lv_pg_cb_hold = false;
static bool lv_pg_cache_on = false;

#if LV_PG_PROF
static bool lv_pg_prof = false;
static uint32_t lv_pg_flip_frames, lv_pg_flip_us_sum, lv_pg_flip_us_max, lv_pg_flip_infl, lv_pg_ninfl;
static uint32_t lv_pg_us_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000000ul + (uint32_t)(ts.tv_nsec / 1000));
}
#endif

static int lv_pg_art(int page)
{
#if LV_PG_TERMINAL_PAGE && LV_CYD19_LOGBOT
    /* blobs 0 BOTpheus, 1 GIBSONbot, 2 chip-plate (HACKbot / LOGbot), 3 TERMINALbot; CONTROLbot has none */
    int8_t A[LV_PG_N];
    A[LV_PG_BOTPHEUS] = 0; A[LV_PG_HACKBOT] = 2; A[LV_PG_GIBSON] = 1; A[LV_PG_TERMINAL] = 3; A[LV_PG_LOGBOT] = 2; A[LV_PG_CTL] = -1;
#if LV_MOCK_RADARBOT
    A[LV_PG_RADAR] = 2;
#endif
#if LV_MOCK_MOGOTCHIBOT
    A[LV_PG_MOGOTCHI] = 2;   /* under-draw only; face_row always paints the pet chip */
#endif
#elif LV_PG_TERMINAL_PAGE
    /* 7db0c6d: blobs 0 BOTpheus, 1 GIBSONbot, 2 HACKbot, 3 TERMINALbot; compose uses blob 2 + gold for TERMINAL */
    static const int8_t A[LV_PG_N] = {0, 2, 1, 3, -1};
#else
    /* blobs stay 0 BOTpheus, 1 GIBSONbot, 2 HACKbot; HACKbot face is procedural so art[0] is unused */
    static const int8_t A[LV_PG_N] = {2, 0, 1, -1};
#endif
    return (page >= 0 && page < LV_PG_N) ? A[page] : -1;
}

static bool lv_pg_inflate(const uint8_t *z, uint32_t n, uint8_t *dst, uint32_t cap, uint32_t expect)
{
    if (!lv_cb_io || !z || !n) return false;
#if LV_PG_PROF
    if (lv_pg_prof) ++lv_pg_ninfl;
#endif
    const int got = lv_cb_io->inflate(z, n, dst, cap);
    return got == (int)expect;
}

#if LV_PG_PROF
static const uint8_t *lv_pg_strip(int slot, int s)
{
    const int key = slot * LV_CB_NSTRIP + s;
    if (lv_pg_prof && key != lv_cb_cached) ++lv_pg_ninfl;
    return lv_cb_strip(slot, s);
}
#else
#define lv_pg_strip(slot, s) lv_cb_strip((slot), (s))
#endif

static void *lv_pg_slide_alloc(uint32_t bytes)
{
    if (!bytes || lv_pg_slide_used + bytes > LV_PG_SLIDE_CAP) return nullptr;
    if (lv_heap_hold) return nullptr;   /* v1.2.28: radio stack initialising; the flip draws without the second set */
    void *p = malloc(bytes);
    if (!p) return nullptr;
    lv_pg_slide_used += bytes;
    return p;
}

static void lv_pg_slide_reclaim(void *p, uint32_t bytes)
{
    if (!p) return;
    free(p);
    if (lv_pg_slide_used >= bytes) lv_pg_slide_used -= bytes; else lv_pg_slide_used = 0;
}

static void lv_pg_rle_free(void)
{
    if (lv_pg_rle) { lv_pg_slide_reclaim(lv_pg_rle, lv_pg_rle_cap); lv_pg_rle = nullptr; }
    lv_pg_rle_n = 0; lv_pg_rle_cap = 0; lv_pg_rle_slot = -1;
}

static void lv_pg_set1_free(void)
{
    if (lv_pg_set1_heap) { lv_pg_slide_reclaim(lv_pg_set1_heap, LV_PG_SET_B); lv_pg_set1_heap = nullptr; }
    lv_pg_set[1] = {nullptr, -1, -1};
}

static void lv_pg_cb_release(void)
{
    if (lv_pg_cb_hold) { lv_cb_panel_free(); lv_pg_cb_hold = false; }
}

static void lv_pg_free_cache(void)
{
    free(lv_pg_corner); lv_pg_corner = nullptr; lv_pg_corner_key = -1;
}

static bool lv_pg_load_corner(int slot)
{
    if (lv_pg_corner && lv_pg_corner_key == slot) return true;
    if (!lv_pg_corner) lv_pg_corner = (uint16_t *)malloc(LV_PG_CORNER_W * LV_PG_CORNER_H * 2);
    if (!lv_pg_corner) return false;
    const uint32_t a = LV_PG_CORNER_OFF[slot], b = LV_PG_CORNER_OFF[slot + 1];
    if (!lv_pg_inflate(LV_PG_CORNER_Z + a, b - a, (uint8_t *)lv_pg_corner,
                       LV_PG_CORNER_W * LV_PG_CORNER_H * 2, LV_PG_CORNER_W * LV_PG_CORNER_H * 2)) {
        free(lv_pg_corner); lv_pg_corner = nullptr; lv_pg_corner_key = -1; return false;
    }
    lv_pg_corner_key = slot; return true;
}

/* grape = slot 11 -> pan index 0..3, holo = slot 12 -> 4..7; other slots reuse grape (board already recolours) */
static int lv_pg_pan_idx(int slot, int page)
{
    const int art = lv_pg_art(page);
    return (slot == 12 ? 4 : 0) + art;
}

/* pack the current theme's board into a 16-bit-pixel RLE (count, lo, hi). one inflate of each strip. */
static bool lv_pg_rle_build(void)
{
    const int slot = lv_cb_slot();
    if (lv_pg_rle && lv_pg_rle_slot == slot) return true;
    /* scratch is not charged to the budget; the kept buffer is realloc'd to the exact run length */
    const uint32_t cap = LV_PG_SLIDE_CAP - lv_pg_slide_used;
    if (cap < 1024) return false;
    uint8_t *z = (uint8_t *)malloc(cap);
    if (!z) return false;
    uint32_t n = 0;
    for (int y = 0; y < 320; ++y) {
        if (n > 0xFFF0) { free(z); return false; }
        lv_pg_rle_off[y] = (uint16_t)n;
        const uint8_t *st = lv_pg_strip(slot, y / LV_CB_STRIP);
        if (!st) { free(z); return false; }
        const uint8_t *r = st + (y % LV_CB_STRIP) * 240 * 2;
        int x = 0;
        while (x < 240) {
            const uint16_t v = (uint16_t)(r[2 * x] | (r[2 * x + 1] << 8));
            int k = 1;
            while (x + k < 240 && k < 255) {
                const uint16_t u = (uint16_t)(r[2 * (x + k)] | (r[2 * (x + k) + 1] << 8));
                if (u != v) break;
                ++k;
            }
            if (n + 3 > cap) { free(z); return false; }
            z[n++] = (uint8_t)k; z[n++] = (uint8_t)v; z[n++] = (uint8_t)(v >> 8);
            x += k;
        }
    }
    uint8_t *keep = (uint8_t *)realloc(z, n);
    if (!keep) { free(z); return false; }
    if (lv_pg_slide_used + n > LV_PG_SLIDE_CAP) { free(keep); return false; }
    lv_pg_slide_used += n;
    lv_pg_rle = keep; lv_pg_rle_n = n; lv_pg_rle_cap = n; lv_pg_rle_slot = slot;
    return true;
}

static void lv_pg_rle_row(uint16_t *row, int y)
{
    if (!lv_pg_rle || y < 0 || y > 319) { for (int x = 0; x < 240; ++x) row[x] = 0; return; }
    const uint8_t *p = lv_pg_rle + lv_pg_rle_off[y];
    const uint8_t *end = lv_pg_rle + (y < 319 ? lv_pg_rle_off[y + 1] : lv_pg_rle_n);
    int x = 0;
    while (p + 2 < end && x < 240) {
        const int k = p[0];
        const uint16_t v = (uint16_t)(p[1] | (p[2] << 8));
        int n = k; if (x + n > 240) n = 240 - x;
        for (int i = 0; i < n; ++i) row[x++] = v;
        p += 3;
    }
    while (x < 240) row[x++] = 0;
}

static void lv_pg_cache_begin(int a, int b)
{
    if (!lv_pg_cache_on) lv_pg_slide_used = 0;
    /* reserve the incoming 16-row set first so a large board RLE cannot disable the slide */
    if (!lv_pg_set1_heap && b != a && b != LV_PG_CTL && a != LV_PG_CTL)
        lv_pg_set1_heap = (uint8_t *)lv_pg_slide_alloc(LV_PG_SET_B);
    if (!lv_pg_rle || lv_pg_rle_slot != lv_cb_slot()) lv_pg_rle_build();
    lv_pg_cache_on = true;
}

static void lv_pg_cache_end(void)
{
    lv_pg_rle_free();
    lv_pg_set1_free();
    if (lv_pg_page != LV_PG_CTL) lv_pg_cb_release();
    lv_pg_cache_on = false;
    lv_pg_slide_used = 0;
}

/* row r (0-based) of face image idx / panel image idx, decoded through set S; nullptr if the chunk would not inflate */
static const uint8_t *lv_pg_ch_row(LvPgSet &S, bool face, int idx, int r)
{
    if (!S.mem || !face) return nullptr;   /* v1.2.4: panels are procedural */
    const int w = LV_PG_FACE_S, h = LV_PG_FACE_S;
    const int nch = LV_PG_FACE_NCH, c = r / LV_PG_CH, j = idx * nch + c;
    uint8_t *dst = S.mem;
    int &k = S.fkey;
    if (k != j) {
        const uint32_t *O = LV_PG_FACE_OFF;
        const uint8_t *Z = LV_PG_FACE_Z;
        const int rows = (h - c * LV_PG_CH) < LV_PG_CH ? (h - c * LV_PG_CH) : LV_PG_CH;
        if (!lv_pg_inflate(Z + O[j], O[j + 1] - O[j], dst, LV_PG_FCH_B, (uint32_t)(rows * w * 2))) { k = -1; return nullptr; }
        k = j;
    }
    return dst + (r % LV_PG_CH) * w * 2;
}


/* v1.2.26 (Mobandy 2026-11-28): GIBSONbot's blob 1 bakes a 6 px tan->dark bevel on the right and bottom (x169..174,
 * y191..197) where the other bots carry 2 px, so his ivory face read ~4 px smaller and shoved toward a corner. Stretch
 * the 104x104 face body (blob 0..103) over 108x108 (nearest) and keep the 2 px dark rim (blob 108..109), like the others. */
#define LV_PG_GIB_BODY 104
#define LV_PG_GIB_DST  (LV_PG_FACE_S - 2)
static int lv_pg_gib_src(int d) { return d < LV_PG_GIB_DST ? d * LV_PG_GIB_BODY / LV_PG_GIB_DST : d; }
static const uint8_t *lv_pg_gib_row(LvPgSet &S, int r, uint8_t *g)   /* g: caller's LV_PG_FACE_S * 2 bytes (stack; DRAM .bss is full) */
{
    const uint8_t *src = lv_pg_ch_row(S, true, lv_pg_art(LV_PG_GIBSON), lv_pg_gib_src(r));
    if (!src) return nullptr;
    for (int d = 0; d < LV_PG_FACE_S; ++d) { const int sx = lv_pg_gib_src(d); g[2 * d] = src[2 * sx]; g[2 * d + 1] = src[2 * sx + 1]; }
    return g;
}

static void lv_pg_ensure(int page) { (void)page; lv_pg_load_corner(lv_cb_slot()); }

/* theme ink for the pips: mean of bright pixels on the current row-band of the v6 board (ticker y=5..17) */
static void lv_pg_pip_ink_calc(uint8_t on[3], uint8_t dim[3])
{
    long sr = 0, sg = 0, sb = 0; int n = 0;
    const int slot = lv_cb_slot();
    for (int y = 5; y <= 17; ++y) {
        const uint8_t *st = lv_cb_strip(slot, y / LV_CB_STRIP);
        if (!st) continue;
        const uint8_t *r = st + (y % LV_CB_STRIP) * 240 * 2;
        for (int x = 16; x <= 223; ++x) {
            const uint16_t v = (uint16_t)(r[2 * x] | (r[2 * x + 1] << 8));
            const int R = ((v >> 11) << 3) | ((v >> 11) >> 2);
            const int G = (((v >> 5) & 63) << 2) | (((v >> 5) & 63) >> 4);
            const int B = ((v & 31) << 3) | ((v & 31) >> 2);
            const int lum = (R * 3 + G * 6 + B) / 10;
            if (lum >= 80) { sr += R; sg += G; sb += B; ++n; }
        }
    }
    /* v1.2.22 (Mobandy 2026-11-25): the board ticker band is blank in LV_CB_Z, so this always fell back to GRAPE #C04CF8.
     * The pips now take the live theme accent (LV_ACC) when the band has no ink. */
    const int th = (lv_theme >= 0 && lv_theme < LV_NTHEME_ALL) ? lv_theme : 0;
    if (n < 8) { on[0] = (uint8_t)(LV_ACC[th] >> 16); on[1] = (uint8_t)(LV_ACC[th] >> 8); on[2] = (uint8_t)LV_ACC[th]; }
    else { on[0] = (uint8_t)(sr / n); on[1] = (uint8_t)(sg / n); on[2] = (uint8_t)(sb / n); }
    dim[0] = (uint8_t)(on[0] * 52 / 100); dim[1] = (uint8_t)(on[1] * 52 / 100); dim[2] = (uint8_t)(on[2] * 52 / 100);
}

/* v1.2.1: same ink, computed once per slot (v1.2 re-inflated board strips 0 and 1 for every pip row of every frame) */
static void lv_pg_pip_ink(uint8_t on[3], uint8_t dim[3])
{
    static int slot_c = -1; static uint8_t on_c[3], dim_c[3];
    const int slot = lv_theme;   /* v1.2.22: cache per theme (HOT PINK / BLUE share a board slot but not an accent) */
    if (slot != slot_c) { lv_pg_pip_ink_calc(on_c, dim_c); slot_c = slot; lv_cb_cached = -1; }
    memcpy(on, on_c, 3); memcpy(dim, dim_c, 3);
}

static uint16_t lv_pg_pack(int r, int g, int b)
{
    if (r < 0) r = 0; if (r > 255) r = 255;
    if (g < 0) g = 0; if (g > 255) g = 255;
    if (b < 0) b = 0; if (b > 255) b = 255;
    return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

static void lv_pg_pips_row(uint16_t *row, int y, int page)
{
    if (y < 25 || y > 29) return;
    uint8_t on[3], dim[3];
    lv_pg_pip_ink(on, dim);
#if LV_PG_TERMINAL_PAGE && LV_CYD19_LOGBOT
#if LV_MOCK_RADARBOT && LV_MOCK_MOGOTCHIBOT
    const float CX0 = 92.f, PITCH = 8.f, CY = 27.f, R_OFF = 1.35f, R_ON = 1.75f;   /* v1.2.32: 8 pips, centred on x=120 */
#elif LV_MOCK_RADARBOT || LV_MOCK_MOGOTCHIBOT
    const float CX0 = 96.f, PITCH = 8.f, CY = 27.f, R_OFF = 1.35f, R_ON = 1.75f;   /* MOCK: 7 pips, centred on x=120 */
#else
    const float CX0 = 100.f, PITCH = 8.f, CY = 27.f, R_OFF = 1.35f, R_ON = 1.75f;   /* CYD-19: 6 pips, still centred on x=120 */
#endif
#elif LV_PG_TERMINAL_PAGE
    const float CX0 = 104.f, PITCH = 8.f, CY = 27.f, R_OFF = 1.35f, R_ON = 1.75f;   /* 7db0c6d: 5 pips, still centred on x=120 */
#else
    const float CX0 = 108.f, PITCH = 8.f, CY = 27.f, R_OFF = 1.35f, R_ON = 1.75f;   /* v1.2.6: 4 pips, still centred on x=120 */
#endif
    auto plot = [&](int x, float cr, float cg, float cb, float a) {
        if (a <= 0.f || x < 4 || x > 235) return;
        const int R = ((row[x] >> 11) << 3) | ((row[x] >> 11) >> 2);
        const int G = (((row[x] >> 5) & 63) << 2) | (((row[x] >> 5) & 63) >> 4);
        const int B = ((row[x] & 31) << 3) | ((row[x] & 31) >> 2);
        if (R > 18 || G > 18 || B > 18) return;
        if (a > 1.f) a = 1.f;
        const int nr = (int)(cr * a + R * (1.f - a) + 0.5f);
        const int ng = (int)(cg * a + G * (1.f - a) + 0.5f);
        const int nb = (int)(cb * a + B * (1.f - a) + 0.5f);
        row[x] = lv_pg_pack(nr, ng, nb);
    };
    for (int i = 0; i < LV_PG_N; ++i) {
        const bool lit = (i == page);
        const float cx = CX0 + i * PITCH, rad = lit ? R_ON : R_OFF, a0 = lit ? 1.f : 0.85f;
        const uint8_t *c = lit ? on : dim;
        const int x0 = (int)floorf(cx - rad - 1.5f), x1 = (int)ceilf(cx + rad + 1.5f);
        for (int x = x0; x <= x1; ++x) {
            const float d = hypotf(x + 0.5f - cx, y + 0.5f - CY) - rad;
            const float cov = fminf(1.f, fmaxf(0.f, 0.5f - d));
            if (cov > 0.f) plot(x, c[0], c[1], c[2], cov * a0);
        }
        if (lit) {
            const float sig = 1.1f, inv = 1.f / (2.f * sig * sig);
            for (int x = x0 - 1; x <= x1 + 1; ++x) {
                const float d = hypotf(x + 0.5f - cx, y + 0.5f - CY) - rad;
                if (d <= 0.f) continue;
                plot(x, c[0], c[1], c[2], 0.35f * expf(-d * d * inv));
            }
        }
    }
}

/* Compose one page into a 240-wide RGB565 row at y. Does not paint the live ticker text. */
#include "lv_pager_fx.h"

static void lv_pg_compose_row(uint16_t *row, int y, int page, LvPgSet &S)
{
    const int slot = lv_cb_slot();
    if (lv_pg_rle && lv_pg_rle_slot == slot) lv_pg_rle_row(row, y);
    else {
        const uint8_t *st = lv_pg_strip(slot, y / LV_CB_STRIP);
        if (!st) { for (int x = 0; x < 240; ++x) row[x] = 0; }
        else {
            const uint8_t *r = st + (y % LV_CB_STRIP) * 240 * 2;
            for (int x = 0; x < 240; ++x) row[x] = (uint16_t)(r[2 * x] | (r[2 * x + 1] << 8));
        }
    }

    if (page == LV_PG_CTL && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH) {
        if (lv_cb_pan && lv_cb_pan_slot == slot) memcpy(row + LV_CB_PX0, lv_cb_pan + (y - LV_CB_PY0) * LV_CB_PW, LV_CB_PW * 2);
        else lv_cb_panel_row(row, y, slot);   /* v1.2.26: no heap -> still the live panel, never the old baked one */
    }
    if (page != LV_PG_CTL && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH)
        lv_pg_panel_fx_row(row, y, page);
#if LV_CYD17_PANEL_TERM && LV_C17_CTL
    if (page == LV_PG_CTL && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH) lv_c17_row(row, y, page);
#endif

    if (page != LV_PG_CTL && y >= 88 && y <= 197) {
#if LV_PG_TERMINAL_PAGE
        const uint8_t *fr; uint8_t gib[LV_PG_FACE_S * 2];
        if (page == LV_PG_GIBSON) fr = lv_pg_gib_row(S, y - 88, gib);
        else fr = (page == LV_PG_HACKBOT) ? nullptr : lv_pg_ch_row(S, true, page == LV_PG_TERMINAL ? 2 : lv_pg_art(page), y - 88);   /* LOGbot: lv_pg_art = 2 too */
#else
        const uint8_t *fr = (page == LV_PG_HACKBOT) ? nullptr : lv_pg_ch_row(S, true, lv_pg_art(page), y - 88);
#endif
        lv_pg_face_fx_row(row, y, page, fr);
    }

    if (lv_pg_corner && y >= 301 && y <= 319)
        memcpy(row + 221, lv_pg_corner + (y - 301) * LV_PG_CORNER_W, LV_PG_CORNER_W * 2);

    if (lv_cb_flash_on && page == LV_PG_CTL && y >= LV_CB_BOT.y0 && y <= LV_CB_BOT.y1)
        for (int x = LV_CB_BOT.x0; x <= LV_CB_BOT.x1; ++x) row[x] = lv_hi(row[x]);
    if (lv_cb_blk_on && page == LV_PG_CTL && y >= lv_cb_blk.y0 && y <= lv_cb_blk.y1)
        for (int x = lv_cb_blk.x0; x <= lv_cb_blk.x1; ++x) row[x] = lv_cb_invert(row[x], x, y);
    if (lv_cb_confirm && page == LV_PG_CTL) lv_cb_confirm_row(row, y, slot);   /* v1.2.32: EXIT ARE YOU SURE? box */

    if (!lv_ls_active() && !lv_rs_active()) lv_pg_pips_row(row, y, page);
#if LV_CYD27_LOGSUB
    else if (lv_ls_active()) lv_ls_strip_row(row, y);
#endif
}

/* ---- v1.2.31 pin-scroll (Mobandy 2026-11-28): arrow chips are gone.
 * The v6 board stills already carry the full-length side pin rails (20 pads at a
 * 14 px pitch, y=32..304: 3V/GND/D23..SD0 and EN/VP/VN..3V3). Those stills are a
 * pixel-mask match of pre-arrow commit 9f01f0a (the last firmware before c19f1ad
 * painted the chips over pins 1-3). Theme ink may recolour the pads; the shape
 * and length do not change. The coil (32,30)-(207,69), the face, the banner
 * (y<=29) and the mounting-hole rings (y=308..314) stay out of the hit.
 * LEFT rail = cycle left (dir -1), RIGHT rail = cycle right (dir +1), same as
 * the old chips. No wrap: a tap past an end is the usual 18 px bounce.
 * No press feedback is painted (the optional glow was not approved). ---- */
static const LvRect LV_PG_PILL_L = {5, 32, 28, 67}, LV_PG_PILL_R = {211, 32, 234, 67};    /* retired arrow-chip paint boxes (kept for the 0 px gate) */
static const LvRect LV_PG_PIN_L  = {3, 32, 30, 304}, LV_PG_PIN_R  = {209, 32, 236, 304};  /* pin-art extent: first pin y=32 .. last pin y=304 */
static const LvRect LV_PG_COIL = {32, 30, 207, 69};   /* the only swipe zone: the coil strip above the chip */
/* Generous LEFT / RIGHT hit, length of the restored pin strip only (not the banner or the
 * mounting holes). Width steps inward past the pin art, then stops short of every other
 * control: coil (32,30)-(207,69), face (53,78)-(187,212), panel (45,220)-(196,290). */
static const LvRect LV_PG_PINHIT_L[3] = {
    {  0,  32,  31,  69 },   /* L-coil:  (0,32) 32x38 — stops 1 px short of the coil at x=32 */
    {  0,  70,  52, 219 },   /* L-face:  (0,70) 53x150 — stops 1 px short of the face at x=53 */
    {  0, 220,  44, 304 },   /* L-panel: (0,220) 45x85 — stops 1 px short of the panel at x=45 */
};
static const LvRect LV_PG_PINHIT_R[3] = {
    { 208,  32, 239,  69 },   /* R-coil:  (208,32) 32x38 — stops 1 px short of the coil at x=207 */
    { 188,  70, 239, 219 },   /* R-face:  (188,70) 52x150 — stops 1 px short of the face at x=187 */
    { 197, 220, 239, 304 },   /* R-panel: (197,220) 43x85 — stops 1 px short of the panel at x=196 */
};
static const LvRect LV_PG_PILL_LH = {0, 32, 52, 304}, LV_PG_PILL_RH = {188, 32, 239, 304}; /* union bbox (not a single hit; the 3 rects above are) */
static int lv_pg_pill_on = 0; static uint32_t lv_pg_pill_t = 0;   /* 1 left, 2 right: 130 ms press state (no glow painted) */
#define LV_PG_PILL_MS 130
static uint32_t lv_pg_pill_guard = 0;   /* v1.2.5: ignore further rail taps until the flip has settled */
#define LV_PG_PILL_DEBOUNCE 280
static int lv_pg_chip_at(int x, int y)   /* 1 left, 2 right, 0 none; pin-rail wins over the coil when the point is near both */
{
    if (lv_ls_active() || lv_rs_active() || lv_mg_active()) return 0;
    for (int i = 0; i < 3; ++i) if (lv_in(LV_PG_PINHIT_L[i], x, y)) return 1;
    for (int i = 0; i < 3; ++i) if (lv_in(LV_PG_PINHIT_R[i], x, y)) return 2;
    return 0;   /* always hittable inside the strip: start_slide bounces at an end */
}

/* compact IC: kept compiled so a future revert can paint the chips again. Not called. */
static const uint16_t LV_PG_ARW[15] = { /* bit 0 = base, bit 7 = tip */
    0x0080, 0x00C0, 0x00E0, 0x00F0, 0x00F8,
    0x00FC, 0x00FE, 0x00FF, 0x00FE, 0x00FC,
    0x00F8, 0x00F0, 0x00E0, 0x00C0, 0x0080
};

static void lv_pg_chip_row(uint16_t *row, int y, const LvRect &P, int dir, bool pressed)
{
    if (y < P.y0 || y > P.y1) return;
    const int ly = y - P.y0;
    const uint16_t bg = row[P.x0 < 120 ? P.x0 - 1 : P.x1 + 1];
    const int th = (lv_theme >= 0 && lv_theme < LV_NTHEME_ALL) ? lv_theme : 0;
    const uint16_t acc = lv_hex(LV_ACC[th]), accd = lv_hex(LV_ACCD[th]);
    const uint16_t body = lv_pg_pack(28, 30, 34), bhi = lv_pg_pack(58, 60, 66), blo = lv_pg_pack(12, 12, 14);
    const uint16_t pin = lv_pg_pack(196, 188, 160), plo = lv_pg_pack(110, 102, 80);
    for (int lx = 0; lx < 24; ++lx) {
        uint16_t c = bg;
        const int rel = ly - 5;
        if (rel >= 0 && rel < 30 && (rel % 5) <= 1 && (lx <= 2 || lx >= 21))
            c = (lx == 0 || lx == 23 || (rel % 5) == 1) ? plo : pin;
        const int bx = lx - 3, by = ly - 2;
        if (bx >= 0 && bx < 18 && by >= 0 && by < 32) {
            int cx = bx < 2 ? 2 : (bx > 15 ? 15 : bx);
            int cy = by < 2 ? 2 : (by > 29 ? 29 : by);
            const int dx = bx - cx, dy = by - cy;
            if (dx * dx + dy * dy <= 4) {
                c = body;
                if (by <= 6 || bx == 0 || by == 0) c = bhi;
                if (bx == 17 || by == 31) c = blo;
                if (by <= 3 && bx >= 7 && bx <= 10) c = blo;
            }
        }
        const int ay = ly - 11, ax = (dir < 0) ? (lx - 7) : (16 - lx);
        if (ay >= 0 && ay < 15 && ax >= 0 && ax < 13 && (LV_PG_ARW[ay] & (1 << ax)))
            c = (ax == 0 || ay == 0 || ay == 14) ? accd : acc;
        if (pressed && c != bg) c = lv_hi(c);
        row[P.x0 + lx] = c;
    }
}

static void lv_pg_pills_row(uint16_t *row, int y)
{
    if (lv_ls_active() || lv_rs_active()) return;   /* CYD-27 mock: no pager chrome on the LOGbot subscreen */
    (void)row; (void)y;   /* v1.2.31: nothing painted over the pins (no chips, no press glow) */
}

static float lv_pg_ease(float t)
{
    if (t < 0.f) t = 0.f; if (t > 1.f) t = 1.f;
    return t < 0.5f ? 4.f * t * t * t : 1.f - powf(-2.f * t + 2.f, 3.f) / 2.f;
}

static int lv_pg_off_now(void)
{
    if (lv_pg_dragging) return lv_pg_drag;
    if (lv_pg_anim == 0) return 0;
    const float t = (float)((int32_t)(lv_now - lv_pg_t0)) / (float)LV_PG_MS;
    const float e = lv_pg_ease(t);
    if (lv_pg_anim == 1) return (int)lroundf((lv_pg_dir > 0 ? -240.f : 240.f) * e);
    /* bounce: nudge toward the missing neighbour, then back */
    const float u = (t < 0.5f) ? lv_pg_ease(t * 2.f) : (1.f - lv_pg_ease((t - 0.5f) * 2.f));
    return (int)lroundf((lv_pg_dir > 0 ? -1.f : 1.f) * (float)LV_PG_BOUNCE * u);
}

/* Slide a single inclusive window [x0..x1] by `off` px (same sign as the 240-wide pager off).
 * out starts as ra. off < 0 : A exits left, B enters from the right. */
static void lv_pg_splice_win(uint16_t *out, const uint16_t *ra, const uint16_t *rb, int x0, int x1, int off)
{
    const int w = x1 - x0 + 1;
    if (w <= 0) return;
    if (off <= -w || off >= w) { memcpy(out + x0, rb + x0, (size_t)w * 2); return; }
    if (off == 0) return;
    if (off < 0) {
        const int k = -off;
        memmove(out + x0, ra + x0 + k, (size_t)(w - k) * 2);
        memcpy(out + x0 + (w - k), rb + x0, (size_t)k * 2);
    } else {
        memmove(out + x0 + off, ra + x0, (size_t)(w - off) * 2);
        memcpy(out + x0, rb + x0 + (w - off), (size_t)off * 2);
    }
}

static void lv_pg_scene_row(LvBand &B, int page_a, int page_b, int off)
{
    uint16_t ra[240], rb[240], out[240];
    /* Map the 240 px page off onto each window so both finish together (Mobandy 2026-11-30:
     * only the face and the terminal readout move; shell / pins / banner / pips stay put). */
    const int foff = (int)lroundf((float)off * (float)LV_PG_FX_S / 240.f);
    const int poff = (int)lroundf((float)off * (float)LV_CB_PW / 240.f);
    for (int y = B.y0; y < B.y0 + B.h; ++y) {
        lv_pg_compose_row(ra, y, page_a, lv_pg_set[0]);
        memcpy(out, ra, sizeof out);
        if (off != 0) {
            const bool face = (y >= LV_PG_FX_Y0 && y <= LV_PG_FX_Y1);
            const bool pan  = (y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH);
            if (face || pan) {
                lv_pg_compose_row(rb, y, page_b, lv_pg_set[1]);
                if (face) lv_pg_splice_win(out, ra, rb, LV_PG_FX_X0, LV_PG_FX_X0 + LV_PG_FX_S - 1, foff);
                if (pan)  lv_pg_splice_win(out, ra, rb, LV_CB_PX0, LV_CB_PX0 + LV_CB_PW - 1, poff);
            }
        }
        lv_pg_pills_row(out, y);   /* chrome: the chips stay put while the pages slide */
        uint16_t *d = B.px + (y - B.y0) * B.w;
        const int x0 = B.x0, x1 = B.x0 + B.w;
        for (int x = x0; x < x1; ++x) d[x - x0] = out[x];
    }
}

struct LvPgCtx { int a, b, off; };
static void lv_pg_scene(LvBand &B, void *v) { const LvPgCtx *c = (const LvPgCtx *)v; lv_pg_scene_row(B, c->a, c->b, c->off); }

#if LV_PG_PROF
static void lv_pg_flip_log(const char *why)
{
    if (!lv_pg_flip_frames) return;
    const uint32_t avg = lv_pg_flip_us_sum / lv_pg_flip_frames;
    printf("PAGER: %s frames=%u avg=%u us max=%u us infl=%u cache=%u rle=%u\n",
             why, (unsigned)lv_pg_flip_frames, (unsigned)avg, (unsigned)lv_pg_flip_us_max,
             (unsigned)lv_pg_flip_infl, (unsigned)lv_pg_slide_used, (unsigned)lv_pg_rle_n);
}
#endif

#ifndef LV_PG_SLIDE_SPLIT
#define LV_PG_SLIDE_SPLIT 1   /* mock/v1220 item 2 (banner flicker on page change); 0 = v1.2.19 */
#endif
static void lv_pg_blit(int a, int b, int off, bool full)
{
#if LV_PG_PROF
    const uint32_t t0 = lv_pg_prof ? lv_pg_us_now() : 0;
    const uint32_t infl0 = lv_pg_ninfl;
#endif
    /* keep decode keys across flip frames; only bind the buffers */
    if (!lv_pg_set[0].mem) lv_pg_set[0] = {lv_cb_io ? lv_cb_io->buf + LV_PG_TAIL : nullptr, -1, -1};
    else lv_pg_set[0].mem = lv_cb_io ? lv_cb_io->buf + LV_PG_TAIL : nullptr;
    const bool two = off != 0 && b != a;
    if (two && b != LV_PG_CTL) {
        if (a == LV_PG_CTL) {
            lv_pg_set[1].mem = lv_pg_set[0].mem;
            if (lv_pg_set[1].fkey < 0 && lv_pg_set[1].pkey < 0) { lv_pg_set[1].fkey = -1; lv_pg_set[1].pkey = -1; }
        } else {
            if (!lv_pg_set1_heap) lv_pg_set1_heap = (uint8_t *)lv_pg_slide_alloc(LV_PG_SET_B);
            lv_pg_set[1].mem = lv_pg_set1_heap;
            if (!lv_pg_set[1].mem) {
                if (!lv_pg_heap_warned) { lv_print("PAGER: heap"); lv_pg_heap_warned = true; }
                off = 0; b = a; full = true;
            }
        }
    }
    const bool need_cb = (a == LV_PG_CTL) || (off != 0 && b == LV_PG_CTL);
    /* v1.2.25: rebuild when the theme slot changes (CONTROLbot face tap). The locked v6
     * stills still carry SCAN/VOL/CHIME/TIME/TONE; compose_row only overlays the live
     * RADAR/SLEEP/BRIGHT/RECAL/ROTATE/EXIT panel when lv_cb_pan_slot == slot. Same
     * condition as lv_cb_frame (ee9b449, never shipped). */
    if (need_cb && (!lv_cb_pan || lv_cb_panel_dirty || lv_cb_pan_slot != lv_cb_slot())) {
        if (lv_cb_panel_build(lv_cb_slot())) lv_pg_cb_hold = true;
    }
    LvPgCtx c{a, b, off};
    /* v1.2.25: never whole-screen-blit the still (its baked banner is the old look).
     * Entry/return used that path (lv_pg_entry_full), so the stale still banner sat on
     * the glass until the (slow) full push finished and lv_ticker_tick ran after it.
     * Band-split + early ticker (lv_pg_frame) paints the current banner first. */
    if (off != 0) {
        /* v1.2.33 slide fix: only the face and the terminal readout are pushed. The shell, pins,
         * banner/ticker and pips stay on the glass from the still of the from-page. */
        lv_render(lv_blit_hw, LvRect{LV_PG_FX_X0, LV_PG_FX_Y0, LV_PG_FX_X0 + LV_PG_FX_S - 1, LV_PG_FX_Y1}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{LV_CB_PX0, LV_CB_PY0, LV_CB_PX0 + LV_CB_PW - 1, LV_CB_PY0 + LV_CB_PH - 1}, lv_pg_scene, &c);
    } else if (full) {   /* band split: banner interior x1..238 y1..23 is not sent; ticker fills it */
        lv_render(lv_blit_hw, LvRect{0, 0, 239, 0}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{0, 1, 0, 23}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{239, 1, 239, 23}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{0, 24, 239, 319}, lv_pg_scene, &c);
    } else {
        /* still page: same band split as CONTROLbot so the live ticker can paint y=1..23 */
        lv_render(lv_blit_hw, LvRect{0, 0, 239, 0}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{0, 1, 0, 23}, lv_pg_scene, &c);
        lv_render(lv_blit_hw, LvRect{239, 1, 239, 23}, lv_pg_scene, &c);
        lv_render(lv_blit_dirty_hw, LvRect{0, 24, 239, 319}, lv_pg_scene, &c);   /* perf-all r2: still page sends changed rows only */
    }
    /* v1.2.28 (CONTROLbot freeze, Mobandy 12:51 PM): the panel is on the glass now, from lv_cb_pan or, when its 21,584 B malloc
     * failed on the board, from the scanline fallback. Only a successful build used to clear the flag, so after a failed malloc
     * lv_cb_panel_dirty stayed true, lv_pg_frame saw body = true on every 30 ms tick, and the CONTROLbot page re-rendered its whole
     * body through the 71-row fallback forever (the freeze). */
    if (need_cb) lv_cb_panel_dirty = false;
    if (!lv_pg_cache_on && a != LV_PG_CTL) lv_pg_cb_release();
#if LV_PG_PROF
    if (lv_pg_prof) {
        const uint32_t dt = lv_pg_us_now() - t0;
        lv_pg_flip_us_sum += dt;
        if (dt > lv_pg_flip_us_max) lv_pg_flip_us_max = dt;
        lv_pg_flip_infl += (lv_pg_ninfl - infl0);
        ++lv_pg_flip_frames;
    }
#endif
}

static void lv_pg_enter(void)
{
    lv_pg_dirty = true;
    lv_cb_enter();
    lv_pg_anim = 0; lv_pg_dragging = false; lv_pg_drag = 0;
}

static void lv_pg_leave_cache(void)
{
    lv_pg_cache_end(); lv_c17_slide_end(lv_pg_page);
    lv_pg_free_cache();
    lv_cb_panel_free();
    lv_pg_dragging = false; lv_pg_drag = 0; lv_pg_anim = 0; lv_pg_pill_on = 0;
    lv_pg_set[0] = {nullptr, -1, -1};
}

#if LV_PG_PROF
static void lv_pg_prof_start(int kind)
{
    (void)kind;
    lv_pg_prof = true; lv_pg_ninfl = 0;
    lv_pg_flip_frames = 0; lv_pg_flip_us_sum = 0; lv_pg_flip_us_max = 0; lv_pg_flip_infl = 0;
}
#else
#define lv_pg_prof_start(kind) ((void)0)
#endif

static void lv_pg_start_slide(int dir)
{
    const int nxt = lv_pg_page + dir;
    if (nxt < 0 || nxt >= LV_PG_N) {
        lv_pg_anim = 2; lv_pg_dir = dir; lv_pg_from = lv_pg_page; lv_pg_to = lv_pg_page; lv_pg_t0 = lv_now;
        lv_pg_cache_begin(lv_pg_page, lv_pg_page);
        lv_pg_prof_start(2);
        return;
    }
    lv_pg_anim = 1; lv_pg_dir = dir; lv_pg_from = lv_pg_page; lv_pg_to = nxt; lv_pg_t0 = lv_now;
    lv_pg_ensure(lv_pg_to);
    lv_pg_cache_begin(lv_pg_from, lv_pg_to);
    lv_pg_prof_start(1);
}

static void lv_pg_frame(bool full)
{
    static int seen_slot = -1;
    const int slot = lv_cb_slot();
    if (slot != seen_slot) { seen_slot = slot; lv_pg_dirty = true; lv_pg_corner_key = -1; lv_pg_rle_slot = -1; }
#if LV_CYD27_LOGSUB && LV_CYD27_LOGSUB_B
    if (lv_ls_active()) lv_lsb_tick();   /* v1.2.26: the SD health read, off the flip-in frame */
#endif
#if LV_MOCK_MOGOTCHIBOT
    if (lv_pg_page == LV_PG_MOGOTCHI) lv_mg_tick();
#endif
    lv_pg_ensure(lv_pg_page);
    if (lv_pg_anim) {
        if ((int32_t)(lv_now - lv_pg_t0) >= LV_PG_MS) {
            if (lv_pg_anim == 1) { lv_pg_page = lv_pg_to; lv_cb_confirm = false; }   /* v1.2.32: leaving CONTROLbot closes the EXIT box */
            lv_pg_anim = 0; lv_pg_drag = 0; full = true;
#if LV_PG_PROF
            if (lv_pg_prof) { lv_pg_flip_log("slide"); lv_pg_prof = false; }
#endif
            lv_pg_cache_end(); lv_c17_slide_end(lv_pg_page);
        }
    }
    if (lv_pg_pill_on && (int32_t)(lv_now - lv_pg_pill_t) >= LV_PG_PILL_MS) { lv_pg_pill_on = 0; lv_pg_dirty = true; }
    const int off = lv_pg_off_now();
    const int a = (lv_pg_anim == 1) ? lv_pg_from : lv_pg_page;
    const int b = (lv_pg_anim == 1) ? lv_pg_to : lv_pg_page;
    /* v1.2.5: rain faces + role panels are procedural and must paint every tick. After a CONTROLbot
     * theme change, seen_slot dirties once, the still blit runs, dirty is cleared, and the rain froze. */
    if (lv_pg_page != LV_PG_CTL && !lv_pg_anim && !lv_pg_dragging) lv_pg_dirty = true;
    /* v1.2.25: on a full entry/return frame, paint the live ticker first so the
     * current banner is on the glass before the slow body push. Do not tick twice
     * in that frame (that would double the scroll). */
    const bool body = full || lv_pg_dirty || lv_pg_anim || lv_pg_dragging || lv_cb_panel_dirty || lv_cb_flash_on || lv_cb_blk_on || lv_pg_pill_on;
    const bool banner_first = body && full && !lv_pg_anim && !lv_pg_dragging;
    if (banner_first) lv_ticker_tick();
    if (body) {
        lv_pg_blit(a, b, off, full || lv_pg_anim || lv_pg_dragging);
        lv_pg_dirty = false;
    }
    if (lv_cb_blk_on && (int32_t)(lv_now - lv_cb_blk_t) >= LV_CB_BLK_MS) { lv_cb_blk_on = false; lv_cb_panel_dirty = true; }
    if (lv_cb_flash_on && (int32_t)(lv_now - lv_cb_flash_t) >= 130) {
        lv_cb_flash_on = false; lv_pg_dirty = true;
    }
    /* During a swipe the banner stays put (Mobandy 2026-11-30); ticker resumes on the landed still. */
    if (!banner_first && !lv_pg_anim && !lv_pg_dragging) lv_ticker_tick();
}

static void lv_pg_pill_go(int pill, int dir)
{
    lv_pg_pill_on = pill; lv_pg_pill_t = lv_now; lv_pg_pill_guard = lv_now; lv_pg_dirty = true;
    lv_pg_start_slide(dir);   /* no wrap: past an end this is the 18 px bounce */
}

static const char *lv_pg_tap(int x, int y)
{
    if (lv_pg_swiped) { lv_pg_swiped = false; return "pager-swipe"; }
    if (lv_pg_anim) return "pager-busy";
#if LV_NO_BANNER_BACK
    /* v1.2.32 (Mobandy 2026-11-29): on a pager sub-screen the LEFT pin strip (same 3 zones that cycle pages on the pager) is Back. */
    if (lv_ls_active() || lv_rs_active() || lv_mg_active()) for (int i = 0; i < 3; ++i) if (lv_in(LV_PG_PINHIT_L[i], x, y)) return lv_back();
#endif
#if LV_MOCK_MOGOTCHIBOT
    if (lv_mg_active()) {
        /* v1.2.33 MOGOTCHIbot awake screen: the RIGHT pin strip steps the control list, top half up / bottom half down.
         * Same 3 hit zones and the same 280 ms guard as the RADARbot termlist; no glow, no new button. */
        for (int i = 0; i < 3; ++i) if (lv_in(LV_PG_PINHIT_R[i], x, y)) {
            if (lv_pg_pill_guard && (int32_t)(lv_now - lv_pg_pill_guard) < LV_PG_PILL_DEBOUNCE) return "pager-chip-debounce";
            lv_pg_pill_guard = lv_now;
            return lv_mg_step(y < (LV_PG_PIN_R.y0 + LV_PG_PIN_R.y1 + 1) / 2 ? -1 : +1);
        }
        const char *a = lv_mg_tap(x, y); return a ? a : "mogosub-none";
    }
#endif
#if LV_MOCK_RADARBOT
    if (lv_rs_active()) {
        lv_rs_tapx = x; lv_rs_tapy = y; lv_rs_tap_t = lv_now;
        /* termlist (Mobandy 2026-11-29 3:31 PM ET): the RIGHT pin strip steps the ping list, top half up / bottom half down.
         * Same 3 hit zones and the same 280 ms guard as the pager's pin-strip scroll; no glow, no new button. */
        for (int i = 0; i < 3; ++i) if (lv_in(LV_PG_PINHIT_R[i], x, y)) {
            if (lv_pg_pill_guard && (int32_t)(lv_now - lv_pg_pill_guard) < LV_PG_PILL_DEBOUNCE) return "pager-chip-debounce";
            lv_pg_pill_guard = lv_now;
            return lv_rs_step(y < (LV_PG_PIN_R.y0 + LV_PG_PIN_R.y1 + 1) / 2 ? -1 : +1);
        }
        const char *a = lv_rs_tap(x, y); return a ? a : "radarsub-none";
    }
#endif
#if LV_CYD27_LOGSUB
    if (lv_ls_active()) {   /* CYD-27 mock: LOGbot subscreen. Every tap is the "last tap" the TOUCH cell reports. */
        lv_ls_tx = x; lv_ls_ty = y;
#if LV_CYD27_LOGSUB_B
        lv_lsb_tap_t = lv_now;
#endif
#if LV_CYD27_LOGSUB_B
        { const char *a = lv_lsb_tap(x, y); if (a) return a; }
        return "logsub-none";
#else
        if (x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH) { lv_lb_tab ^= 1; lv_ls_rkey = 0xFFFFFFFFu; lv_pg_dirty = true; return "logsub-tab"; }
        return "logsub-none";
#endif
    }
#endif
    if (lv_cb_confirm && lv_pg_page == LV_PG_CTL) return lv_controlbot_tap(x, y);   /* v1.2.32: the EXIT box is modal (pins / ticker too) */
    if (lv_pg_pill_guard && (int32_t)(lv_now - lv_pg_pill_guard) < LV_PG_PILL_DEBOUNCE) return "pager-chip-debounce";
    { const int ch = lv_pg_chip_at(x, y);
      if (ch == 1) { lv_pg_pill_go(1, -1); return "pager-pin-left"; }
      if (ch == 2) { lv_pg_pill_go(2, +1); return "pager-pin-right"; } }
    if (y <= LV_PG_TICK_Y1) return "pager-ticker";   /* banner: not a swipe zone, does not jump to SCAN */
#if LV_MOCK_MOGOTCHIBOT
    if (lv_pg_page == LV_PG_MOGOTCHI) { const char *a = lv_mg_tap(x, y); if (a) return a; }
#endif
    if (lv_in(LV_PG_COIL, x, y)) return "pager-coil";
    if (lv_pg_page == LV_PG_CTL) return lv_controlbot_tap(x, y);
    if (lv_in(LV_CB_FACE, x, y)) {
        if (lv_pg_page == LV_PG_BOTPHEUS) { lv_go_soon(LV_SC_MO, 0); return "pager-botpheus-eb3"; }
        if (lv_pg_page == LV_PG_HACKBOT)  { lv_go_soon(LV_SC_DL, 0); return "pager-hackbot-game"; }
        if (lv_pg_page == LV_PG_GIBSON)   { lv_go_soon(LV_SC_RADAR, 0); return "pager-gibson-radar"; }
#if LV_PG_TERMINAL_PAGE
#if LV_TPS_G2_ONLY
        if (lv_pg_page == LV_PG_TERMINAL) { lv_go_soon(LV_SC_TPSG2, 0); return "pager-terminal-g2"; }   /* v1.2.23: G2 is THE TERMINALbot screen */
#else
        if (lv_pg_page == LV_PG_TERMINAL) { lv_go_soon(LV_SC_TERM, 0); return "pager-terminal"; }   /* 7db0c6d */
#endif
#endif
    }
#if LV_PG_TERMINAL_PAGE && LV_TPS_G2_ONLY
    /* v1.2.25: the CYD-17 typist panel also opens G2 (it looks like the terminal). */
    if (lv_pg_page == LV_PG_TERMINAL && x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH) {
        lv_go_soon(LV_SC_TPSG2, 0); return "pager-terminal-g2-panel";
    }
#endif
#if LV_MOCK_RADARBOT
    if (lv_pg_page == LV_PG_RADAR && lv_in(LV_CB_FACE, x, y)) { lv_rs_enter(); return "pager-radarbot-sub"; }   /* MOCK: the RADARbot chip opens its radar subscreen */
#endif
#if LV_CYD19_LOGBOT
    if (lv_pg_page == LV_PG_LOGBOT && (lv_in(LV_CB_FACE, x, y) || (x >= LV_CB_PX0 && x < LV_CB_PX0 + LV_CB_PW && y >= LV_CB_PY0 && y < LV_CB_PY0 + LV_CB_PH))) {
#if LV_CYD27_LOGSUB
        if (lv_in(LV_CB_FACE, x, y)) { lv_ls_enter(); return "pager-logbot-sub"; }   /* CYD-27 mock: the LOGbot chip opens its subscreen */
#endif
        lv_lb_tab ^= 1; lv_pg_dirty = true; return "pager-logbot-tab";   /* CYD-19 mock: tap the face or the log panel toggles SCAN LOG <-> SYSTEM LOG */
    }
#endif
    return "none";
}

static void lv_pg_touch(bool down, int x, int y)
{
    if (lv_pg_anim) return;
    if (lv_ls_active() || lv_rs_active() || lv_mg_active()) return;   /* CYD-27 mock: no coil swipe on the subscreen (v1.2.33: + MOGOTCHIbot awake) */
    if (down) {
        if (!lv_pg_dragging) {
            if (lv_pg_chip_at(x, y)) return;   /* v1.2.5: a chip press is not a coil swipe; wait for the release tap */
            if (!lv_in(LV_PG_COIL, x, y)) return;   /* v1.2.1: swipe starts on the coil strip only (not the banner) */
            lv_pg_dragging = true; lv_pg_dx0 = x; lv_pg_dy0 = y; lv_pg_drag = 0;
            const int left = lv_pg_page - 1, right = lv_pg_page + 1;
            lv_pg_cache_begin(lv_pg_page, (right < LV_PG_N) ? right : (left >= 0 ? left : lv_pg_page));
            lv_pg_prof_start(3);
        } else {
            int dx = x - lv_pg_dx0;
            if ((lv_pg_page == 0 && dx > 0) || (lv_pg_page == LV_PG_N - 1 && dx < 0)) dx = dx * 35 / 100;
            lv_pg_drag = dx;
            lv_pg_dirty = true;
        }
        return;
    }
    if (!lv_pg_dragging) return;
    const int dx = lv_pg_drag;
    lv_pg_dragging = false; lv_pg_drag = 0;
    const int thresh = 240 * 18 / 100;   /* 18 % of the panel, same idea as the HTML mock */
    if (dx <= -thresh || dx <= -40) { lv_pg_swiped = true; lv_pg_start_slide(+1); }
    else if (dx >= thresh || dx >= 40) { lv_pg_swiped = true; lv_pg_start_slide(-1); }
    else if ((lv_pg_page == 0 && dx > 8) || (lv_pg_page == LV_PG_N - 1 && dx < -8)) {
        lv_pg_swiped = true; lv_pg_start_slide(dx < 0 ? +1 : -1); /* bounce at the end */
    } else {
#if LV_PG_PROF
        if (lv_pg_prof) { lv_pg_flip_log("drag-cancel"); lv_pg_prof = false; }
#endif
        lv_pg_cache_end(); lv_c17_slide_end(lv_pg_page);
        lv_pg_dirty = true; /* snap back */
    }
}

static void lv_pg_set_page(int p)
{
    if (p < 0) p = 0; if (p >= LV_PG_N) p = LV_PG_N - 1;
    lv_pg_page = p; lv_pg_anim = 0; lv_pg_dirty = true; lv_cb_confirm = false;
#if LV_CYD27_LOGSUB
    lv_ls_on = false;   /* CYD-27 mock: a sim page jump leaves the subscreen */
#endif
#if LV_MOCK_RADARBOT
    lv_rs_on = false;
#endif
#if LV_MOCK_MOGOTCHIBOT
    lv_mg_awake = false;   /* v1.2.33: a page jump leaves the MOGOTCHIbot awake screen */
#endif
}
