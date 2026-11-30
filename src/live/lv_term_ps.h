/* MOCK 2026-11-25 (rev CYD-15): two full-screen power-save typists, no chrome.
 * A = scrolling wrapped log. B = Format-Table, one table per hunt class.
 * Passive pre-scan: auto-typed commands and labels use the locked Defend
 * command language (verb + device [+ sub]; core scan/lock/zap/purge/restart;
 * BOTS[] / LV_HUNT_NAME short names; zap_try_cmd tags "gibson> …",
 * "[ .. ] SCAN NAME N LIVE", "[ -- ] NO NAME ON GRID"). Only the scan verb
 * is issued — this screen does not take input. Each find is listed by name
 * and device-bot class (LV_HUNT_BOT / short_name). SAMPLE data.
 * Visuals are guided by 1999 Matrix opening references (field, phosphor green,
 * type-out cadence, block cursor, glyph glow) but the language and layout
 * are BOTcorps, not a film replica. No film lines. Adv operator mock was
 * not recovered.
 * Enter A from TERM LIST (or psterm / tpsa). Enter B from tpsb / psterm-table.
 * Exit either by tapping anywhere (back to TERM). No on-screen controls. */
#pragma once
#if LV_TERM_PS

#define LV_TPS_PERIOD 120          /* power-save frame interval, ms */
#define LV_TPS_MS      80          /* typist ms/char — deliberate; see README */
#define LV_TPS_PAD     3           /* extra typist ticks at end of each line */
#define LV_TPS_X      14           /* left margin: sparse black field */
#define LV_TPS_Y      16           /* top margin */
#define LV_TPS_ROW    14           /* 7 px glyph + 7 px black */
#define LV_TPS_CW      6
#define LV_TPS_COLS   35           /* 14 + 35*6 = 224, 16 px right margin */
#define LV_TPS_MAXL   96
#define LV_TPS_LSZ    40
#define LV_TPS_DIM_BRI 20          /* backlight percent for non-G2 TPS screens only; G2 never overrides brightness */

/* Frame-sampled / measured greens (comparison refs, not film frames shipped):
 * body #33e59a (terminal text, kirocrew 4K sample, hue ~154°);
 * glow / trail #00351d and field #000200 (Jonny Campbell rain/field samples);
 * fresh glyph #5FFFAF (MatrixHasYou closest 8-bit match);
 * block cursor #B2FFFE (kirocrew opening-frame cursor). */
static const uint16_t LV_TPS_BG    = lv_rgb(0, 2, 0);
static const uint16_t LV_TPS_INK   = lv_hex(0x33e59a);
static const uint16_t LV_TPS_GLOW  = lv_hex(0x00351d);
static const uint16_t LV_TPS_HOT   = lv_hex(0x5FFFAF);
static const uint16_t LV_TPS_CUR   = lv_hex(0xB2FFFE);

static uint32_t lv_tps_t0 = 0;
static int lv_tps_bri_saved = 80, lv_tps_bri_on = 0;
static char lv_tps_line[LV_TPS_MAXL][LV_TPS_LSZ];
static int lv_tps_n = 0, lv_tps_emit = 0, lv_tps_phase = 0;   /* 0 header, 1 body, 2 done */

static void lv_tps_add_raw(const char *s)
{
    if (lv_tps_n >= LV_TPS_MAXL) {
        memmove(lv_tps_line[0], lv_tps_line[1], (LV_TPS_MAXL - 1) * LV_TPS_LSZ);
        --lv_tps_n;
    }
    snprintf(lv_tps_line[lv_tps_n], LV_TPS_LSZ, "%s", s);
    ++lv_tps_n;
}

static void lv_tps_add(const char *fmt, ...)
{
    char buf[96];
    if (!fmt || !fmt[0]) { lv_tps_add_raw(""); return; }
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    const char *p = buf;
    while (*p) {
        int n = (int)strlen(p);
        if (n <= LV_TPS_COLS) { lv_tps_add_raw(p); break; }
        int k = LV_TPS_COLS;
        for (int i = LV_TPS_COLS; i > LV_TPS_COLS / 2; --i) if (p[i] == ' ') { k = i; break; }
        char cut[LV_TPS_LSZ]; memcpy(cut, p, (size_t)k); cut[k] = 0;
        lv_tps_add_raw(cut);
        p += k; if (*p == ' ') ++p;
    }
}

static int lv_tps_class(const LvFind &f)
{
    for (int h = 0; h < LV_NHUNT; ++h) if (lv_hunt_match(h, f)) return h;
    return -1;
}

static void lv_tps_header(void)
{
    /* Locked command-sheet core row (botcorps_ui.cpp: "core" = "scan lock zap purge restart"). */
    lv_tps_add("core  scan lock zap purge restart");
    lv_tps_add("SAMPLE. low power pre-scan.");
    lv_tps_add("");
}

/* Hunt-class order as Mobandy listed; names are locked LV_HUNT_NAME / BOTS[].short_name. */
static const int LV_TPS_ORD[LV_NHUNT] = {
    LV_H_AIRTAG, LV_H_KEYFOB, LV_H_DEAUTH, LV_H_META, LV_H_HACK,
    LV_H_SKIMMER, LV_H_FLOCK, LV_H_FLIPPER, LV_H_DRONE, LV_H_SAMSUNG
};

/* ---- A: scrolling typist log. Commands and tags from LOCK-DEFEND-CMDS (verb + device [+ sub]);
 * output labels from zap_try_cmd: "gibson> …", "[ .. ] SCAN NAME N LIVE", "[ -- ] NO NAME ON GRID".
 * Passive only: auto-typed verb is scan (list what's around). lock/zap/purge are not issued. ---- */
static void lv_tps_log_find_a(const LvFind &f, int h)
{
    char name[20], cls[16];
    lv_label(f, name, sizeof name);
    if (h >= 0) snprintf(cls, sizeof cls, "%s", LV_HUNT_BOT[h]);
    else snprintf(cls, sizeof cls, "%s", f.kind == LV_K_WIFI ? "wifi" : "bluetooth");
    if (f.kind == LV_K_WIFI && f.ch)
        lv_tps_add("%s  %s  %ddBm ch%d", name, cls, (int)f.rssi, (int)f.ch);
    else
        lv_tps_add("%s  %s  %ddBm", name, cls, (int)f.rssi);
}

static int lv_tps_count_class(int h, int kind)
{
    int n = 0;
    for (int i = 0; i < lv_nf; ++i) {
        if (kind >= 0 && lv_f[i].kind != kind) continue;
        if (h >= 0 && !lv_hunt_match(h, lv_f[i])) continue;
        if (h < 0 && lv_tps_class(lv_f[i]) >= 0) continue;   /* uncategorized only */
        ++n;
    }
    return n;
}

static void lv_tps_list_class_a(int h, int kind)
{
    for (int i = 0; i < lv_nf; ++i) {
        if (kind >= 0 && lv_f[i].kind != kind) continue;
        if (h >= 0 && !lv_hunt_match(h, lv_f[i])) continue;
        if (h < 0 && lv_tps_class(lv_f[i]) >= 0) continue;
        lv_tps_log_find_a(lv_f[i], h);
    }
}

/* ---- B: Format-Table layout (MS Learn: header + dash underline, column alignment),
 * issued with the same Defend `scan <device>` lines. Columns = name + device-bot class. ---- */
static void lv_tps_ft_head(void)
{
    char h[LV_TPS_LSZ], r[LV_TPS_LSZ];
    snprintf(h, sizeof h, "%-14s %-8s %4s %2s", "NAME", "CLASS", "RSSI", "CH");
    snprintf(r, sizeof r, "%-14s %-8s %4s %2s", "--------------", "--------", "----", "--");
    lv_tps_add_raw(h);
    lv_tps_add_raw(r);
}

static void lv_tps_ft_row(const char *name, const char *cls, const char *rssi, const char *ch)
{
    char name14[16], cls8[10];
    snprintf(name14, sizeof name14, "%s", name);
    if ((int)strlen(name14) > 14) { name14[11] = '.'; name14[12] = '.'; name14[13] = '.'; name14[14] = 0; }
    snprintf(cls8, sizeof cls8, "%s", cls);
    if ((int)strlen(cls8) > 8) { cls8[8] = 0; }
    char row[LV_TPS_LSZ];
    snprintf(row, sizeof row, "%-14s %-8s %4s %2s", name14, cls8, rssi, ch);
    lv_tps_add_raw(row);
}

static void lv_tps_ft_find(const LvFind &f, int h)
{
    char name[20], cls[16], rssi[8], ch[8];
    lv_label(f, name, sizeof name);
    if (h >= 0) snprintf(cls, sizeof cls, "%s", LV_HUNT_NAME[h]);
    else snprintf(cls, sizeof cls, "%s", f.kind == LV_K_WIFI ? "wifi" : "ble");
    snprintf(rssi, sizeof rssi, "%d", (int)f.rssi);
    if (f.kind == LV_K_WIFI && f.ch) snprintf(ch, sizeof ch, "%d", (int)f.ch); else ch[0] = 0;
    lv_tps_ft_row(name, cls, rssi, ch);
}

static void lv_tps_scan_banner(int h, int n)
{
    /* zap_try_cmd scan result: "[ .. ] SCAN NAME N LIVE" or "[ -- ] NO NAME ON GRID" */
    char up[16]; snprintf(up, sizeof up, "%s", LV_HUNT_NAME[h]); lv_upcase(up);
    if (n > 0) lv_tps_add("[ .. ] SCAN %s %d LIVE", up, n);
    else lv_tps_add("[ -- ] NO %s ON GRID", up);
}

static void lv_tps_build_a(void)
{
    /* Full rebuild each pump (typist is time-budgeted from t0). Radio banners
     * stay current as WIFI/BLE finds arrive; names are listed under each class. */
    lv_tps_n = 0;
    lv_tps_header();
    int nw = 0, nb = 0;
    for (int i = 0; i < lv_nf; ++i) { if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb; }
    lv_tps_add("gibson> scan wifi");
    if (nw) lv_tps_add("[ .. ] SCAN WIFI %d LIVE", nw); else lv_tps_add("[ -- ] NO WIFI ON GRID");
    lv_tps_add("");
    lv_tps_add("gibson> scan bluetooth");
    if (nb) lv_tps_add("[ .. ] SCAN BLUETOOTH %d LIVE", nb); else lv_tps_add("[ -- ] NO BLUETOOTH ON GRID");
    lv_tps_add("");
    lv_tps_emit = 0;
    for (int i = 0; i < LV_NHUNT; ++i) {
        const int h = LV_TPS_ORD[i];
        const int n = lv_tps_count_class(h, -1);
        lv_tps_add("gibson> scan %s", LV_HUNT_NAME[h]);
        lv_tps_scan_banner(h, n);
        lv_tps_list_class_a(h, -1);
        lv_tps_add("");
        lv_tps_emit += n;
    }
    if (lv_job == LV_J_NONE && lv_nf > 0) lv_tps_add("gibson>");
}

static void lv_tps_build_b(void)
{
    lv_tps_n = 0;
    lv_tps_header();
    for (int i = 0; i < LV_NHUNT; ++i) {
        const int h = LV_TPS_ORD[i];
        const int n = lv_tps_count_class(h, -1);
        lv_tps_add("gibson> scan %s", LV_HUNT_NAME[h]);
        lv_tps_scan_banner(h, n);
        lv_tps_ft_head();
        if (n) {
            for (int k = 0; k < lv_nf; ++k) if (lv_hunt_match(h, lv_f[k])) lv_tps_ft_find(lv_f[k], h);
        }
        /* DEAUTH is not in the canned wifi/ble set — locked "NO … ON GRID", plus SAMPLE mark, no fake find */
        lv_tps_add("");
    }
    lv_tps_add("SAMPLE");
}

static void lv_tps_pump(void)
{
    if (lv_scr == LV_SC_TPSB) lv_tps_build_b();
    else lv_tps_build_a();
}

static int lv_tps_budget(void)
{
    int dt = (int)(lv_now - lv_tps_t0);
    return dt > 0 ? dt / LV_TPS_MS : 0;
}

static void lv_tps_text(LvBand &B, int x, int y, const char *s, int n, int hot)
{
    if (n <= 0 || !s[0]) return;
    char tmp[LV_TPS_LSZ];
    if (n >= LV_TPS_LSZ) n = LV_TPS_LSZ - 1;
    memcpy(tmp, s, (size_t)n); tmp[n] = 0;
    if (tmp[0]) b_text(B, x + 1, y, tmp, LV_TPS_GLOW);   /* 1 px phosphor bloom, trail green */
    b_text(B, x, y, tmp, hot ? LV_TPS_HOT : LV_TPS_INK);
    if (hot && n > 0 && ((lv_now / 90) & 1)) {           /* fresh glyph flicker, slightly hotter */
        char last[2] = { tmp[n - 1], 0 };
        b_text(B, x + (n - 1) * LV_TPS_CW, y, last, LV_TPS_CUR);
    }
}

static void lv_tps_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPS_BG);   /* #000200 field, no frame */
    lv_tps_pump();
    const int rows = (320 - LV_TPS_Y - 8) / LV_TPS_ROW;
    int budget = lv_tps_budget();
    int open = 0, remain = budget;
    for (int i = 0; i < lv_tps_n; ++i) {
        const int L = (int)strlen(lv_tps_line[i]);
        ++open;
        if (remain <= L) break;
        remain -= L + LV_TPS_PAD;
    }
    const int start = open > rows ? open - rows : 0;
    remain = budget;
    int shown = 0, cur_x = LV_TPS_X, cur_y = LV_TPS_Y, cutting = 0;
    for (int i = 0; i < lv_tps_n; ++i) {
        const int L = (int)strlen(lv_tps_line[i]);
        const int take = remain < L ? (remain < 0 ? 0 : remain) : L;
        remain -= L + LV_TPS_PAD;
        if (i < start) continue;
        if (shown >= rows) break;
        const int y = LV_TPS_Y + shown * LV_TPS_ROW;
        const int hot = (remain < 0 || i == open - 1);
        lv_tps_text(B, LV_TPS_X, y, lv_tps_line[i], take, hot);
        cur_x = LV_TPS_X + take * LV_TPS_CW;
        cur_y = y;
        cutting = remain < 0;
        ++shown;
        if (remain < 0) break;
    }
    /* film opening uses a pale block cursor (~#B2FFFE), slightly taller than the glyph */
    if ((lv_now / 500) & 1)
        b_fill(B, cur_x, cur_y, 6, 8, LV_TPS_CUR);
    (void)cutting;
}

/* ---- C & D: Matrix rain / dark-backdrop materialization (LV_SC_TPSC, LV_SC_TPSD) ----
 * Palette from 1999 Matrix opening refs (authentic.html + Jonny Campbell + kirocrew):
 * pure black #000000, stops #001F04 / #00351d / #00990B / #33e59a / #5FFFAF / #43FF33 / #E0FCD9. */
static const uint16_t LV_TPSC_BG    = lv_hex(0x000000);
static const uint16_t LV_TPSC_T0    = lv_hex(0x001F04);
static const uint16_t LV_TPSC_T1    = lv_hex(0x00351d);
static const uint16_t LV_TPSC_MID   = lv_hex(0x00990B);
static const uint16_t LV_TPSC_BODY  = lv_hex(0x33e59a);
static const uint16_t LV_TPSC_TAG   = lv_hex(0x5FFFAF);
static const uint16_t LV_TPSC_HOT   = lv_hex(0x43FF33);
static const uint16_t LV_TPSC_LEAD  = lv_hex(0xE0FCD9);

#define LV_TPSC_X     14
#define LV_TPSC_Y     16
#define LV_TPSC_CW     6
#define LV_TPSC_ROW   13           /* 7 px glyph + 6 px black gap -> 22 rows */
#define LV_TPSC_ROWS  22
#define LV_TPSC_NCOL  39           /* x = 2 + rc*6 .. 230; text col tc is rc = tc + 2 */

/* 28 Matrix-inspired 5x7 glyphs (column-major, bit0=top..bit6=bottom):
 * mirrored katakana silhouettes, 日, flipped 2/3/5/9, Z, +, *, :, =, |. */
static const uint8_t LV_TPS_RAIN_GL[28][5] = {
    {0x44,0x28,0x10,0x28,0x44}, /* X/katakana cross */
    {0x42,0x22,0x1E,0x02,0x40}, /* mirrored ﾊ/ﾇ */
    {0x40,0x44,0x7F,0x04,0x04}, /* mirrored ﾋ */
    {0x44,0x24,0x14,0x0B,0x00}, /* mirrored ｼ */
    {0x04,0x48,0x20,0x1F,0x04}, /* mirrored ﾂ */
    {0x06,0x49,0x29,0x1F,0x01}, /* mirrored ｳ */
    {0x04,0x44,0x3F,0x04,0x04}, /* mirrored ﾅ */
    {0x22,0x24,0x48,0x48,0x10}, /* mirrored ﾐ */
    {0x12,0x12,0x3F,0x12,0x42}, /* mirrored ﾓ */
    {0x22,0x22,0x22,0x22,0x22}, /* ﾆ bars */
    {0x08,0x3F,0x08,0x48,0x3F}, /* mirrored ｻ */
    {0x01,0x41,0x21,0x1F,0x01}, /* mirrored ﾜ */
    {0x04,0x24,0x5F,0x0C,0x04}, /* mirrored ｵ */
    {0x00,0x1F,0x00,0x40,0x3F}, /* mirrored ﾘ */
    {0x14,0x08,0x7F,0x08,0x14}, /* mirrored ﾎ */
    {0x02,0x46,0x2A,0x12,0x02}, /* mirrored ﾏ */
    {0x41,0x41,0x7F,0x41,0x41}, /* ｴ */
    {0x12,0x7F,0x12,0x24,0x04}, /* mirrored ｷ */
    {0x40,0x38,0x44,0x42,0x38}, /* mirrored ﾑ */
    {0x05,0x45,0x25,0x1D,0x05}, /* mirrored ﾃ */
    {0x04,0x44,0x3E,0x05,0x04}, /* mirrored ｹ */
    {0x42,0x24,0x18,0x24,0x42}, /* ﾒ */
    {0x40,0x3F,0x04,0x04,0x7E}, /* mirrored ｶ */
    {0x7F,0x49,0x49,0x49,0x7F}, /* 日 */
    {0x46,0x49,0x49,0x49,0x32}, /* flipped 2/5 */
    {0x61,0x59,0x49,0x4D,0x43}, /* Z */
    {0x08,0x08,0x3E,0x08,0x08}, /* + */
    {0x00,0x14,0x7F,0x14,0x00}, /* |+ */
};

static inline uint16_t lv_tpsc_max_rgb(uint16_t a, uint16_t b)
{
    uint16_t r = (a >> 11) > (b >> 11) ? (a & 0xF800) : (b & 0xF800);
    uint16_t g = ((a >> 5) & 63) > ((b >> 5) & 63) ? (a & 0x07E0) : (b & 0x07E0);
    uint16_t bl = (a & 31) > (b & 31) ? (a & 31) : (b & 31);
    return r | g | bl;
}

static inline void b_max_pix(LvBand &B, int x, int y, uint16_t c)
{
    if (x < 0 || x >= 240 || y < B.y0 || y >= B.y0 + B.h) return;
    uint16_t &dst = B.px[(y - B.y0) * B.w + x];
    dst = lv_tpsc_max_rgb(dst, c);
}

static void lv_tpsc_draw_cols(LvBand &B, int x, int y, const uint8_t col5[5], uint16_t fg, uint16_t g1, uint16_t g2)
{
    if (g2) {
        for (int c = 0; c < 5; ++c) {
            const uint8_t m = col5[c];
            for (int r = 0; r < 7; ++r) if (m & (1u << r)) {
                const int px = x + c, py = y + r;
                b_max_pix(B, px - 2, py, g2); b_max_pix(B, px + 2, py, g2);
                b_max_pix(B, px, py - 2, g2); b_max_pix(B, px, py + 2, g2);
                b_max_pix(B, px - 1, py - 1, g2); b_max_pix(B, px + 1, py - 1, g2);
                b_max_pix(B, px - 1, py + 1, g2); b_max_pix(B, px + 1, py + 1, g2);
            }
        }
    }
    if (g1) {
        for (int c = 0; c < 5; ++c) {
            const uint8_t m = col5[c];
            for (int r = 0; r < 7; ++r) if (m & (1u << r)) {
                const int px = x + c, py = y + r;
                b_max_pix(B, px - 1, py, g1); b_max_pix(B, px + 1, py, g1);
                b_max_pix(B, px, py - 1, g1); b_max_pix(B, px, py + 1, g1);
            }
        }
    }
    for (int c = 0; c < 5; ++c) {
        const uint8_t m = col5[c];
        for (int r = 0; r < 7; ++r) if (m & (1u << r)) b_max_pix(B, x + c, y + r, fg);
    }
}

static void lv_tpsc_draw_ascii(LvBand &B, int x, int y, char ch, uint16_t fg, uint16_t g1, uint16_t g2)
{
    unsigned uc = (unsigned char)ch;
    if (uc <= 32 || uc > 126) return;
    lv_tpsc_draw_cols(B, x, y, &LV_GLCD[(uc - 32) * 5], fg, g1, g2);
}

static void lv_tpsc_draw_rain(LvBand &B, int x, int y, uint32_t seed, int step_3, uint16_t fg, uint16_t g1, uint16_t g2)
{
    /* Matrix opening: selected cells swap glyphs every 3 frames, synchronized on step_3 */
    const uint32_t h = seed * 2654435761u;
    const uint32_t swap = ((h >> 11) % 3 == 0) ? (uint32_t)step_3 * 7u : 0u;
    const uint32_t idx = ((h >> 16) + swap) % 28u;
    lv_tpsc_draw_cols(B, x, y, LV_TPS_RAIN_GL[idx], fg, g1, g2);
}

static void lv_tpsc_build_lines(void)
{
    lv_tps_n = 0;
    lv_tps_header();

    int nw = 0, nb = 0;
    for (int i = 0; i < lv_nf; ++i) { if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb; }

    /* List uncategorized wifi devices under locked BOTS[0] (WIFIbot) so everything around is named + typed */
    lv_tps_add("gibson> scan wifi");
    if (nw) lv_tps_add("[ .. ] SCAN WIFI %d LIVE", nw); else lv_tps_add("[ -- ] NO WIFI ON GRID");
    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind != LV_K_WIFI || lv_tps_class(lv_f[i]) >= 0) continue;
        char nm[20]; lv_label(lv_f[i], nm, sizeof nm);
        if (lv_f[i].ch) lv_tps_add("%s  WIFIbot  %ddBm ch%d", nm, (int)lv_f[i].rssi, (int)lv_f[i].ch);
        else lv_tps_add("%s  WIFIbot  %ddBm", nm, (int)lv_f[i].rssi);
    }
    lv_tps_add("");

    /* List uncategorized bluetooth devices under locked BOTS[1] (BLE / bluetooth) */
    lv_tps_add("gibson> scan bluetooth");
    if (nb) lv_tps_add("[ .. ] SCAN BLUETOOTH %d LIVE", nb); else lv_tps_add("[ -- ] NO BLUETOOTH ON GRID");
    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind != LV_K_BLE || lv_tps_class(lv_f[i]) >= 0) continue;
        char nm[20]; lv_label(lv_f[i], nm, sizeof nm);
        lv_tps_add("%s  BLEbot  %ddBm", nm, (int)lv_f[i].rssi);
    }
    lv_tps_add("");

    for (int i = 0; i < LV_NHUNT; ++i) {
        const int h = LV_TPS_ORD[i];
        const int n = lv_tps_count_class(h, -1);
        lv_tps_add("gibson> scan %s", LV_HUNT_NAME[h]);
        lv_tps_scan_banner(h, n);
        lv_tps_list_class_a(h, -1);
        lv_tps_add("");
    }
    if (lv_job == LV_J_NONE && lv_nf > 0) lv_tps_add("gibson>");
}

static bool lv_tpsc_is_cmd_line(const char *s)
{
    return !strncmp(s, "gibson>", 7) || !strncmp(s, "[ .. ]", 6) || !strncmp(s, "[ -- ]", 6) || !strncmp(s, "core ", 5);
}

static void lv_tps_cd_scene(LvBand &B, bool veil_mode)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* pure #000000 black */
    lv_tpsc_build_lines();

    const int rel = (int)(lv_now - lv_tps_t0);
    const int rain_step = rel > 0 ? rel / LV_TPS_PERIOD : 0;
    const int step_3 = rain_step / 3;

    /* Assign ominous line start times: line 0 at 500 ms, line 1 at 1500 ms, then +840 ms per non-blank line
     * so Wi-Fi (1.2s) and BLE (6.2s) finds are already in lv_f[] before their sections begin forming. */
    int t_line[LV_TPS_MAXL];
    int tc = 500;
    for (int i = 0; i < lv_tps_n; ++i) {
        t_line[i] = tc;
        if (lv_tps_line[i][0]) tc += (i == 0 ? 1000 : 860);
    }

    int open = 0;
    for (int i = 0; i < lv_tps_n; ++i) {
        if (rel >= t_line[i] - 720) open = i + 1;
    }
    const bool all_settled = (lv_tps_n > 0 && rel > t_line[lv_tps_n - 1] + 2200);
    int start = 0;
    if (all_settled) {
        start = lv_tps_n > LV_TPSC_ROWS ? lv_tps_n - LV_TPSC_ROWS : 0;
    } else if (open > LV_TPSC_ROWS - 4) {
        start = open - (LV_TPSC_ROWS - 4);
        if (start > lv_tps_n - LV_TPSC_ROWS && lv_tps_n > LV_TPSC_ROWS) start = lv_tps_n - LV_TPSC_ROWS;
        if (start < 0) start = 0;
    }

    /* Track occupied / active cells on the visible 39x22 grid so ambient rain never clobbers settled letters */
    uint8_t busy[LV_TPSC_ROWS][LV_TPSC_NCOL];
    memset(busy, 0, sizeof busy);

    for (int row = 0; row < LV_TPSC_ROWS; ++row) {
        const int li = start + row;
        if (li >= lv_tps_n) break;
        const char *s = lv_tps_line[li];
        const int L = (int)strlen(s);
        const int y = LV_TPSC_Y + row * LV_TPSC_ROW;
        const bool is_cmd = lv_tpsc_is_cmd_line(s);

        for (int c = 0; c < L && c < 35; ++c) {
            const int rc_sp = c + 2;
            /* Keep word spaces inside settled/forming lines clear of bright rain clutter */
            if (s[c] == ' ') {
                if (rel >= t_line[li] - 240) busy[row][rc_sp] = 1;
                continue;
            }
            const int rc = c + 2;
            const int x = LV_TPSC_X + c * LV_TPSC_CW;
            /* Organic column scatter so glyphs lock out of rain rather than a flat typewriter sweep */
            const int jit = ((li * 7 + c * 11) % 5) * 80;
            const int t_lock = t_line[li] + c * 32 + jit;
            const int dt = rel - t_lock;
            const uint32_t cseed = (uint32_t)(li * 131u + c * 37u + 9u);

            if (!veil_mode) {
                /* ---- Mock C: Rain-Lock Materialize ---- */
                if (dt < -840) continue;
                if (dt < 0) {
                    /* Carrier rain stream drops down column rc toward row */
                    const int dist = (-dt) / LV_TPS_PERIOD;   /* 0..7 rows above */
                    const int r_head = row - dist;
                    for (int k = 0; k < 6; ++k) {
                        const int rr = r_head - k;
                        if (rr < 0 || rr >= LV_TPSC_ROWS || busy[rr][rc]) continue;
                        if (start + rr < li && lv_tps_line[start + rr][0] && rel >= t_line[start + rr] - 360) continue;
                        if (rr == row && dt < -360) continue;
                        const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
                        const uint16_t fg = k == 0 ? LV_TPSC_LEAD : k == 1 ? LV_TPSC_HOT : k <= 3 ? LV_TPSC_MID : LV_TPSC_T1;
                        const uint16_t g1 = k == 0 ? LV_TPSC_MID : k == 1 ? LV_TPSC_T1 : 0;
                        const uint16_t g2 = k == 0 ? LV_TPSC_T1 : 0;
                        lv_tpsc_draw_rain(B, x, ry, cseed + (uint32_t)(rr * 19 + rain_step), step_3 + rr, fg, g1, g2);
                    }
                    if (dt >= -360) {
                        busy[row][rc] = 1;
                        const uint16_t fg = dt >= -120 ? LV_TPSC_LEAD : dt >= -240 ? LV_TPSC_HOT : LV_TPSC_MID;
                        const uint16_t g1 = dt >= -240 ? LV_TPSC_MID : LV_TPSC_T1;
                        lv_tpsc_draw_rain(B, x, y, cseed + (uint32_t)(rain_step * 5), rain_step, fg, g1, dt >= -120 ? LV_TPSC_T1 : 0);
                    }
                } else {
                    busy[row][rc] = 1;
                    if (dt < 240) {
                        /* Bright white-green lock flare + faint rain drop passing beneath */
                        lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_LEAD, LV_TPSC_MID, LV_TPSC_T1);
                        const int sub = 1 + dt / 120;
                        for (int k = 0; k < 2; ++k) {
                            const int rr = row + sub + k;
                            if (rr < LV_TPSC_ROWS && !busy[rr][rc]) {
                                const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
                                lv_tpsc_draw_rain(B, x, ry, cseed + (uint32_t)rr * 13u, step_3, k == 0 ? LV_TPSC_MID : LV_TPSC_T0, 0, 0);
                            }
                        }
                    } else if (dt < 600) {
                        lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_TAG, LV_TPSC_T1, 0);
                    } else {
                        lv_tpsc_draw_ascii(B, x, y, s[c], is_cmd ? LV_TPSC_TAG : LV_TPSC_BODY, LV_TPSC_T1, 0);
                    }
                }
            } else {
                /* ---- Mock D: Dark-Backdrop Emerge + Rain-Veil ---- */
                if (dt < -600) continue;
                busy[row][rc] = 1;
                if (dt < -360) {
                    lv_tpsc_draw_rain(B, x, y, cseed + (uint32_t)(rain_step * 3), rain_step, LV_TPSC_T0, 0, 0);
                } else if (dt < -120) {
                    const uint16_t fg = dt >= -240 ? LV_TPSC_MID : LV_TPSC_T1;
                    lv_tpsc_draw_rain(B, x, y, cseed + (uint32_t)(rain_step * 7), rain_step, fg, LV_TPSC_T0, 0);
                } else if (dt < 0) {
                    lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_MID, LV_TPSC_T1, 0);
                } else if (dt < 240) {
                    lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_LEAD, LV_TPSC_MID, LV_TPSC_T1);
                    if (row + 1 < LV_TPSC_ROWS && !busy[row + 1][rc])
                        lv_tpsc_draw_rain(B, x, y + LV_TPSC_ROW, cseed + 29u, step_3, LV_TPSC_T1, 0, 0);
                } else if (dt < 600) {
                    lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_TAG, LV_TPSC_T1, 0);
                } else {
                    lv_tpsc_draw_ascii(B, x, y, s[c], is_cmd ? LV_TPSC_TAG : LV_TPSC_BODY, LV_TPSC_T1, 0);
                }
            }
        }
    }

    /* Ambient falling code rain behind & below lines (Matrix 1999: sparse columns, invisible gaps, 1/4 bright leaders) */
    for (int rc = 0; rc < LV_TPSC_NCOL; ++rc) {
        const uint32_t s = 0x9E3779B9u ^ (uint32_t)(rc * 2654435761u);
        const int active_mod = veil_mode ? 5 : 3;
        if ((int)((s >> 4) % (uint32_t)active_mod) != 0) continue;   /* sparse black backdrop */
        const int speed = ((s >> 8) % 2) + 1;
        const int trail = (veil_mode ? 4 : 6) + (int)((s >> 11) % 6);
        const int period = LV_TPSC_ROWS + trail + 18 + (int)((s >> 15) % 14);
        const int off = (int)((s >> 19) % (uint32_t)period);
        const int head = (rain_step * speed + off) % period;
        const bool has_lead = !veil_mode && ((s >> 2) % 4 == 0);
        const int x = 2 + rc * LV_TPSC_CW;

        for (int t = 0; t < trail; ++t) {
            const int rr = head - t;
            if (rr < 0 || rr >= LV_TPSC_ROWS) continue;
            if (busy[rr][rc]) continue;   /* never overwrite settled/locking text */
            /* behind settled upper lines, keep ambient rain faint so text dominates cleanly */
            const bool below_open = (start + rr >= open);
            uint16_t fg, g1 = 0, g2 = 0;
            if (veil_mode) {
                fg = t == 0 ? LV_TPSC_T1 : LV_TPSC_T0;
            } else if (below_open) {
                fg = (t == 0 && has_lead) ? LV_TPSC_LEAD : t == 0 ? LV_TPSC_HOT : t <= 2 ? LV_TPSC_MID : t <= 5 ? LV_TPSC_T1 : LV_TPSC_T0;
                if (t == 0 && has_lead) { g1 = LV_TPSC_MID; g2 = LV_TPSC_T1; }
                else if (t == 0) g1 = LV_TPSC_T1;
            } else {
                fg = (t == 0 && has_lead) ? LV_TPSC_MID : t <= 1 ? LV_TPSC_T1 : LV_TPSC_T0;
            }
            const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
            lv_tpsc_draw_rain(B, x, ry, s + (uint32_t)rr * 17u, step_3, fg, g1, g2);
        }
    }
}

static int lv_tps_full = 1;
static void lv_tps_cd_wrap(LvBand &B, void *)
{
    lv_tps_cd_scene(B, lv_scr == LV_SC_TPSD);
}

/* ---- E: B's Format-Table layout + C rain-lock materialize + D dark sparse backdrop ---- */
static void lv_tps_e_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* D: pure #000000 */
    lv_tps_build_b();                              /* B: per-class NAME/CLASS/RSSI/CH tables */

    const int rel = (int)(lv_now - lv_tps_t0);
    const int rain_step = rel > 0 ? rel / LV_TPS_PERIOD : 0;
    const int step_3 = rain_step / 3;

    /* Same slow ominous cadence as C/D so Wi-Fi (1.2s) / BLE (6.2s) finds exist before later tables form. */
    int t_line[LV_TPS_MAXL];
    int tc = 500;
    for (int i = 0; i < lv_tps_n; ++i) {
        t_line[i] = tc;
        if (lv_tps_line[i][0]) tc += (i == 0 ? 1000 : 860);
    }

    int open = 0;
    for (int i = 0; i < lv_tps_n; ++i) {
        if (rel >= t_line[i] - 720) open = i + 1;
    }
    const bool all_settled = (lv_tps_n > 0 && rel > t_line[lv_tps_n - 1] + 2200);
    int start = 0;
    if (all_settled) {
        start = lv_tps_n > LV_TPSC_ROWS ? lv_tps_n - LV_TPSC_ROWS : 0;
    } else if (open > LV_TPSC_ROWS - 4) {
        start = open - (LV_TPSC_ROWS - 4);
        if (start > lv_tps_n - LV_TPSC_ROWS && lv_tps_n > LV_TPSC_ROWS) start = lv_tps_n - LV_TPSC_ROWS;
        if (start < 0) start = 0;
    }

    uint8_t busy[LV_TPSC_ROWS][LV_TPSC_NCOL];
    memset(busy, 0, sizeof busy);

    for (int row = 0; row < LV_TPSC_ROWS; ++row) {
        const int li = start + row;
        if (li >= lv_tps_n) break;
        const char *s = lv_tps_line[li];
        const int L = (int)strlen(s);
        const int y = LV_TPSC_Y + row * LV_TPSC_ROW;
        const bool is_cmd = lv_tpsc_is_cmd_line(s) || !strncmp(s, "NAME", 4) || s[0] == '-';

        for (int c = 0; c < L && c < 35; ++c) {
            const int rc = c + 2;
            if (s[c] == ' ') {
                if (rel >= t_line[li] - 240) busy[row][rc] = 1;
                continue;
            }
            const int x = LV_TPSC_X + c * LV_TPSC_CW;
            const int jit = ((li * 7 + c * 11) % 5) * 80;          /* C: column scatter */
            const int t_lock = t_line[li] + c * 32 + jit;
            const int dt = rel - t_lock;
            const uint32_t cseed = (uint32_t)(li * 131u + c * 37u + 9u);

            /* C rain-lock: carrier rain descends into the cell, locks with #E0FCD9 flare, cools to green */
            if (dt < -840) continue;
            if (dt < 0) {
                const int dist = (-dt) / LV_TPS_PERIOD;
                const int r_head = row - dist;
                for (int k = 0; k < 6; ++k) {
                    const int rr = r_head - k;
                    if (rr < 0 || rr >= LV_TPSC_ROWS || busy[rr][rc]) continue;
                    if (start + rr < li && lv_tps_line[start + rr][0] && rel >= t_line[start + rr] - 360) continue;
                    if (rr == row && dt < -360) continue;
                    const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
                    const uint16_t fg = k == 0 ? LV_TPSC_LEAD : k == 1 ? LV_TPSC_HOT : k <= 3 ? LV_TPSC_MID : LV_TPSC_T1;
                    const uint16_t g1 = k == 0 ? LV_TPSC_MID : k == 1 ? LV_TPSC_T1 : 0;
                    const uint16_t g2 = k == 0 ? LV_TPSC_T1 : 0;
                    lv_tpsc_draw_rain(B, x, ry, cseed + (uint32_t)(rr * 19 + rain_step), step_3 + rr, fg, g1, g2);
                }
                if (dt >= -360) {
                    busy[row][rc] = 1;
                    const uint16_t fg = dt >= -120 ? LV_TPSC_LEAD : dt >= -240 ? LV_TPSC_HOT : LV_TPSC_MID;
                    const uint16_t g1 = dt >= -240 ? LV_TPSC_MID : LV_TPSC_T1;
                    lv_tpsc_draw_rain(B, x, y, cseed + (uint32_t)(rain_step * 5), rain_step, fg, g1, dt >= -120 ? LV_TPSC_T1 : 0);
                }
            } else {
                busy[row][rc] = 1;
                if (dt < 240) {
                    lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_LEAD, LV_TPSC_MID, LV_TPSC_T1);
                    const int sub = 1 + dt / 120;
                    for (int k = 0; k < 2; ++k) {
                        const int rr = row + sub + k;
                        if (rr < LV_TPSC_ROWS && !busy[rr][rc]) {
                            const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
                            /* drip under lock stays D-dark so the backdrop stays pitch-black */
                            lv_tpsc_draw_rain(B, x, ry, cseed + (uint32_t)rr * 13u, step_3, k == 0 ? LV_TPSC_T1 : LV_TPSC_T0, 0, 0);
                        }
                    }
                } else if (dt < 600) {
                    lv_tpsc_draw_ascii(B, x, y, s[c], LV_TPSC_TAG, LV_TPSC_T1, 0);
                } else {
                    lv_tpsc_draw_ascii(B, x, y, s[c], is_cmd ? LV_TPSC_TAG : LV_TPSC_BODY, LV_TPSC_T1, 0);
                }
            }
        }
    }

    /* D ambient: ~20% columns (mod 5), short trails, #001F04/#00351d decay, no bright leaders */
    for (int rc = 0; rc < LV_TPSC_NCOL; ++rc) {
        const uint32_t seed = 0x9E3779B9u ^ (uint32_t)(rc * 2654435761u);
        if ((int)((seed >> 4) % 5u) != 0) continue;
        const int speed = ((seed >> 8) % 2) + 1;
        const int trail = 4 + (int)((seed >> 11) % 6);
        const int period = LV_TPSC_ROWS + trail + 18 + (int)((seed >> 15) % 14);
        const int off = (int)((seed >> 19) % (uint32_t)period);
        const int head = (rain_step * speed + off) % period;
        const int x = 2 + rc * LV_TPSC_CW;
        for (int t = 0; t < trail; ++t) {
            const int rr = head - t;
            if (rr < 0 || rr >= LV_TPSC_ROWS) continue;
            if (busy[rr][rc]) continue;
            const uint16_t fg = t == 0 ? LV_TPSC_T1 : LV_TPSC_T0;
            const int ry = LV_TPSC_Y + rr * LV_TPSC_ROW;
            lv_tpsc_draw_rain(B, x, ry, seed + (uint32_t)rr * 17u, step_3, fg, 0, 0);
        }
    }
}

/* ---- F (Trace Program: scrambling digits lock into place) & G (Wake up, Neo: cursor typing) ----
 * Both fit EVERY detected device for all 10 classes + WIFI/BLE on ONE 240x320 screen (no scroll)
 * using 3x5 LV_F35 glyphs (4 px pitch = 56 cols, 8 px row pitch = 38 rows). No rain. */
#define LV_TPSF_X     8
#define LV_TPSF_Y     8
#define LV_TPSF_CW    4
#define LV_TPSF_ROW   8
#define LV_TPSF_ROWS 38
#define LV_TPSF_COLS 56

struct LvTpsFG {
    char line[44][60];
    uint8_t kind[44];   /* 0=header/cmd, 1=status, 2=device row, 3=no-grid */
    int n;
};

static void lv_tpsfg_fmt_row(char *out, size_t osz, const LvFind &f, const char *cls)
{
    char nm[24]; lv_label(f, nm, sizeof nm);
    if ((int)strlen(nm) > 22) { nm[19] = '.'; nm[20] = '.'; nm[21] = '.'; nm[22] = 0; }
    char rssi[8], ch[8];
    snprintf(rssi, sizeof rssi, "%d", (int)f.rssi);
    if (f.kind == LV_K_WIFI && f.ch) snprintf(ch, sizeof ch, "%d", (int)f.ch); else ch[0] = 0;
    snprintf(out, osz, "%-22s %-10s %4s %3s", nm, cls, rssi, ch);
}

static void lv_tpsfg_build(LvTpsFG &fg, bool is_trace, bool trace_done)
{
    fg.n = 0;
    auto push = [&](uint8_t k, const char *fmt, ...) {
        if (fg.n >= 44) return;
        va_list ap; va_start(ap, fmt);
        vsnprintf(fg.line[fg.n], sizeof fg.line[0], fmt, ap);
        va_end(ap);
        fg.kind[fg.n] = k;
        ++fg.n;
    };

    if (is_trace)
        push(0, "CALL OPT: RX  GIBSON> TRACE: %s [SAMPLE]", trace_done ? "COMPLETE" : "RUNNING ");
    else
        push(0, "GIBSON> SCAN ALL  [SAMPLE]");
    push(0, "CORE: SCAN LOCK ZAP PURGE RESTART");
    push(0, "NAME                   CLASS      RSSI  CH");
    push(0, "---------------------- ---------- ---- ---");

    int nw = 0, nb = 0;
    for (int i = 0; i < lv_nf; ++i) { if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb; }

    if (nw) push(1, "GIBSON> SCAN WIFI      [ .. ] SCAN WIFI %d LIVE", nw);
    else    push(3, "GIBSON> SCAN WIFI      [ -- ] NO WIFI ON GRID");
    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind != LV_K_WIFI || lv_tps_class(lv_f[i]) >= 0) continue;
        char row[60]; lv_tpsfg_fmt_row(row, sizeof row, lv_f[i], "WIFIbot");
        push(2, "%s", row);
    }

    if (nb) push(1, "GIBSON> SCAN BLUETOOTH [ .. ] SCAN BLUETOOTH %d LIVE", nb);
    else    push(3, "GIBSON> SCAN BLUETOOTH [ -- ] NO BLUETOOTH ON GRID");
    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind != LV_K_BLE || lv_tps_class(lv_f[i]) >= 0) continue;
        char row[60]; lv_tpsfg_fmt_row(row, sizeof row, lv_f[i], "BLEbot");
        push(2, "%s", row);
    }

    for (int i = 0; i < LV_NHUNT; ++i) {
        const int h = LV_TPS_ORD[i];
        const int n = lv_tps_count_class(h, -1);
        char up[16]; snprintf(up, sizeof up, "%s", LV_HUNT_NAME[h]); lv_upcase(up);
        if (n > 0) push(1, "GIBSON> SCAN %-9s [ .. ] SCAN %s %d LIVE", up, up, n);
        else       push(3, "GIBSON> SCAN %-9s [ -- ] NO %s ON GRID", up, up);
        for (int k = 0; k < lv_nf; ++k) if (lv_hunt_match(h, lv_f[k])) {
            char row[60]; lv_tpsfg_fmt_row(row, sizeof row, lv_f[k], LV_HUNT_BOT[h]);
            push(2, "%s", row);
        }
    }
    push(0, "GIBSON>");
}

static inline void b_char35(LvBand &B, int x, int y, char ch, uint16_t c)
{
    int uc = (uint8_t)ch; if (uc < 0x20 || uc > 0x7e) uc = '?';
    if (uc == ' ' || y >= B.y0 + B.h || y + 5 <= B.y0) return;
    const uint16_t g = LV_F35[uc - 0x20];
    for (int k = 0; k < 15; ++k) if (g >> (14 - k) & 1) b_pix(B, x + k % 3, y + k / 3, c);
}

/* F: Matrix 1999 TRACE program — cycling digit columns snap & lock character-by-character */
static void lv_tps_f_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* pure #000000 CRT black */
    const int rel = (int)(lv_now - lv_tps_t0);
    const bool done = (rel >= 15200);
    LvTpsFG fg;
    lv_tpsfg_build(fg, true, done);

    const int cyc_tick = rel > 0 ? rel / 90 : 0;   /* rapid slot-machine digit spin */
    for (int r = 0; r < fg.n && r < LV_TPSF_ROWS; ++r) {
        const char *s = fg.line[r];
        const int L = (int)strlen(s);
        const int y = LV_TPSF_Y + r * LV_TPSF_ROW;
        /* Header 0..3 locks first (0..900ms); Wi-Fi section rows 4..10 lock after 1.5s;
         * BLE + hunt sections (11+) hold spinning digits until BLE arrives at 6.2s, then lock 6.5..14.8s. */
        int r_base;
        if (r <= 3) r_base = 120 + r * 200;
        else if (r <= 10) r_base = 1600 + (r - 4) * 320;
        else r_base = 6500 + (r - 11) * 290;

        for (int c = 0; c < L && c < LV_TPSF_COLS; ++c) {
            if (s[c] == ' ') continue;
            const int x = LV_TPSF_X + c * LV_TPSF_CW;
            /* Digits / hex / values lock slightly staggered like the 10-digit trace wheels */
            const int t_lock = r_base + c * 18 + ((r * 5 + c * 3) % 4) * 35;
            const int dt = rel - t_lock;
            if (dt < 0) {
                /* Scrambling digits ('0'..'9') cycling continuously before lock */
                if (rel < r_base - 4800 && r > 10) {
                    /* Still show ambient cycling trace digits in all active trace columns */
                }
                const uint32_t h = (uint32_t)(cyc_tick * 131u + r * 37u + c * 17u);
                const char dig = (char)('0' + (h % 10u));
                const uint16_t col = ((cyc_tick + r + c) % 5 == 0) ? LV_TPSC_HOT :
                                     ((cyc_tick + c) % 2 == 0) ? LV_TPSC_MID : LV_TPSC_T1;
                b_char35(B, x, y, dig, col);
            } else if (dt < 180) {
                b_char35(B, x, y, s[c], LV_TPSC_LEAD);   /* bright lock snap */
            } else if (dt < 420) {
                b_char35(B, x, y, s[c], LV_TPSC_TAG);
            } else {
                const uint16_t col = (fg.kind[r] == 0 || fg.kind[r] == 1) ? LV_TPSC_TAG :
                                     (fg.kind[r] == 3) ? LV_TPSC_MID : LV_TPSC_BODY;
                b_char35(B, x, y, s[c], col);
            }
        }
    }
}

/* G: Matrix 1999 "Wake up, Neo..." — black CRT, green text typed at blinking block cursor, deliberate pauses */
static void lv_tps_g_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* pure #000000 CRT black */
    const int rel = (int)(lv_now - lv_tps_t0);
    LvTpsFG fg;
    lv_tpsfg_build(fg, false, false);

    /* Compute per-line start/end times with deliberate pauses after commands/headers */
    int t_cur = 500;   /* initial 500 ms cursor blink on empty black screen */
    int cur_x = LV_TPSF_X, cur_y = LV_TPSF_Y;
    bool typing_active = false;

    for (int r = 0; r < fg.n && r < LV_TPSF_ROWS; ++r) {
        const char *s = fg.line[r];
        const int L = (int)strlen(s);
        const int y = LV_TPSF_Y + r * LV_TPSF_ROW;
        /* Slower operator pace on commands (65ms/char), brisker on table data (22ms/char) so all 38 rows fit cleanly */
        const int ms_per = (r == 0 || fg.kind[r] != 2) ? 32 : 16;
        const int pause_after = (r == 0) ? 700 : (r == 3) ? 450 : (fg.kind[r] == 1 || fg.kind[r] == 3) ? 320 : 80;

        if (rel < t_cur) break;
        const int line_dt = rel - t_cur;
        int chars_shown = 0;
        int acc = 0;
        for (int c = 0; c < L && c < LV_TPSF_COLS; ++c) {
            /* Subtle human cadence jitter */
            const int step = ms_per + ((r * 7 + c * 11) % 3) * (ms_per / 3);
            if (line_dt >= acc) chars_shown = c + 1;
            acc += step;
        }
        if (line_dt < acc) typing_active = true;

        for (int c = 0; c < chars_shown && c < L && c < LV_TPSF_COLS; ++c) {
            const int x = LV_TPSF_X + c * LV_TPSF_CW;
            const bool fresh = (c == chars_shown - 1) && (line_dt < acc);
            const uint16_t col = fresh ? LV_TPSC_LEAD :
                                 (fg.kind[r] == 0 || fg.kind[r] == 1) ? LV_TPSC_TAG :
                                 (fg.kind[r] == 3) ? LV_TPSC_MID : LV_TPSC_BODY;
            b_char35(B, x, y, s[c], col);
        }
        cur_x = LV_TPSF_X + chars_shown * LV_TPSF_CW;
        if (cur_x > LV_TPSF_X + (LV_TPSF_COLS - 1) * LV_TPSF_CW)
            cur_x = LV_TPSF_X + (LV_TPSF_COLS - 1) * LV_TPSF_CW;
        cur_y = y;

        t_cur += acc + pause_after;
        if (rel < t_cur) break;
    }

    /* Blinking pale block cursor (#B2FFFE, solid while actively typing, blinking when paused) */
    if (typing_active || ((lv_now / 360) & 1))
        b_fill(B, cur_x, cur_y - 1, 4, 7, LV_TPS_CUR);
}

/* ---- F2 (Trace 5x7 mixed-case) & G2 (Wake up Neo 5x7 mixed-case) ----
 * Solves 3x5 size & case loss: uses 5x7 LV_GLCD mixed-case ("WIFIbot", "DRONEbot"),
 * dedupes TELLO to its specific hunt class (DRONEbot), merges status headers to 2 lines
 * ([ .. ] SCAN WIFI 9 LIVE  BLE 11 LIVE + [ -- ] NO DEAUTH ON GRID), and fits all 20
 * deduped devices across all 10 classes + WIFI/BLE on ONE 240x320 screen (27 rows at
 * 11 px pitch, 38 cols at 6 px pitch, no scroll).
 * Overflow rule: <=20 dev -> 5x7 11px pitch; 21..24 -> 5x7 10px pitch; 25..31 -> auto-switch
 * to 3x5 LV_F35 8px pitch; >31 -> strongest 31 devices (by RSSI) + "+K more" row. */
/* v1.2.23: honest data tag. Rows come from lv_f[] (the real scan list). The host sim feeds it a canned set (SAMPLE); the CYD fills it from the live WiFi/BLE scan (LIVE).
 * Overridable so a host sim can prove the device LIVE path with -DLV_TPS_DATA_TAG=\"LIVE\". */
#ifndef LV_TPS_DATA_TAG
#if defined(BOTCORPS_CYD) && !defined(LV_HOST)
#define LV_TPS_DATA_TAG "LIVE"
#else
#define LV_TPS_DATA_TAG "SAMPLE"
#endif
#endif
#define LV_TPS2_X     6
#define LV_TPS2_CW    6
#define LV_TPS2_COLS 38
#define LV_TPS2_MAXR 40
/* v1.2.23: G2 chrome. Stripe Slot back is the uniform sub-screen back (LV_R_BANNER_BACK).
 * Typist starts at y=25 when it still fits so the slot does not cover the first line.
 * v1.2.28: the old live typed TERM (LV_SC_TERM) and the small "term" pill that opened it from the bottom-right
 * corner are removed; that corner is plain typist background and a tap there does nothing. */

struct LvTps2Model {
    char line[LV_TPS2_MAXR][60];
    uint8_t kind[LV_TPS2_MAXR];   /* 0=cmd/hdr, 1=live-status, 2=device, 3=no-grid, 4=overflow */
    uint8_t grp[LV_TPS2_MAXR];    /* group break index for G2 pauses */
    int n;
    int y0, row_h;
    bool dense35;                 /* true only if overflow >24 devices triggers 3x5 fallback */
};

/* Primary class index per find: check specific hunt classes first (DRONE before HACK so
 * TELLO-5A21B3 resolves cleanly once to DRONEbot instead of duplicating under HACKbot). */
static int lv_tps2_primary_hunt(const LvFind &f)
{
    static const int PRI[LV_NHUNT] = {
        LV_H_AIRTAG, LV_H_KEYFOB, LV_H_DEAUTH, LV_H_META, LV_H_SKIMMER,
        LV_H_FLOCK, LV_H_FLIPPER, LV_H_DRONE, LV_H_SAMSUNG, LV_H_HACK
    };
    for (int i = 0; i < LV_NHUNT; ++i) {
        if (lv_hunt_match(PRI[i], f)) return PRI[i];
    }
    return -1;
}

static void lv_tps2_fmt_row(char *out, size_t osz, const LvFind &f, const char *cls, bool dense35)
{
    const int nw = dense35 ? 22 : 16;
    char nm[26]; lv_label(f, nm, sizeof nm);
    if ((int)strlen(nm) > nw) { nm[nw - 3] = '.'; nm[nw - 2] = '.'; nm[nw - 1] = '.'; nm[nw] = 0; }
    char rssi[8], ch[8];
    snprintf(rssi, sizeof rssi, "%d", (int)f.rssi);
#if LV_CYD22_G2
    snprintf(ch, sizeof ch, "%d", (int)f.ch);   /* CYD-22: every row shows, even when CH is 0 (was blanked for BLE / ch==0) */
#else
    if (f.kind == LV_K_WIFI && f.ch) snprintf(ch, sizeof ch, "%d", (int)f.ch); else ch[0] = 0;
#endif
    if (dense35) snprintf(out, osz, "%-22s %-10s %4s %3s", nm, cls, rssi, ch);
    else         snprintf(out, osz, "%-16s %-10s %4s %3s", nm, cls, rssi, ch);
}

static void lv_tps2_build(LvTps2Model &m, bool is_trace, bool trace_done)
{
    struct Item { int idx; int cls; uint8_t rank; };
    Item items[LV_MAXF];
    int n_dev = 0;
    int nw = 0, nb = 0;

    static const int ORD2[LV_NHUNT] = {
        LV_H_AIRTAG, LV_H_KEYFOB, LV_H_META, LV_H_HACK, LV_H_SKIMMER,
        LV_H_FLOCK, LV_H_FLIPPER, LV_H_DRONE, LV_H_SAMSUNG, LV_H_DEAUTH
    };

    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb;
        const int ph = lv_tps2_primary_hunt(lv_f[i]);
        uint8_t rk = 10;
        if (ph >= 0) {
            for (int j = 0; j < LV_NHUNT; ++j) if (ORD2[j] == ph) { rk = (uint8_t)j; break; }
        } else {
            rk = (lv_f[i].kind == LV_K_WIFI) ? 10 : 11;
        }
        items[n_dev++] = { i, ph, rk };
    }

    /* Overflow tiering:
     * <= 20 devices -> 5x7 LV_GLCD, 11 px pitch (27 rows, generous breathing room)
     * 21..24 devices -> 5x7 LV_GLCD, 10 px pitch (up to 31 rows)
     * 25..31 devices -> auto-switch to 3x5 LV_F35, 8 px pitch (up to 38 rows)
     * > 31 devices   -> 3x5 LV_F35, strongest 31 by RSSI + "+K more" row */
    m.dense35 = (n_dev > 24);
    int cap = m.dense35 ? 31 : (n_dev <= 20 ? 20 : 24);
    int extra = 0;
    if (n_dev > cap) {
        /* Sort by strongest RSSI descending so the +K more overflow keeps strongest signals */
        for (int a = 0; a < n_dev; ++a)
            for (int b = a + 1; b < n_dev; ++b)
                if (lv_f[items[b].idx].rssi > lv_f[items[a].idx].rssi) {
                    Item tmp = items[a]; items[a] = items[b]; items[b] = tmp;
                }
        extra = n_dev - (cap - 1);   /* reserve 1 row for "+K more" */
        n_dev = cap - 1;
    }
    /* Group visible devices cleanly by bot class order */
    for (int a = 0; a < n_dev; ++a)
        for (int b = a + 1; b < n_dev; ++b)
            if (items[b].rank < items[a].rank || (items[b].rank == items[a].rank && items[b].idx < items[a].idx)) {
                Item tmp = items[a]; items[a] = items[b]; items[b] = tmp;
            }

    m.y0 = m.dense35 ? 8 : (n_dev <= 20 ? 10 : 6);
    m.row_h = m.dense35 ? 8 : (n_dev <= 20 ? 11 : 10);
    m.n = 0;

    auto push = [&](uint8_t k, uint8_t g, const char *fmt, ...) {
        if (m.n >= LV_TPS2_MAXR) return;
        va_list ap; va_start(ap, fmt);
        vsnprintf(m.line[m.n], sizeof m.line[0], fmt, ap);
        va_end(ap);
        m.kind[m.n] = k; m.grp[m.n] = g;
        ++m.n;
    };

    if (is_trace)
        push(0, 0, "CALL OPT:RX gibson> trace:%s " LV_TPS_DATA_TAG, trace_done ? "done" : "run ");
    else
        push(0, 0, "gibson> scan all               " LV_TPS_DATA_TAG);
    push(0, 1, "core: scan lock zap purge restart");
    push(1, 2, "[ .. ] SCAN WIFI %d LIVE  BLE %d LIVE", nw, nb);
    push(3, 3, "[ -- ] NO DEAUTH ON GRID");
    if (m.dense35) {
        push(0, 3, "NAME                   CLASS      RSSI  CH");
        push(0, 3, "---------------------- ---------- ---- ---");
    } else {
        push(0, 3, "NAME             CLASS      RSSI  CH");
        push(0, 3, "---------------- ---------- ---- ---");
    }

    for (int i = 0; i < n_dev; ++i) {
        const LvFind &f = lv_f[items[i].idx];
        const char *cls = items[i].cls >= 0 ? LV_HUNT_BOT[items[i].cls]
                        : (f.kind == LV_K_WIFI ? "WIFIbot" : "BLEbot");
        char row[60];
        lv_tps2_fmt_row(row, sizeof row, f, cls, m.dense35);
        push(2, (uint8_t)(4 + items[i].rank), "%s", row);
    }
    if (extra > 0) push(4, 20, "+%d more (strongest %d shown)", extra, n_dev);
#if LV_CYD22_G2
    /* Device (LIVE) starts with lv_nf==0 until the scan started in lv_tps_enter returns.
     * Without a row here the typist stops at "gibson>" / an empty chart. Show a real status
     * line, and force a full push when finds later arrive so dirty-row blit cannot skip them. */
    if (n_dev == 0) {
        if (lv_job != LV_J_NONE) push(1, 4, "[ .. ] SCANNING...");
        else push(3, 4, "[ -- ] NO DEVICES ON GRID");
    }
    {
        static int seen = 0x7fffffff;
        const int key = (lv_nf << 16) ^ (lv_job << 8) ^ nw ^ (nb << 4) ^ n_dev;
        if (key != seen) { seen = key; lv_tps_full = 1; }
    }
#endif
    push(0, 21, "gibson>");
}


#if LV_CYD22_G2
/* CYD-22 script typist (Mobandy 9:20 PM ET): pure terminal text — compact BOTcorps
 * ASCII wordmark, Armbian-style dim-grey section headers, dim labels / bright values,
 * tight even 8 px pitch. G2 only; F2 and flag-off keep lv_tps2_build. Kinds:
 * 0 cmd, 1 scanning, 2 device, 3 empty, 4 overflow, 5 logo, 6 section, 7 kv,
 * 8 column header, 9 meta.
 * SIM_C22_VAR / LV_C22_VAR: 0 default stacked scan, 1=A spreadsheet, 2=B ruled
 * table, 3=C side stats, 4=D key=value ledger, 5=E dmesg boot log, 6=F tmux panes.
 * Comparison stills only. */
#ifndef LV_C22_VAR
#define LV_C22_VAR 6   /* v1.2.24: Var F (tmux panes) is the default G2 typist */
#endif
static int lv_c22_var(void)
{
    static int v = -1;
    if (v >= 0) return v;
    v = LV_C22_VAR;
#if defined(BOTCORPS_CYD_LIVESCAN) && !defined(BOTCORPS_CYD)
    if (const char *e = getenv("SIM_C22_VAR")) {
        if (e[0] == 'A' || e[0] == 'a' || e[0] == '1') v = 1;
        else if (e[0] == 'B' || e[0] == 'b' || e[0] == '2') v = 2;
        else if (e[0] == 'C' || e[0] == 'c' || e[0] == '3') v = 3;
        else if (e[0] == 'D' || e[0] == 'd' || e[0] == '4') v = 4;
        else if (e[0] == 'E' || e[0] == 'e' || e[0] == '5') v = 5;
        else if (e[0] == 'F' || e[0] == 'f' || e[0] == '6') v = 6;
    }
#endif
    return v;
}
static void lv_c22_script_build(LvTps2Model &m)
{
    struct Item { int idx; int cls; uint8_t rank; };
    Item items[LV_MAXF];
    int n_dev = 0;
    int nw = 0, nb = 0, nde = 0;

    static const int ORD2[LV_NHUNT] = {
        LV_H_AIRTAG, LV_H_KEYFOB, LV_H_META, LV_H_HACK, LV_H_SKIMMER,
        LV_H_FLOCK, LV_H_FLIPPER, LV_H_DRONE, LV_H_SAMSUNG, LV_H_DEAUTH
    };

    for (int i = 0; i < lv_nf; ++i) {
        if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb;
        if (lv_hunt_match(LV_H_DEAUTH, lv_f[i])) ++nde;
        const int ph = lv_tps2_primary_hunt(lv_f[i]);
        uint8_t rk = 10;
        if (ph >= 0) {
            for (int j = 0; j < LV_NHUNT; ++j) if (ORD2[j] == ph) { rk = (uint8_t)j; break; }
        } else {
            rk = (lv_f[i].kind == LV_K_WIFI) ? 10 : 11;
        }
        items[n_dev++] = { i, ph, rk };
    }

    /* Always 5x7, 8 px pitch, y0=4 (no back button). Cap 22 rows + "+K more". */
    m.dense35 = false;
    m.y0 = 4;
    m.row_h = 8;
    int extra = 0;
    if (n_dev > 22) {
        for (int a = 0; a < n_dev; ++a)
            for (int b = a + 1; b < n_dev; ++b)
                if (lv_f[items[b].idx].rssi > lv_f[items[a].idx].rssi) {
                    Item tmp = items[a]; items[a] = items[b]; items[b] = tmp;
                }
        extra = n_dev - 21;
        n_dev = 21;
    }
    for (int a = 0; a < n_dev; ++a)
        for (int b = a + 1; b < n_dev; ++b)
            if (items[b].rank < items[a].rank || (items[b].rank == items[a].rank && items[b].idx < items[a].idx)) {
                Item tmp = items[a]; items[a] = items[b]; items[b] = tmp;
            }

    m.n = 0;
    auto push = [&](uint8_t k, uint8_t g, const char *fmt, ...) {
        if (m.n >= LV_TPS2_MAXR) return;
        va_list ap; va_start(ap, fmt);
        vsnprintf(m.line[m.n], sizeof m.line[0], fmt, ap);
        va_end(ap);
        m.kind[m.n] = k; m.grp[m.n] = g;
        ++m.n;
    };

    /* BOT letter gap tightened by 1 col (glyph shapes and "corps" unchanged). */
    static const char *const LOGO[6] = {
        " ____     ____    _______",
        "|  _ \\   / __ \\  |__   __|",
        "| |_) | | |  | |    | |",
        "|  _ <  | |  | |    | |",
        "| |_) | | |__| |    | |",
        "|____/   \\____/     |_|  corps"
    };
    const int var = lv_c22_var();

    /* ---- Var E: dmesg / boot log that settles into Gibson> ---- */
    if (var == 5) {
        push(10, 0, "0.00 cyd-livescan v1.2.33");
        push(10, 0, "0.04 radios up      wifi  ble");
        push(10, 0, "0.12 scan start");
        for (int i = 0; i < 6; ++i) push(5, 1, "%s", LOGO[i]);
        {
            const char *tag = LV_TPS_DATA_TAG;
            const int tagl = (int)strlen(tag);
            char meta[44];
            const int pad = LV_TPS2_COLS - 9 - tagl;
            snprintf(meta, sizeof meta, "  v1.2.33%*s%s", pad > 0 ? pad : 1, "", tag);
            push(9, 1, "%s", meta);
        }
        push(10, 2, "1.18 wifi         %3d live", nw);
        push(10, 2, "1.19 ble          %3d live", nb);
        push(10, 2, "1.20 deauth       %3d idle", nde);
        for (int i = 0; i < n_dev; ++i) {
            const LvFind &f = lv_f[items[i].idx];
            const char *cls = items[i].cls >= 0 ? LV_HUNT_BOT[items[i].cls]
                            : (f.kind == LV_K_WIFI ? "WIFIbot" : "BLEbot");
            char typ[12];
            const int cl = (int)strlen(cls);
            if (cl > 3 && !strcmp(cls + cl - 3, "bot")) {
                snprintf(typ, sizeof typ, "%s", cls);
                typ[cl - 3] = 0;
            } else {
                snprintf(typ, sizeof typ, "%s", cls);
            }
            char nm[26]; lv_label(f, nm, sizeof nm);
            if ((int)strlen(nm) > 16) { nm[13] = '.'; nm[14] = '.'; nm[15] = '.'; nm[16] = 0; }
            char stamp[8];
            snprintf(stamp, sizeof stamp, "%d.%02d", 1, 21 + i);
            push(2, 3, "%-4s %-16s %-7s %4d %3d",
                 stamp, nm, typ, (int)f.rssi, (int)f.ch);
        }
        if (extra > 0) push(4, 3, "1.99 +%d more", extra);
        if (n_dev == 0) {
            if (lv_job != LV_J_NONE) push(1, 3, "1.21 SCANNING...");
            else push(3, 3, "1.21 no devices on grid");
        } else {
            push(10, 4, "1.%02d %d found", 21 + n_dev, n_dev + extra);
        }
        {
            static int seen = 0x7fffffff;
            const int key = (lv_nf << 16) ^ (lv_job << 8) ^ nw ^ (nb << 4) ^ n_dev;
            if (key != seen) { seen = key; lv_tps_full = 1; }
        }
        push(0, 6, "Gibson>");
        return;
    }

    /* ---- Var F: tmux window bar + scan / devices panes ---- */
    if (var == 6) {
        {
            const char *tag = LV_TPS_DATA_TAG;
            char bar[44];
            snprintf(bar, sizeof bar, " 0:motd  1:scan  2:devs*");
            int L = (int)strlen(bar);
            const int tagl = (int)strlen(tag);
            while (L < LV_TPS2_COLS - tagl && L < (int)sizeof(bar) - 1) bar[L++] = ' ';
            bar[L] = 0;
            snprintf(bar + L, sizeof(bar) - L, "%s", tag);
            push(11, 0, "%s", bar);
        }
        for (int i = 0; i < 6; ++i) push(5, 1, "%s", LOGO[i]);
        push(9, 1, "  v1.2.33");
        {
            char rule[44];
            snprintf(rule, sizeof rule, "-- scan ");
            int L = (int)strlen(rule);
            while (L < LV_TPS2_COLS && L < (int)sizeof(rule) - 1) rule[L++] = '-';
            rule[L] = 0;
            push(8, 2, "%s", rule);
        }
        push(7, 2, "  wifi  %3d    ble  %3d    deauth  %3d", nw, nb, nde);
        {
            char rule[44], tail[12];
            snprintf(tail, sizeof tail, " %d -", n_dev + extra);
            snprintf(rule, sizeof rule, "-- devices ");
            int L = (int)strlen(rule);
            const int tl = (int)strlen(tail);
            while (L < LV_TPS2_COLS - tl && L < (int)sizeof(rule) - 1) rule[L++] = '-';
            rule[L] = 0;
            snprintf(rule + L, sizeof(rule) - L, "%s", tail);
            push(7, 2, "%s", rule);
        }
        push(8, 4, "  name             class      rssi  ch");
        for (int i = 0; i < n_dev; ++i) {
            const LvFind &f = lv_f[items[i].idx];
            const char *cls = items[i].cls >= 0 ? LV_HUNT_BOT[items[i].cls]
                            : (f.kind == LV_K_WIFI ? "WIFIbot" : "BLEbot");
            char row[60];
            lv_tps2_fmt_row(row, sizeof row, f, cls, false);
            push(2, 5, "  %s", row);
        }
        if (extra > 0) push(4, 5, "  +%d more", extra);
        if (n_dev == 0) {
            /* v1.2.28 (Mobandy 12:55 PM "SCANNING blinks drawn over another text"): with the radio failing, this row swapped
             * "SCANNING..." and "no devices on grid" every ~2 s (G2 restarts the scan 2 s after each failure), two different
             * labels on the same row. Now there is one label at a time: SCANNING... blinks on its own (500 ms, the row is
             * cleared by the band fill and re-pushed by the dirty-row blit), a failed scan is one steady line until the retry. */
            if (lv_job != LV_J_NONE) push(1, 5, "%s", ((lv_now / 500) & 1) ? "" : "  SCANNING...");
            else if (lv_scan_failed) push(3, 5, "  radio scan failed, retrying");
            else push(3, 5, "  no devices on grid");
        }
        {
            static int seen = 0x7fffffff;
            const int key = (lv_nf << 16) ^ (lv_job << 8) ^ nw ^ (nb << 4) ^ n_dev;
            if (key != seen) { seen = key; lv_tps_full = 1; }
        }
        push(0, 6, "Gibson>");
        return;
    }

    for (int i = 0; i < 6; ++i) {
        char buf[44];
        snprintf(buf, sizeof buf, "%s", LOGO[i]);
        if (var == 3 && i >= 2 && i <= 4) {   /* Var C: counts hang to the right of the T stem, under the cap */
            int L = (int)strlen(buf);
            while (L < 27 && L < (int)sizeof(buf) - 1) buf[L++] = ' ';
            buf[L] = 0;
            static const char *const lab[3] = { "wifi", "ble", "deauth" };
            const int val[3] = { nw, nb, nde };
            snprintf(buf + 27, sizeof(buf) - 27, "%2d %s", val[i - 2], lab[i - 2]);
        }
        push(5, 0, "%s", buf);
    }

    {
        const char *tag = LV_TPS_DATA_TAG;
        const int tagl = (int)strlen(tag);
        char meta[44];
        const int pad = LV_TPS2_COLS - 9 - tagl;  /* "  v1.2.33" is 9 */
        snprintf(meta, sizeof meta, "  v1.2.33%*s%s", pad > 0 ? pad : 1, "", tag);
        push(9, 0, "%s", meta);
    }

    push(6, 1, "");
    if (var == 1) {
        /* A: one-row spreadsheet, types as columns */
        push(6, 2, "scan");
        push(8, 2, "  %7s %7s %8s", "wifi", "ble", "deauth");
        push(7, 2, "  %7d %7d %8d", nw, nb, nde);
        push(6, 3, "");
    } else if (var == 2) {
        /* B: ruled typist table, one row per type */
        push(6, 2, "scan");
        push(8, 2, "  %-8s  %3s", "typ", "n");
        push(8, 2, "  %-8s  %3s", "--------", "--");
        push(7, 2, "  %-8s  %3d", "wifi", nw);
        push(7, 2, "  %-8s  %3d", "ble", nb);
        push(7, 2, "  %-8s  %3d", "deauth", nde);
        push(6, 3, "");
    } else if (var == 3) {
        /* C: no extra scan block — counts already sit beside the logo */
    } else if (var == 4) {
        /* D: compact key=value ledger on one line */
        push(6, 2, "scan");
        push(7, 2, "  wifi=%d  ble=%d  deauth=%d  tot=%d", nw, nb, nde, nw + nb);
        push(6, 3, "");
    } else {
        /* default: stacked dim-label / bright-value list */
        push(6, 2, "scan");
        push(7, 2, "  %-8s %3d", "wifi", nw);
        push(7, 2, "  %-8s %3d", "ble", nb);
        push(7, 2, "  %-8s %3d", "deauth", nde);
        push(6, 3, "");
    }
    push(6, 4, "devices");
    push(8, 4, "  name             class      rssi  ch");

    for (int i = 0; i < n_dev; ++i) {
        const LvFind &f = lv_f[items[i].idx];
        const char *cls = items[i].cls >= 0 ? LV_HUNT_BOT[items[i].cls]
                        : (f.kind == LV_K_WIFI ? "WIFIbot" : "BLEbot");
        char row[60];
        lv_tps2_fmt_row(row, sizeof row, f, cls, false);
        push(2, 5, "  %s", row);
    }
    if (extra > 0) push(4, 5, "  +%d more", extra);
    if (n_dev == 0) {
        if (lv_job != LV_J_NONE) push(1, 5, "  SCANNING...");
        else push(3, 5, "  no devices on grid");
    }
    {
        static int seen = 0x7fffffff;
        const int key = (lv_nf << 16) ^ (lv_job << 8) ^ nw ^ (nb << 4) ^ n_dev;
        if (key != seen) { seen = key; lv_tps_full = 1; }
    }
    push(0, 6, "Gibson>");
}
#endif

/* CRT scanline + subtle phosphor bloom for 5x7 LV_GLCD (only lights when pixel > 0; pitch-black bg) */
static inline uint16_t lv_tps2_scan_mod(uint16_t c, int y)
{
    return (y & 1) ? lv_dim(c, 7, 8) : c;
}

/* Theme-aware shade ramp for F2 & G2: reuses the firmware's live lv_theme, lv_multi_theme(),
 * lv_theme_at(lv_theme, x, y), lv_mix3(), and sec_legible() verbatim (lv_core.h / themes_spec_v2.h),
 * deriving the same 7-role brightness ramp used by the Matrix green palette (T1 21%, MID 60%,
 * BODY +1/8 white, TAG +2/5 white == LV_HDR, HOT 100%, LEAD +4/5 white, CUR +7/10 white). */
enum {
    LV_TPS2_R_NONE = -1,
    LV_TPS2_R_T1   = 0,
    LV_TPS2_R_MID  = 1,
    LV_TPS2_R_BODY = 2,
    LV_TPS2_R_TAG  = 3,
    LV_TPS2_R_HOT  = 4,
    LV_TPS2_R_LEAD = 5,
    LV_TPS2_R_CUR  = 6,
#if LV_CYD22_G2
    LV_TPS2_R_SEC  = 7,  /* dim grey section/label (Armbian-style, not theme-tinted) */
#endif
};

static inline uint32_t lv_tps2_legible(uint32_t c)
{
#if LV_CB
    return sec_legible(c);
#else
    return c;
#endif
}

static inline uint16_t lv_tps2_role_px(int role, uint32_t T)
{
#if LV_CYD22_G2
    if (role == LV_TPS2_R_SEC) return lv_hex(0x8c8c8c);
#endif
    if (role == LV_TPS2_R_T1) return lv_hex(lv_mix3(T, 0x000000, 79, 100));
    const uint32_t Tl = lv_tps2_legible(T);
    switch (role) {
    /* v1.2.23 (Mobandy 9:27 AM ET): G2 no longer dims the backlight, so the dimmest
     * text lines (MID = no-grid / "[ -- ] NO … ON GRID") must stay readable at the
     * user's normal brightness. Floor raised from 60% of the (legible) theme accent
     * (mix 40/100 to black) to 80% (mix 20/100 to black). Still follows the live
     * theme accent, still below BODY/TAG/HOT. */
    case LV_TPS2_R_MID:  return lv_hex(lv_mix3(Tl, 0x000000, 20, 100));
    case LV_TPS2_R_BODY: return lv_hex(lv_mix3(Tl, 0xffffff, 1, 8));
    case LV_TPS2_R_TAG:  return lv_hex(lv_mix3(Tl, 0xffffff, 2, 5));
    case LV_TPS2_R_HOT:  return lv_hex(Tl);
    case LV_TPS2_R_LEAD: return lv_hex(lv_mix3(Tl, 0xffffff, 4, 5));
    case LV_TPS2_R_CUR:  return lv_hex(lv_mix3(Tl, 0xffffff, 7, 10));
    default:             return lv_hex(Tl);
    }
}

struct LvTps2Pal {
    bool multi;
#if LV_CYD22_G2
    uint16_t pal[8];
#else
    uint16_t pal[7];
#endif
};

static void lv_tps2_init_pal(LvTps2Pal &P)
{
    P.multi = lv_multi_theme(lv_theme);
    if (!P.multi) {
        const uint32_t T = lv_theme_at(lv_theme, 0, 0);
#if LV_CYD22_G2
        for (int r = 0; r < 8; ++r) P.pal[r] = lv_tps2_role_px(r, T);
#else
        for (int r = 0; r < 7; ++r) P.pal[r] = lv_tps2_role_px(r, T);
#endif
    }
}

static inline uint16_t lv_tps2_shade_at(const LvTps2Pal &P, int role, int x, int y)
{
#if LV_CYD22_G2
    if (role == LV_TPS2_R_SEC) return lv_hex(0x8c8c8c);
#endif
    return P.multi ? lv_tps2_role_px(role, lv_theme_at(lv_theme, x, y)) : P.pal[role];
}

static void lv_tps2_draw_char(LvBand &B, const LvTps2Pal &P, int x, int y, char ch, int fg_r, int g1_r, int g2_r, bool dense35)
{
    unsigned uc = (unsigned char)ch;
    if (uc <= 32 || uc > 126) return;
    if (dense35) {
        if (y >= B.y0 + B.h || y + 5 <= B.y0) return;
        const uint16_t g = LV_F35[uc - 0x20];
        for (int k = 0; k < 15; ++k) if (g >> (14 - k) & 1) {
            const int px = x + k % 3, py = y + k / 3;
            b_pix(B, px, py, lv_tps2_scan_mod(lv_tps2_shade_at(P, fg_r, px, py), y));
        }
        return;
    }
    const uint8_t *col5 = &LV_GLCD[(uc - 32) * 5];
    if (g2_r >= 0) {
        for (int c = 0; c < 5; ++c) {
            const uint8_t m = col5[c];
            for (int r = 0; r < 7; ++r) if (m & (1u << r)) {
                const int px = x + c, py = y + r;
                b_max_pix(B, px - 1, py - 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g2_r, px - 1, py - 1), py));
                b_max_pix(B, px + 1, py - 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g2_r, px + 1, py - 1), py));
                b_max_pix(B, px - 1, py + 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g2_r, px - 1, py + 1), py));
                b_max_pix(B, px + 1, py + 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g2_r, px + 1, py + 1), py));
            }
        }
    }
    if (g1_r >= 0) {
        for (int c = 0; c < 5; ++c) {
            const uint8_t m = col5[c];
            for (int r = 0; r < 7; ++r) if (m & (1u << r)) {
                const int px = x + c, py = y + r;
                b_max_pix(B, px - 1, py,     lv_tps2_scan_mod(lv_tps2_shade_at(P, g1_r, px - 1, py),     py));
                b_max_pix(B, px + 1, py,     lv_tps2_scan_mod(lv_tps2_shade_at(P, g1_r, px + 1, py),     py));
                b_max_pix(B, px,     py - 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g1_r, px,     py - 1), py - 1));
                b_max_pix(B, px,     py + 1, lv_tps2_scan_mod(lv_tps2_shade_at(P, g1_r, px,     py + 1), py + 1));
            }
        }
    }
    for (int c = 0; c < 5; ++c) {
        const uint8_t m = col5[c];
        for (int r = 0; r < 7; ++r) if (m & (1u << r)) {
            const int px = x + c, py = y + r;
            b_max_pix(B, px, py, lv_tps2_scan_mod(lv_tps2_shade_at(P, fg_r, px, py), py));
        }
    }
}

/* F2: Refined 5x7 Trace screen — vertical pulsing digit streams snap & lock per cell, themed by live lv_theme */
static void lv_tps_f2_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* pure #000000 CRT black */
    LvTps2Pal P;
    lv_tps2_init_pal(P);

    const int rel = (int)(lv_now - lv_tps_t0);
    const bool done = (rel >= 15600);
    LvTps2Model m;
    lv_tps2_build(m, true, done);

    const int cw = m.dense35 ? 4 : LV_TPS2_CW;
    const int maxc = m.dense35 ? 56 : LV_TPS2_COLS;
    const int cyc_tick = rel > 0 ? rel / 90 : 0;

    for (int r = 0; r < m.n; ++r) {
        const char *s = m.line[r];
        const int L = (int)strlen(s);
        const int y = m.y0 + r * m.row_h;
        int r_base;
        if (r <= 1) r_base = 160 + r * 260;
        else if (r <= 5) r_base = 1500 + (r - 2) * 300;
        else r_base = 6500 + (r - 6) * 410;   /* BLE arrives at 6.2s; locks rows 6..26 smoothly to ~15s */

        for (int c = 0; c < L && c < maxc; ++c) {
            if (s[c] == ' ') continue;
            const int x = LV_TPS2_X + c * cw;
            const int t_lock = r_base + c * 22 + ((r * 5 + c * 3) % 4) * 45;
            const int dt = rel - t_lock;
            if (dt < 0) {
                /* Racing vertical pulse of digits ('0'..'9') with bright leading pulse wave */
                const uint32_t h = (uint32_t)(cyc_tick * 131u + r * 37u + c * 17u);
                const char dig = (char)('0' + (h % 10u));
                const int wave = (cyc_tick + r + ((c * 3) % 7)) % 7;
                const int fg_r = (wave == 0) ? LV_TPS2_R_HOT : (wave <= 2) ? LV_TPS2_R_MID : LV_TPS2_R_T1;
                const int g1_r = (wave == 0) ? LV_TPS2_R_T1 : LV_TPS2_R_NONE;
                lv_tps2_draw_char(B, P, x, y, dig, fg_r, g1_r, LV_TPS2_R_NONE, m.dense35);
            } else if (dt < 240) {
                /* Slot-machine snap flare (bright accent-white + mid/dim bloom) */
                lv_tps2_draw_char(B, P, x, y, s[c], LV_TPS2_R_LEAD, LV_TPS2_R_MID, LV_TPS2_R_T1, m.dense35);
            } else if (dt < 520) {
                lv_tps2_draw_char(B, P, x, y, s[c], LV_TPS2_R_TAG, LV_TPS2_R_T1, LV_TPS2_R_NONE, m.dense35);
            } else {
                const int fg_r = (m.kind[r] == 0 || m.kind[r] == 1) ? LV_TPS2_R_TAG :
                                 (m.kind[r] == 3) ? LV_TPS2_R_MID :
                                 (m.kind[r] == 4) ? LV_TPS2_R_HOT : LV_TPS2_R_BODY;
                lv_tps2_draw_char(B, P, x, y, s[c], fg_r, LV_TPS2_R_T1, LV_TPS2_R_NONE, m.dense35);
            }
        }
    }
}

/* G2: Refined 5x7 "Wake up, Neo..." terminal — blinking block cursor, real pauses, CRT bloom, live lv_theme */
static void lv_tps_g2_scene(LvBand &B, void *)
{
    b_fill(B, B.x0, B.y0, B.w, B.h, LV_TPSC_BG);   /* pure #000000 CRT black */
    LvTps2Pal P;
    lv_tps2_init_pal(P);

    const int rel = (int)(lv_now - lv_tps_t0);
    LvTps2Model m;
#if LV_CYD22_G2
    lv_c22_script_build(m);
#else
    lv_tps2_build(m, false, false);
#endif

    const int cw = m.dense35 ? 4 : LV_TPS2_CW;
    const int maxc = m.dense35 ? 56 : LV_TPS2_COLS;
    /* Reserve the uniform banner-back row (y=1..23) when the typist still fits below it. */
    const int cursor_h = m.dense35 ? 7 : 8;
    const int last_h = (m.n ? (m.n - 1) * m.row_h : 0) + cursor_h;
#if LV_CYD22_G2
    const int y0 = m.y0;   /* script starts at the top; the Stripe Slot is gone */
#else
    const int y0 = (m.y0 < 25 && 25 + last_h <= 319) ? 25 : m.y0;
#endif

#if LV_CYD22_G2
    int t_cur = 180;   /* short beat, then even typist */
#else
    int t_cur = 700;   /* ominous initial pause on empty black with pulsing cursor */
#endif
    int cur_x = LV_TPS2_X, cur_y = y0;
    bool typing_active = false;

    for (int r = 0; r < m.n; ++r) {
        const char *s = m.line[r];
        const int L = (int)strlen(s);
        const int y = y0 + r * m.row_h;
#if LV_CYD22_G2
        const int k = m.kind[r];
        const int var = lv_c22_var();
        const bool grp_end = (r + 1 < m.n && m.grp[r + 1] != m.grp[r]);
        int ms_per, pause_after;
        if (var == 5) {
            /* boot log: quick header, short pause after the banner, then a find burst */
            ms_per = (k == 5) ? 10 : (k == 2 || k == 10) ? 8 : (k == 0) ? 18 : 12;
            pause_after = (k == 5 && grp_end) ? 160 : (k == 10 && r < 3) ? 50
                        : (k == 0) ? 80 : grp_end ? 70 : 16;
        } else if (var == 6) {
            ms_per = (k == 8 || k == 11) ? 6 : (k == 5) ? 10 : (k == 2) ? 12 : 14;
            pause_after = (k == 11) ? 80 : (k == 5 && grp_end) ? 120
                        : (k == 8) ? 40 : grp_end ? 70 : 32;
        } else {
            ms_per = (k == 5) ? 10 : (k == 2) ? 12 : (k == 0) ? 18 : 14;
            pause_after = (k == 5 && grp_end) ? 140 : (k == 6) ? 70 : grp_end ? 90 : 32;
        }
#else
        const int ms_per = (r == 0) ? 55 : (m.kind[r] != 2) ? 34 : 20;
        const bool grp_end = (r + 1 < m.n && m.grp[r + 1] != m.grp[r]);
        const int pause_after = (r == 0) ? 850 : (r == 1) ? 450 : (m.kind[r] == 1 || m.kind[r] == 3) ? 420 : grp_end ? 220 : 70;
#endif

        if (rel < t_cur) break;
        const int line_dt = rel - t_cur;
        int chars_shown = 0, acc = 0;
        for (int c = 0; c < L && c < maxc; ++c) {
            const int step = ms_per + ((r * 7 + c * 11) % 3) * (ms_per / 3);
            if (line_dt >= acc) chars_shown = c + 1;
            acc += step;
        }
        if (line_dt < acc) typing_active = true;

        for (int c = 0; c < chars_shown && c < L && c < maxc; ++c) {
            const int x = LV_TPS2_X + c * cw;
            const bool fresh = (c == chars_shown - 1) && (line_dt < acc);
#if LV_CYD22_G2
            int fg_r = LV_TPS2_R_BODY;
            if (fresh) {
                fg_r = LV_TPS2_R_LEAD;
            } else {
                const int k = m.kind[r];
                if (k == 5) {
                    const int Ll = (int)strlen(s);
                    if (Ll >= 5 && c >= Ll - 5 && !strncmp(s + Ll - 5, "corps", 5))
                        fg_r = LV_TPS2_R_TAG;
                    else if (lv_c22_var() == 3 && c >= 27) {
                        const unsigned char ch = (unsigned char)s[c];
                        const bool num = (ch >= '0' && ch <= '9') ||
                            (ch == '-' && c + 1 < Ll && s[c + 1] >= '0' && s[c + 1] <= '9');
                        fg_r = num ? LV_TPS2_R_HOT : LV_TPS2_R_SEC;
                    } else {
                        fg_r = LV_TPS2_R_HOT;
                    }
                } else if (k == 6 || k == 8) {
                    fg_r = LV_TPS2_R_SEC;
                } else if (k == 7) {
                    const unsigned char ch = (unsigned char)s[c];
                    const bool num = (ch >= '0' && ch <= '9') ||
                        (ch == '-' && c + 1 < L && s[c + 1] >= '0' && s[c + 1] <= '9');
                    fg_r = num ? LV_TPS2_R_HOT : LV_TPS2_R_SEC;
                } else if (k == 9) {
                    const int tagl = (int)strlen(LV_TPS_DATA_TAG);
                    const int Ll = (int)strlen(s);
                    if (c >= Ll - tagl) fg_r = (s[Ll - tagl] == 'L') ? LV_TPS2_R_HOT : LV_TPS2_R_TAG;
                    else fg_r = LV_TPS2_R_SEC;
                } else if (k == 2) {
                    if (lv_c22_var() == 5) {
                        /* "1.21 name             TYPE     rssi  ch" */
                        if (c <= 3) fg_r = LV_TPS2_R_SEC;
                        else if (c >= 30) fg_r = LV_TPS2_R_HOT;
                        else if (c >= 22) fg_r = LV_TPS2_R_TAG;
                        else fg_r = LV_TPS2_R_BODY;
                    } else {
                        if (c >= 30) fg_r = LV_TPS2_R_HOT;
                        else if (c >= 19) fg_r = LV_TPS2_R_TAG;
                        else fg_r = LV_TPS2_R_BODY;
                    }
                } else if (k == 10) {
                    if (c <= 3) fg_r = LV_TPS2_R_SEC;
                    else {
                        const unsigned char ch = (unsigned char)s[c];
                        const bool num = (ch >= '0' && ch <= '9') ||
                            (ch == '-' && c + 1 < L && s[c + 1] >= '0' && s[c + 1] <= '9');
                        fg_r = num ? LV_TPS2_R_HOT : LV_TPS2_R_SEC;
                    }
                } else if (k == 11) {
                    /* tmux bar: active "2:devs*" and LIVE/SAMPLE on the right */
                    const int Ll = (int)strlen(s);
                    const int tagl = (int)strlen(LV_TPS_DATA_TAG);
                    if (c >= 17 && c <= 23) fg_r = LV_TPS2_R_HOT;
                    else if (c >= Ll - tagl) fg_r = (s[Ll - tagl] == 'L') ? LV_TPS2_R_HOT : LV_TPS2_R_TAG;
                    else fg_r = LV_TPS2_R_SEC;
                } else if (k == 0 || k == 1) {
                    fg_r = LV_TPS2_R_TAG;
                } else if (k == 3) {
                    fg_r = LV_TPS2_R_SEC;
                } else if (k == 4) {
                    fg_r = LV_TPS2_R_HOT;
                }
            }
            /* Crisp glyphs: no standing bloom; only the just-typed char flashes. */
            lv_tps2_draw_char(B, P, x, y, s[c], fg_r, fresh ? LV_TPS2_R_MID : LV_TPS2_R_NONE, LV_TPS2_R_NONE, m.dense35);
#else
            const int fg_r = fresh ? LV_TPS2_R_LEAD :
                             (m.kind[r] == 0 || m.kind[r] == 1) ? LV_TPS2_R_TAG :
                             (m.kind[r] == 3) ? LV_TPS2_R_MID :
                             (m.kind[r] == 4) ? LV_TPS2_R_HOT : LV_TPS2_R_BODY;
            lv_tps2_draw_char(B, P, x, y, s[c], fg_r, fresh ? LV_TPS2_R_MID : LV_TPS2_R_T1, LV_TPS2_R_NONE, m.dense35);
#endif
        }
        cur_x = LV_TPS2_X + chars_shown * cw;
        if (cur_x > LV_TPS2_X + (maxc - 1) * cw) cur_x = LV_TPS2_X + (maxc - 1) * cw;
        cur_y = y;

        t_cur += acc + pause_after;
        if (rel < t_cur) break;
    }

    /* Block cursor (~1.14:1 tall on 5x7 glyph) tinted by the active theme */
    if (typing_active || ((lv_now / 420) & 1)) {
        const int bw = m.dense35 ? 4 : 6, bh = m.dense35 ? 7 : 8;
        if (!P.multi) {
            b_fill(B, cur_x, cur_y, bw, bh, P.pal[LV_TPS2_R_CUR]);
        } else {
            for (int py = cur_y; py < cur_y + bh; ++py)
                for (int px = cur_x; px < cur_x + bw; ++px)
                    b_pix(B, px, py, lv_tps2_shade_at(P, LV_TPS2_R_CUR, px, py));
        }
    }

    /* Uniform Stripe Slot back (same control as every other sub-screen) in the top-left banner slot. */
    lv_banner_back_draw(B);

#if LV_CYD22_G2
    /* Comparison stills: label the scan-chart variation on-image, same typist face. */
#if defined(BOTCORPS_CYD_LIVESCAN) && !defined(BOTCORPS_CYD)
    /* Comparison stills only: never painted in the CYD bin. */
    if (getenv("SIM_C22_VAR") && lv_c22_var() >= 1 && lv_c22_var() <= 6) {
        static const char *const LAB[] = {
            0, "VAR A", "VAR B", "VAR C", "VAR D", "VAR E", "VAR F"
        };
        const char *lab = LAB[lv_c22_var()];
        for (int i = 0; lab[i]; ++i)
            lv_tps2_draw_char(B, P, 6 + i * 6, 310, lab[i], LV_TPS2_R_SEC, LV_TPS2_R_NONE, LV_TPS2_R_NONE, false);
    }
#endif
#endif
}

static void lv_tps_frame(void)
{
    /* first paint is a full push; later frames use dirty-row blit so only changed text rows hit the panel;
     * F2/G2 resolve live theme colors per pixel (including multi-color themes), so bypass lv_theme_ink sentinel pass */
#if LV_CYD22_G2
    /* Keep scanning while G2 is up (low-power typist is supposed to stay live). lv_auto
     * defaults to OFF, so without this the enter-time LV_J_ALL job was a one-shot. */
    if (lv_scr == LV_SC_TPSG2 && lv_job == LV_J_NONE && (int32_t)(lv_now - lv_auto_t) >= (lv_scan_failed ? 20000 : 2000))   /* v1.2.28: 20 s after a failed scan */
        lv_job_start(LV_J_ALL, -1);
    /* Late finds must choose the blit BEFORE the scene runs. The typist used to set
     * lv_tps_full inside the scene and lv_tps_frame then cleared it at the end of the
     * same call, so a full push never happened. The host sim missed this: it paints
     * with a canned SAMPLE lv_f[] already filled on the first (full) enter frame. */
    {
        static int seen = 0x7fffffff;
        int nw = 0, nb = 0;
        for (int i = 0; i < lv_nf; ++i) { if (lv_f[i].kind == LV_K_WIFI) ++nw; else ++nb; }
        const int key = (lv_nf << 16) ^ (lv_job << 8) ^ nw ^ (nb << 4);
        if (key != seen) { seen = key; lv_tps_full = 1; }
    }
#endif
    const bool f2g2 = (lv_scr == LV_SC_TPSF2 || lv_scr == LV_SC_TPSG2);
#if LV_TPS_G2_ONLY
    const lv_scene_fn sc = lv_tps_g2_scene;   /* v1.2.23: G2 only; every other variant is unreferenced and dropped by the linker */
#else
    const lv_scene_fn sc = (lv_scr == LV_SC_TPSF2) ? lv_tps_f2_scene
                        : (lv_scr == LV_SC_TPSG2) ? lv_tps_g2_scene
                        : (lv_scr == LV_SC_TPSF) ? lv_tps_f_scene
                        : (lv_scr == LV_SC_TPSG) ? lv_tps_g_scene
                        : (lv_scr == LV_SC_TPSE) ? lv_tps_e_scene
                        : (lv_scr == LV_SC_TPSC || lv_scr == LV_SC_TPSD) ? lv_tps_cd_wrap
                        : lv_tps_scene;
#endif
    const lv_blit_fn fn = f2g2 ? (lv_tps_full ? lv_blit_hw : lv_blit_dirty_hw)
                               : (lv_tps_full ? lv_blit    : lv_blit_dirty);
    lv_render(fn, (LvRect){0, 0, 239, 319}, sc, 0);
    lv_tps_full = 0;
}

static void lv_tps_dim(int on)
{
#if LV_CB
    if (on && !lv_tps_bri_on) {
        lv_tps_bri_saved = (int)lv_cb_set.bri;
        if (lv_tps_bri_saved < 10 || lv_tps_bri_saved > 100) lv_tps_bri_saved = 80;
        lv_cb_blset(LV_TPS_DIM_BRI);
        lv_tps_bri_on = 1;
    } else if (!on && lv_tps_bri_on) {
        lv_cb_blset(lv_tps_bri_saved);
        lv_tps_bri_on = 0;
    }
#else
    (void)on;
#endif
}

static void lv_tps_enter(void)
{
    lv_tps_t0 = lv_now;
    lv_tps_n = 0;
    lv_tps_emit = 0;
    lv_tps_phase = 0;
    lv_tps_full = 1;
    /* v1.2.23 (Mobandy 9:27 AM ET): G2 must keep the user's normal brightness.
     * Do not override the backlight to LV_TPS_DIM_BRI (20%). Other TPS variants,
     * if ever enabled, still dim. */
    if (lv_scr != LV_SC_TPSG2) lv_tps_dim(1);
    if (lv_job == LV_J_NONE) lv_job_start(LV_J_ALL, -1);   /* keep scanning while the typist runs */
}

static void lv_tps_leave(void)
{
    lv_tps_dim(0);
}

static const char *lv_tps_tap(int x, int y)
{
#if LV_TPS_G2_ONLY
    (void)x; (void)y;
    return "none";   /* CYD-22: Stripe Slot back is gone; exit is a ~1s long-press (lv_tps_g2_touch). v1.2.28: the TERM pill and its route are removed. */
#else
    (void)x; (void)y;
    return lv_back();   /* no chrome: any tap leaves */
#endif
}

#if LV_CYD22_G2
static const char *lv_back(void);   /* defined later in lv_core.h, same TU */
static bool lv_g2_hold_on = false;
static bool lv_g2_ate = false;
static uint32_t lv_g2_hold_t0 = 0;
static int lv_g2_hold_x = 0, lv_g2_hold_y = 0;
static bool lv_tps_g2_eat_tap(void)
{
    if (!lv_g2_ate) return false;
    lv_g2_ate = false;
    return true;
}
static void lv_tps_g2_touch(bool down, int x, int y)
{
    if (!down) { lv_g2_hold_on = false; return; }
    if (!lv_g2_hold_on) {
        lv_g2_hold_on = true;
        lv_g2_hold_t0 = lv_now;
        lv_g2_hold_x = x;
        lv_g2_hold_y = y;
        return;
    }
    if ((int)(lv_now - lv_g2_hold_t0) < LV_G2_HOLD_MS) return;
    lv_g2_hold_on = false;
    lv_g2_ate = true;   /* swallow the release tap so it cannot fire on the destination screen */
    const char *r = lv_back();   /* same target as the old Stripe Slot back (home, or Dojo if G2 was opened from there) */
#if !defined(ARDUINO)
    printf("t=%u g2-longpress %d,%d %dms -> %s scr=%d\n", lv_now, lv_g2_hold_x, lv_g2_hold_y, LV_G2_HOLD_MS, r ? r : "-", lv_scr);
#endif
}
#endif


/* ===== v1.2.31 (Mobandy): the pulled-up INFO monolith's face on the GIBSON radar is a terminal readout of the current towers, typed
 * by the G2 TERMINALbot typist verbatim (lv_tps2_init_pal / lv_tps2_draw_char dense 3x5, C22 var-6 pace + jitter, LEAD fresh glyph
 * with MID bloom, CUR block cursor, 420 ms blink) on the G2 pure-black field. L / R (lv_radar_pad.h) move a reverse-video highlight
 * (the G2 HOT shade bar, row text in the field colour, '>' cursor); the list scrolls to keep it in view and the towers never change. ===== */
#define LV_RDL_LX 19
#define LV_RDL_HY 49
#define LV_RDL_Y0 58
#define LV_RDL_PITCH 16
#define LV_RDL_SLOTS 11
static void lv_rd_list_fmt(int idx, bool sel, char *l1, char *l2)
{
    const LvFind &f = lv_f[idx]; char nm[16]; lv_label(f, nm, 13);
    snprintf(l1, 20, "%c%02d %.13s", sel ? '>' : ' ', idx + 1, nm);
    if (f.kind == LV_K_WIFI) snprintf(l2, 20, "  %4d CH%02d WIFI", f.rssi, f.ch); else snprintf(l2, 20, "  %4d CH-- BLE", f.rssi);
}
static LvBand lv_rd_list_clip(LvBand &B, int ya, int yb, bool &ok)
{
    LvBand s = B; if (ya < B.y0) ya = B.y0; if (yb > B.y0 + B.h - 1) yb = B.y0 + B.h - 1; ok = yb >= ya;
    if (ok) { s.px = B.px + (ya - B.y0) * B.w; s.y0 = ya; s.h = yb - ya + 1; } return s;
}
static void lv_rd_list_draw(LvBand &B)
{
    if (lv_nf <= 0) return;
    if (lv_rd_list_sel >= lv_nf) lv_rd_list_sel = lv_nf - 1;
    if (lv_rd_list_sel < lv_rd_list_top) lv_rd_list_top = lv_rd_list_sel;
    if (lv_rd_list_sel > lv_rd_list_top + LV_RDL_SLOTS - 1) lv_rd_list_top = lv_rd_list_sel - LV_RDL_SLOTS + 1;
    if (lv_rd_list_top > lv_nf - LV_RDL_SLOTS) lv_rd_list_top = lv_nf - LV_RDL_SLOTS > 0 ? lv_nf - LV_RDL_SLOTS : 0;
    const int el = (int)(lv_rd_fclk.vt - lv_rd_fold_t) - LV_RD_FCAM_MS;   /* after the tower lands */
    if (el < 0) return;
    char hdr[24]; snprintf(hdr, sizeof hdr, "TOWER %02d/%02d", lv_rd_list_sel + 1, lv_nf);
    const int n = lv_nf - lv_rd_list_top < LV_RDL_SLOTS ? lv_nf - lv_rd_list_top : LV_RDL_SLOTS;
    { bool ok; LvBand c = lv_rd_list_clip(B, 47, 244, ok); if (ok) b_fill(c, 17, c.y0, 85, c.h, LV_TPSC_BG); }
    LvTps2Pal P; lv_tps2_init_pal(P);
    const int nl = 1 + 2 * n; int t_cur = 180, cur_x = LV_RDL_LX, cur_y = LV_RDL_HY; bool typing = false;
    for (int r = 0; r < nl; ++r) {
        char l1[20], l2[20]; const char *s; int idx = -1, y;
        if (r == 0) { s = hdr; y = LV_RDL_HY; }
        else { idx = lv_rd_list_top + (r - 1) / 2; lv_rd_list_fmt(idx, idx == lv_rd_list_sel, l1, l2); s = (r & 1) ? l1 : l2; y = LV_RDL_Y0 + ((r - 1) / 2) * LV_RDL_PITCH + ((r & 1) ? 0 : 7); }
        const int k = r == 0 ? 5 : 2, ms_per = k == 5 ? 10 : 12;
        const bool grp_end = r == 0 || (r > 0 && !(r & 1));
        const int pause_after = (k == 5) ? 120 : grp_end ? 70 : 32;
        if (el < t_cur) break;
        const int L = (int)strlen(s), dt = el - t_cur; int shown = 0, acc = 0;
        for (int ci = 0; ci < L; ++ci) { const int step = ms_per + ((r * 7 + ci * 11) % 3) * (ms_per / 3); if (dt >= acc) shown = ci + 1; acc += step; }
        if (dt < acc) typing = true;
        const bool sel = idx >= 0 && idx == lv_rd_list_sel;
        if (sel && (r & 1)) { bool ok; LvBand c = lv_rd_list_clip(B, y - 1, y + 12, ok); if (ok) for (int py = c.y0; py < c.y0 + c.h; ++py) for (int px = LV_RDL_LX - 1; px < LV_RDL_LX + 71; ++px) b_pix(c, px, py, lv_tps2_shade_at(P, LV_TPS2_R_HOT, px, py)); }
        for (int ci = 0; ci < shown; ++ci) {
            const int x = LV_RDL_LX + ci * 4; const bool fresh = ci == shown - 1 && dt < acc;
            if (sel) { char g[2] = {s[ci], 0}; b_text35(B, x, y, g, LV_TPSC_BG); continue; }
            int fg = LV_TPS2_R_BODY;
            if (fresh) fg = LV_TPS2_R_LEAD;
            else if (r == 0) fg = LV_TPS2_R_TAG;
            else if (r & 1) fg = ci <= 3 ? LV_TPS2_R_SEC : LV_TPS2_R_BODY;
            else fg = ci <= 6 ? LV_TPS2_R_HOT : ci <= 11 ? LV_TPS2_R_SEC : LV_TPS2_R_TAG;
            lv_tps2_draw_char(B, P, x, y, s[ci], fg, fresh ? LV_TPS2_R_MID : LV_TPS2_R_NONE, LV_TPS2_R_NONE, true);
        }
        cur_x = LV_RDL_LX + shown * 4; cur_y = y;
        t_cur += acc + pause_after; if (el < t_cur) break;
    }
    if (typing || ((lv_now / 420) & 1)) { bool ok; LvBand c = lv_rd_list_clip(B, cur_y, cur_y + 6, ok); if (ok && cur_x < 98) for (int py = c.y0; py < c.y0 + c.h; ++py) for (int px = cur_x; px < cur_x + 4; ++px) b_pix(c, px, py, lv_tps2_shade_at(P, LV_TPS2_R_CUR, px, py)); }
}

#if LV_MOCK_BOTPHEUS_LIST
/* Cloned from lv_rd_list_draw / lv_rd_list_fmt (v1.2.31 GIBSON tower-forward typist list).
 * Placement and clip are the open Dojo pillar's file window; typist, highlight, cursor, scroll
 * and cycle law are verbatim. Line width is shortened to the face (name / RSSI / WIFI|BLE).
 * During itw_mo_scene the real finds live in lv_hc_w (world is swapped). EX.DATA = host canned finds. */
static void mo_list_draw(LvBand &B)
{
    if (mo_list_x0 < 0 || mo_list_x1 < mo_list_x0 || mo_list_y1 < mo_list_y0) return;
    const int nf = lv_hc_w.nf; const LvFind *F = lv_hc_w.f;
    if (nf <= 0) return;
    if (lv_rd_list_sel >= nf) lv_rd_list_sel = nf - 1;
    if (lv_rd_list_sel < 0) lv_rd_list_sel = 0;
    const int lx = mo_list_x0 + 1, xhi = mo_list_x1, hy = mo_list_y0 + 1, y0 = hy + 9, pitch = 16;
    int slots = (mo_list_y1 - y0 + 1) / pitch; if (slots < 1) slots = 1;
    if (lv_rd_list_sel < lv_rd_list_top) lv_rd_list_top = lv_rd_list_sel;
    if (lv_rd_list_sel > lv_rd_list_top + slots - 1) lv_rd_list_top = lv_rd_list_sel - slots + 1;
    if (lv_rd_list_top > nf - slots) lv_rd_list_top = nf - slots > 0 ? nf - slots : 0;
    const int el = (int)(lv_now - itw_mo_t0) - MO12_PUSH_MS;   /* after the close-up push, same 180 ms typist start as Gibson */
    if (el < 0) return;
    char hdr[24];
    const int cols = (xhi - lx) / 4;
    if (cols >= 11) snprintf(hdr, sizeof hdr, "TOWER %02d/%02d", lv_rd_list_sel + 1, nf);
    else if (cols >= 7) snprintf(hdr, sizeof hdr, "T %02d/%02d", lv_rd_list_sel + 1, nf);
    else snprintf(hdr, sizeof hdr, "%02d/%02d", lv_rd_list_sel + 1, nf);
    const int n = nf - lv_rd_list_top < slots ? nf - lv_rd_list_top : slots;
    { bool ok; LvBand c = lv_rd_list_clip(B, mo_list_y0, mo_list_y1, ok); if (ok) b_fill(c, mo_list_x0, c.y0, mo_list_x1 - mo_list_x0 + 1, c.h, LV_TPSC_BG); }
    if (B.y0 == 0) printf("MOLIST %d %d %d %d sel=%d top=%d nf=%d el=%d\n", mo_list_x0, mo_list_y0, mo_list_x1, mo_list_y1, lv_rd_list_sel, lv_rd_list_top, nf, el);
    LvTps2Pal P; lv_tps2_init_pal(P);
    const int hl = (xhi - (lx - 1) + 1) < 71 ? (xhi - (lx - 1) + 1) : 71;
    const int nl = 1 + 2 * n; int t_cur = 180, cur_x = lx, cur_y = hy; bool typing = false;
    for (int r = 0; r < nl; ++r) {
        char l1[20], l2[20]; const char *s; int idx = -1, y;
        if (r == 0) { s = hdr; y = hy; }
        else {
            idx = lv_rd_list_top + (r - 1) / 2;
            const LvFind &f = F[idx]; char nm[16]; lv_label(f, nm, 7);
            snprintf(l1, 20, "%c%02d %.6s", idx == lv_rd_list_sel ? '>' : ' ', idx + 1, nm);
            if (f.kind == LV_K_WIFI) snprintf(l2, 20, "%4dWIFI", f.rssi); else snprintf(l2, 20, "%4d BLE", f.rssi);
            s = (r & 1) ? l1 : l2; y = y0 + ((r - 1) / 2) * pitch + ((r & 1) ? 0 : 7);
        }
        const int k = r == 0 ? 5 : 2, ms_per = k == 5 ? 10 : 12;
        const bool grp_end = r == 0 || (r > 0 && !(r & 1));
        const int pause_after = (k == 5) ? 120 : grp_end ? 70 : 32;
        if (el < t_cur) break;
        const int L = (int)strlen(s), dt = el - t_cur; int shown = 0, acc = 0;
        for (int ci = 0; ci < L; ++ci) { const int step = ms_per + ((r * 7 + ci * 11) % 3) * (ms_per / 3); if (dt >= acc) shown = ci + 1; acc += step; }
        if (dt < acc) typing = true;
        const bool sel = idx >= 0 && idx == lv_rd_list_sel;
        if (sel && (r & 1)) { bool ok; LvBand c = lv_rd_list_clip(B, y - 1, y + 12, ok); if (ok) for (int py = c.y0; py < c.y0 + c.h; ++py) for (int px = lx - 1; px < lx - 1 + hl; ++px) if (px >= mo_list_x0 && px <= mo_list_x1) b_pix(c, px, py, lv_tps2_shade_at(P, LV_TPS2_R_HOT, px, py)); }
        for (int ci = 0; ci < shown; ++ci) {
            const int x = lx + ci * 4; if (x + 3 > xhi) break;
            const bool fresh = ci == shown - 1 && dt < acc;
            if (sel) { char g[2] = {s[ci], 0}; b_text35(B, x, y, g, LV_TPSC_BG); continue; }
            int fg = LV_TPS2_R_BODY;
            if (fresh) fg = LV_TPS2_R_LEAD;
            else if (r == 0) fg = LV_TPS2_R_TAG;
            else if (r & 1) fg = ci <= 3 ? LV_TPS2_R_SEC : LV_TPS2_R_BODY;
            else fg = ci <= 6 ? LV_TPS2_R_HOT : ci <= 11 ? LV_TPS2_R_SEC : LV_TPS2_R_TAG;
            lv_tps2_draw_char(B, P, x, y, s[ci], fg, fresh ? LV_TPS2_R_MID : LV_TPS2_R_NONE, LV_TPS2_R_NONE, true);
        }
        cur_x = lx + shown * 4; cur_y = y;
        t_cur += acc + pause_after; if (el < t_cur) break;
    }
    if (typing || ((lv_now / 420) & 1)) { bool ok; LvBand c = lv_rd_list_clip(B, cur_y, cur_y + 6, ok); if (ok && cur_x + 3 <= xhi) for (int py = c.y0; py < c.y0 + c.h; ++py) for (int px = cur_x; px < cur_x + 4 && px <= mo_list_x1; ++px) b_pix(c, px, py, lv_tps2_shade_at(P, LV_TPS2_R_CUR, px, py)); }
}
#endif /* LV_MOCK_BOTPHEUS_LIST */

#endif /* LV_TERM_PS */
