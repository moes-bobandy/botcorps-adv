/* MOCK ONLY (2026-11-28, RADARbot, sim-only, NOT in any bin, no radio code): 7th pager page + radar-blip subscreen.
 * Off by default: LV_MOCK_RADARBOT is 0, so firmware and v1.2.31 renders are byte-identical (every hook compiles away).
 * RADARbot is a PASSIVE, receive-only signal-strength monitor. This file only DRAWS: every blip, dBm figure and distance below is
 * generated SAMPLE art (EX.DATA); nothing here reads or drives a radio.
 *
 * MAIN page: the locked pager board (pins, coil, bezel, banner, pips) + the standard CYD-17 typed panel ("> RADARbot ...").
 *   The chip face is the SAME 110x110 chip-plate art (blob 2) every bot uses, painted ONE flat solid Blaze Pink (no shading, gradient or
 *   shine), the art's black eye sockets kept, with the same pager code rain (lv_pg_rain_row) in purple. Bezel / pins / ring stay grey.
 * SUBSCREEN (tap the chip; the banner Stripe-Slot back returns, same as LOGbot's subscreen): identical board; ONLY the centre square
 *   (65,88)-(174,197) changes into the radar-blip screen: same purple rain behind, 3 range rings, crosshair, a sweeping beam with a
 *   fading trail, device blips that drift at different distances, bright when the beam passes, an expanding ping ring, and a
 *   pixel-font dBm / distance readout. Ink is the live theme (lv_theme_at), the blips use fixed white-hot cores. Host float trig
 *   (a firmware port would use the existing LUTs). */
#pragma once
#if LV_MOCK_RADARBOT
#include <math.h>
static uint32_t lv_rs_t0 = 0, lv_rs_tap_t = 0; static int lv_rs_tapx = -1, lv_rs_tapy = -1;
static inline bool lv_rs_active(void) { return lv_rs_on && lv_scr == LV_SC_HOME && lv_pg_page == LV_PG_RADAR; }
static void lv_rs_enter(void) { lv_rs_on = true; lv_rs_t0 = lv_now; lv_pg_dirty = true; }
static void lv_rs_leave(void) { lv_rs_on = false; lv_pg_dirty = true; }

#define LV_RS_BLAZE_PINK 0xFF1F8E   /* "Blaze Pink": one flat solid face colour (hot pink, the pink sibling of BLAZE ORANGE #FF6D00) */
#define LV_RS_SWEEP_MS 2600
#define LV_RS_R 50.f
#define LV_RS_NB 8
struct LvRsBlip { float a0, r0, w, rv, rk, ph; };   /* start angle (rad, cw from up), dist 0..1, angular speed rad/s, radial wobble amp, wobble rate, phase */
static const LvRsBlip LV_RS_B[LV_RS_NB] = {
    { 0.55f, 0.30f,  0.030f, 0.030f, 0.9f, 0.0f }, { 1.70f, 0.52f, -0.045f, 0.040f, 0.7f, 1.3f },
    { 2.60f, 0.78f,  0.020f, 0.050f, 0.5f, 2.1f }, { 3.55f, 0.40f,  0.060f, 0.030f, 1.1f, 0.7f },
    { 4.30f, 0.66f, -0.025f, 0.045f, 0.8f, 3.0f }, { 5.20f, 0.22f, -0.070f, 0.020f, 1.3f, 4.1f },
    { 5.95f, 0.88f,  0.015f, 0.040f, 0.6f, 5.0f }, { 1.05f, 0.92f, -0.020f, 0.030f, 0.4f, 2.7f },
};
static const float LV_RS_2PI = 6.2831853f;
struct LvRsFrame { uint32_t key; float sw; float bx[LV_RS_NB], by[LV_RS_NB], ba[LV_RS_NB], br[LV_RS_NB]; float since[LV_RS_NB]; int dbm[LV_RS_NB]; int near; };
static LvRsFrame lv_rs_f = { 0xFFFFFFFFu };
static void lv_rs_calc(void)
{
    const uint32_t t = lv_rs_active() ? (uint32_t)(lv_now - lv_rs_t0) : lv_now;
    if (lv_rs_f.key == t + 1u) return;
    lv_rs_f.key = t + 1u;
    const float ts = (float)t * 0.001f;
    lv_rs_f.sw = fmodf((float)(t % LV_RS_SWEEP_MS) * (LV_RS_2PI / (float)LV_RS_SWEEP_MS), LV_RS_2PI);
    int best = 0, bestd = -999;
    for (int i = 0; i < LV_RS_NB; ++i) {
        const LvRsBlip &b = LV_RS_B[i];
        float a = fmodf(b.a0 + b.w * ts + 40.f * LV_RS_2PI, LV_RS_2PI);
        float r = b.r0 + b.rv * sinf(ts * b.rk + b.ph); if (r < 0.08f) r = 0.08f; if (r > 0.96f) r = 0.96f;
        lv_rs_f.ba[i] = a; lv_rs_f.br[i] = r;
        lv_rs_f.bx[i] = 54.5f + LV_RS_R * r * sinf(a); lv_rs_f.by[i] = 54.5f - LV_RS_R * r * cosf(a);
        float d = lv_rs_f.sw - a; d = fmodf(d + 4.f * LV_RS_2PI, LV_RS_2PI);   /* radians since the beam passed (0 = now) */
        lv_rs_f.since[i] = d;
        lv_rs_f.dbm[i] = -(35 + (int)(r / 0.92f * 58.f));   /* sample map: closer = stronger */
        if (lv_rs_f.dbm[i] > bestd) { bestd = lv_rs_f.dbm[i]; best = i; }
    }
    lv_rs_f.near = best;
}
static inline uint16_t lv_rs_ink(int role, int x, int y)
{
    return lv_c17_role_px(role, lv_theme_at(lv_theme, x, y));
}
static void lv_rs_text35(uint16_t *row, int y, int x, int gy, const char *s, uint16_t c)
{
    if (y < gy - 1 || y > gy + 5) return;
    for (int pass = 0; pass < 2; ++pass)   /* pass 0: black keyline (every lit pixel grown by 1 px), pass 1: ink */
        for (int i = 0; s[i]; ++i) {
            int uc = (unsigned char)s[i]; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) continue;
            const uint16_t g = LV_F35[uc - 32];
            for (int bb = 0; bb < 5; ++bb) for (int cc = 0; cc < 3; ++cc) if (g >> (14 - (bb * 3 + cc)) & 1) {
                const int px = x + i * 4 + cc, py = gy + bb;
                if (pass == 0) { if (y >= py - 1 && y <= py + 1) { for (int ox = -1; ox <= 1; ++ox) { const int qx = px + ox; if (qx >= LV_PG_FX_X0 + 2 && qx < LV_PG_FX_X0 + LV_PG_FX_S - 2 && (ox == 0 || y == py)) row[qx] = 0; } } }
                else if (y == py) row[px] = c;
            }
        }
}
static void lv_rs_flat_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    const int X0 = LV_PG_FX_X0;
    if (fr) memcpy(row + X0, fr, LV_PG_FACE_S * 2);
    const uint16_t pink = lv_hex(LV_RS_BLAZE_PINK);
    for (int lx = 0; lx < LV_PG_FACE_S; ++lx) if (row[X0 + lx] != 0) row[X0 + lx] = pink;   /* the art's black eye sockets stay black */
    const uint16_t pal[3] = { lv_hex(0xE9C6FF), lv_hex(0xA24BFF), lv_hex(0x3B0C78) };   /* the home-board rain pattern, in purple */
    lv_pg_rain_row(row, y, pal, 1, LV_PG_RADAR);
}
static void lv_rs_radar_row(uint16_t *row, int y)
{
    lv_rs_calc();
    const int X0 = LV_PG_FX_X0, ly = y - LV_PG_FX_Y0;
    const uint16_t fill = lv_rgb(3, 5, 9);
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = fill;
    const uint16_t pal[3] = { lv_hex(0xE9C6FF), lv_hex(0xA24BFF), lv_hex(0x3B0C78) };
    lv_pg_rain_row(row, y, pal, 0, LV_PG_RADAR);   /* same purple rain, behind the radar */
    /* darken the rain a touch under the radar plane so rings / blips / text read (rain stays visible) */
    for (int x = X0; x < X0 + LV_PG_FX_S; ++x) if (row[x] != fill) row[x] = lv_mix(fill, row[x], 8, 16);
    const float cy = 54.5f;
    const float sw = lv_rs_f.sw;
    for (int lx = 2; lx < LV_PG_FX_S - 2; ++lx) {
        const int x = X0 + lx;
        const float dx = (float)lx - 54.5f, dy = (float)ly - cy, d = sqrtf(dx * dx + dy * dy);
        if (d > LV_RS_R + 0.5f) continue;
        const uint16_t inkH = lv_rs_ink(C17_HOT, x, y), inkM = lv_rs_ink(C17_MID, x, y);
        /* sweep trail + beam */
        float ang = atan2f(dx, -dy); if (ang < 0.f) ang += LV_RS_2PI;
        float dl = sw - ang; dl = fmodf(dl + 4.f * LV_RS_2PI, LV_RS_2PI);   /* radians behind the beam */
        if (dl < 2.2f && d < LV_RS_R) {
            const float k = 1.f - dl / 2.2f; const int a = (int)(k * k * 9.f);
            if (a > 0) row[x] = lv_mix(row[x], inkM, a, 16);
        }
        if (dl < 0.045f + 0.5f / (d + 6.f) && d < LV_RS_R) row[x] = lv_hex(0xFFFFFF);   /* beam line: white-hot, ~1 px wide at any range */
        else if (dl > 6.283f - 0.02f) row[x] = lv_hex(0xFFFFFF);
        /* rings (outer solid, inner two dotted), crosshair + ticks */
        const int rd = (int)(d + 0.5f);
        if (rd == 50) row[x] = lv_mix(row[x], inkH, 15, 16);
        else if ((rd == 34 || rd == 17) && ((lx + ly) & 1) == 0) row[x] = lv_mix(row[x], inkH, 14, 16);
        if ((lx == 54 || lx == 55 || ly == 54 || ly == 55) && ((lx + ly) & 3) < 2 && d < 49.5f && dl > 0.06f) row[x] = lv_mix(row[x], inkM, 10, 16);
    }
    /* blips */
    for (int i = 0; i < LV_RS_NB; ++i) {
        const float bx = lv_rs_f.bx[i], by = lv_rs_f.by[i], since = lv_rs_f.since[i];
        const float dyb = (float)ly - by; if (dyb < -7.f || dyb > 7.f) continue;
        const int near = lv_rs_f.dbm[i] > -52;
        const float rb = near ? 2.6f : (lv_rs_f.dbm[i] > -68 ? 1.9f : 1.3f);
        const float fade = 1.f - since / LV_RS_2PI * 0.88f;   /* phosphor: brightest just after the beam, dimmer by the next pass */
        const int a = (int)(fade * 16.f + 0.5f);
        const float ringr = since < 1.0f ? 2.f + since * 9.f : -1.f;   /* expanding ping ring while it is fresh */
        for (int lx = (int)bx - 8; lx <= (int)bx + 8; ++lx) {
            if (lx < 2 || lx >= LV_PG_FX_S - 2) continue;
            const float dx = (float)lx - bx, d = sqrtf(dx * dx + dyb * dyb);
            const int x = X0 + lx;
            const float cr = sqrtf((lx - 54.5f) * (lx - 54.5f) + (ly - cy) * (ly - cy)); if (cr > LV_RS_R + 0.5f) continue;
            if (d <= rb) row[x] = lv_mix(row[x], lv_hex(0xFFFFFF), a < 5 ? 5 : a, 16);
            else if (d <= rb + 1.f) row[x] = lv_mix(row[x], lv_rs_ink(C17_HOT, x, y), a < 4 ? 4 : (a * 3) / 4, 16);
            else if (ringr > 0.f && fabsf(d - ringr - rb) < 0.6f) row[x] = lv_mix(row[x], lv_rs_ink(C17_LEAD, x, y), (int)((1.f - since) * 14.f), 16);
        }
        if (i == lv_rs_f.near) {   /* strongest device: four corner brackets */
            const int ix = (int)(bx + 0.5f), iy = (int)(by + 0.5f), h = 5;
            const int ry = ly - iy;
            if (ry == -h || ry == h) { for (int k = 0; k < 3; ++k) { const int xs[2] = { ix - h + k, ix + h - k }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); } }
            else if (ry > -h && ry < h && (ry <= -h + 2 || ry >= h - 2)) { const int xs[2] = { ix - h, ix + h }; for (int s = 0; s < 2; ++s) if (xs[s] >= 2 && xs[s] < LV_PG_FX_S - 2) row[X0 + xs[s]] = lv_rs_ink(C17_LEAD, X0 + xs[s], y); }
        }
    }
    /* readout (pixel font): strongest device dBm + rough distance, device count, label */
    char t[16]; const int dbm = lv_rs_f.dbm[lv_rs_f.near];
    const int m = (int)(powf(10.f, (float)(-40 - dbm) / 25.f) + 0.5f);
    snprintf(t, sizeof t, "%d DBM", dbm);
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 4, y));
    snprintf(t, sizeof t, "%d M", m);
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(t), LV_PG_FX_Y0 + 98, t, lv_rs_ink(C17_LEAD, X0 + 90, y));
    lv_rs_text35(row, y, X0 + 4, LV_PG_FX_Y0 + 5, "RADAR", lv_rs_ink(C17_TAG, X0 + 4, y));
    snprintf(t, sizeof t, "%d DEV", LV_RS_NB);
    lv_rs_text35(row, y, X0 + LV_PG_FX_S - 4 - 4 * (int)strlen(t), LV_PG_FX_Y0 + 5, t, lv_rs_ink(C17_TAG, X0 + 90, y));
    /* 1 px theme-ink inner rim, like the LOGbot window, so the black chip bezel stays and the square reads as a plate */
    if (ly < 2 || ly > LV_PG_FX_S - 3) { for (int x = X0; x < X0 + LV_PG_FX_S; ++x) row[x] = lv_rs_ink((ly == 0 || ly == LV_PG_FX_S - 1) ? C17_T1 : C17_MID, x, y); }
    else { row[X0] = row[X0 + LV_PG_FX_S - 1] = lv_rs_ink(C17_T1, X0, y); row[X0 + 1] = row[X0 + LV_PG_FX_S - 2] = lv_rs_ink(C17_MID, X0 + 1, y); }
}
static void lv_rs_face_row(uint16_t *row, int y, const uint8_t *fr)
{
    if (lv_rs_active()) lv_rs_radar_row(row, y); else lv_rs_flat_face_row(row, y, fr);
}
#else
#define lv_rs_active() false
#endif
