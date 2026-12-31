/* PLASMAadv rev0.1 "virtual plasma table" MOCK harness. MOCK ONLY: not a bin, not flashed.
 * Host sim of the real BOTcorps firmware draw code (v1.2.37, commit 5049370): sim_live.cpp -> lv_core.h / lv_draw.h / lv_radar.h / lv_radar_pad.h.
 * Every pixel comes from the firmware primitives: b_fill / b_pix / b_frame / b_line / b_blend / b_text (LV_GLCD 5x7) / b_text35 (LV_F35 3x5),
 * firmware rain streaks (lv_radar.h:1153-1157 generator, as used by the rev7.2d INT), pad_via chrome, lv_theme_ink (VAPOR GRID = theme 22 default).
 * usage: plasmamock <tour> <outdir>   writes <outdir>/fNN.rgb (240x135 RGB888) for the 12 states. */
#include <stdint.h>
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main

static uint16_t scr[135 * 240];
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}

/* ---- palette (firmware colours) ---- */
static uint16_t INK, INKD, WHT, GRY, MAG, CYA, RED, AMB, GRN, BLK, ORA;
static void pal_init(void)
{
    INK = lv_ink(LV_ACC); INKD = lv_ink(LV_ACCD); WHT = lv_hex(0xffffff); GRY = lv_hex(0xc0c0c0); MAG = lv_hex(0xff2ad4);
    CYA = lv_hex(0x75d7e9); RED = lv_hex(0xff2020); AMB = lv_hex(0xffb000); GRN = lv_hex(0x20ff60); BLK = lv_hex(0x000000); ORA = lv_hex(0xff8020);
}

/* band whose y0 = 34 so the firmware rain rows (LV_RD_Y0 = 34..) land on the 135-row screen, as in rev7.2d INT */
static LvBand SB{scr, 0, 34, 240, 135};
static const int OY = 34;
static void PX(int x, int y, uint16_t c) { b_pix(SB, x, OY + y, c); }
static void FL(int x, int y, int w, int h, uint16_t c) { b_fill(SB, x, OY + y, w, h, c); }
static void FR(int x, int y, int w, int h, uint16_t c) { b_frame(SB, x, OY + y, w, h, c); }
static int  TX(int x, int y, const char *s, uint16_t c, int sc = 1) { return b_text(SB, x, OY + y, s, c, sc); }
static void T35(int x, int y, const char *s, uint16_t c) { b_text35(SB, x, OY + y, s, c); }
static void LN(int x0, int y0, int x1, int y1, uint16_t c) { b_line(SB, x0, OY + y0, x1, OY + y1, c); }
static int tw5(const char *s, int sc = 1) { return (int)strlen(s) * 6 * sc - sc; }

enum { S_BOOT = 1, S_IDLE, S_JOGX, S_DIAG, S_ZUP, S_XY0, S_Z0, S_PLASMA, S_HOLD, S_CUT, S_STOPPED, S_LEGEND };

/* table geometry: 5 x 10 ft, 10 ft axis horizontal -> 2:1. 192 x 96 px inside a 1 px frame */
static const int TX0 = 24, TY0 = 22, TW = 192, TH = 96;        /* inner bed origin / size */
static const int FX0 = TX0 - 1, FY0 = TY0 - 1;                  /* frame */
static int mapx(float xin) { return TX0 + (int)lroundf(xin / 120.0f * (TW - 1)); }
static int mapy(float yin) { return TY0 + TH - 1 - (int)lroundf(yin / 60.0f * (TH - 1)); }

struct St {
    int id; bool link; float x, y; int spd; const char *z; bool plasma; const char *mode;
    int jx, jy; bool xy0, z0, hold, cut, stopped; const char *ble;
};

static void rain(void)
{
    if (!lv_rain) return;
    for (int s = 0; s < 18; ++s) {
        const int x = (s * 53 + 17) % 236 + 2, len = 10 + (s * 7) % 18, sp = 40 + (s * 29) % 70;
        const int head = LV_RD_Y0 + (int)((lv_now / 1000.0f * sp + s * 37)) % (LV_RD_Y1 - LV_RD_Y0 + len);
        for (int k = 0; k < len; k += 2) { const int y = head - k; if (y >= LV_RD_Y0 && y <= LV_RD_Y1) b_blend(SB, x, y, lv_rd_rain_col(8), k == 0 ? 8 : 6 - k * 5 / len); }
    }
}

static void header(const St &s)
{
    TX(3, 2, "PLASMAadv", INK);
    const char *b = s.ble; const uint16_t bc = !s.link ? AMB : CYA;
    TX(120 - tw5(b) / 2, 2, b, bc);
    TX(237 - tw5(s.mode), 2, s.mode, s.cut ? RED : WHT);
    FL(0, 11, 240, 1, INKD);
}

static void status(const St &s)
{
    const int y0 = 121;
    FL(0, y0, 240, 1, INKD);
    char t[24];
    /* speed */
    snprintf(t, sizeof t, "SPD %d%%", s.spd);
    TX(3, 125, t, !s.link ? GRY : s.spd == 10 ? ORA : WHT);
    T35(3 + tw5(t) + 4, 126, s.spd == 10 ? "FINE" : "MAX", s.spd == 10 ? ORA : GRY);
    /* Z */
    snprintf(t, sizeof t, "Z:%s", s.z);
    TX(80, 125, t, !strcmp(s.z, "UP") ? CYA : !strcmp(s.z, "DOWN") ? ORA : GRY);
    if (!strcmp(s.z, "UP")) { LN(112, 131, 115, 126, CYA); LN(118, 131, 115, 126, CYA); }
    if (!strcmp(s.z, "DOWN")) { LN(112, 126, 115, 131, ORA); LN(118, 126, 115, 131, ORA); }
    /* plasma */
    TX(124, 125, "PLASMA", GRY);
    TX(124 + tw5("PLASMA") + 4, 125, s.plasma ? "ON" : "OFF", s.plasma ? (s.cut ? RED : ORA) : GRY);
    /* STOP: always readable */
    const int bx0 = 196, bx1 = 237;
    if (s.stopped) { FL(bx0, 123, bx1 - bx0 + 1, 11, RED); TX((bx0 + bx1 + 1) / 2 - tw5("STOP") / 2, 125, "STOP", BLK); }
    else { FR(bx0, 123, bx1 - bx0 + 1, 11, RED); TX((bx0 + bx1 + 1) / 2 - tw5("STOP") / 2, 125, "STOP", RED); }
}

static void table(const St &s)
{
    const bool dim = !s.link;
    const uint16_t bed = lv_hex(0x02060a), slat = dim ? lv_dim(INKD, 1, 2) : INKD, grid = dim ? lv_hex(0x101418) : lv_dim(INK, 2, 8);
    FL(TX0, TY0, TW, TH, bed);
    /* slats: vertical supports every 12 px (1 ft), faint horizontal grid every 16 px (1 ft on Y) */
    for (int i = 0; i <= 10; ++i) { const int x = TX0 + i * (TW - 1) / 10; for (int y = TY0; y < TY0 + TH; ++y) PX(x, y, i % 5 == 0 ? grid : slat); }
    for (int j = 1; j < 5; ++j) { const int y = TY0 + j * (TH - 1) / 5; for (int x = TX0; x < TX0 + TW; ++x) if ((x & 1) == 0) PX(x, y, lv_dim(slat, 1, 2)); }
    FR(FX0, FY0, TW + 2, TH + 2, dim ? INKD : INK);
    pad_via(SB, FX0 + 2, OY + FY0 + 2, INK); pad_via(SB, FX0 + TW - 2, OY + FY0 + 2, INK);
    pad_via(SB, FX0 + 2, OY + FY0 + TH - 2, INK); pad_via(SB, FX0 + TW - 2, OY + FY0 + TH - 2, INK);

    /* rev0.2: cut-path trail (kerf) behind the torch, frames 10 (cutting) and 11 (stopped) only. EXAMPLE path:
     * start (X14 Y12) -> +X to (X40 Y12) -> +Y to (X40 Y30) -> +X to the torch (X62.5 Y30). 2 px, theme accent ink.
     * Drawn before the gantry, torch and overlays, so those stay exactly as rev0.1 wherever they overlap. */
    if (s.cut || s.stopped) {
        const uint16_t kc = lv_ink(LV_ACC);
        const int x0 = mapx(14), y0 = mapy(12), xt = mapx(40), yt = mapy(30), xe = mapx(s.x);
        LN(x0, y0, xt, y0, kc); LN(x0, y0 + 1, xt, y0 + 1, kc);
        LN(xt, y0, xt, yt, kc); LN(xt + 1, y0, xt + 1, yt, kc);
        LN(xt, yt, xe, yt, kc); LN(xt, yt + 1, xe, yt + 1, kc);
        PX(x0, y0, WHT); PX(x0, y0 + 1, WHT);   /* pierce / start point */
    }
    const int gx = mapx(s.x), gy = mapy(s.y);
    /* gantry: bar spanning the short axis (vertical), moves along X */
    const uint16_t gc = dim ? GRY : lv_hex(0xd0d8e0);
    FL(gx - 2, TY0, 5, TH, lv_dim(gc, 2, 8));
    FL(gx - 1, TY0, 3, TH, gc);
    /* torch carriage on the gantry */
    uint16_t tc = dim ? GRY : s.cut ? RED : s.plasma ? ORA : MAG;
    FL(gx - 5, gy - 4, 11, 9, BLK);
    FR(gx - 5, gy - 4, 11, 9, tc);
    FL(gx - 2, gy - 2, 5, 5, tc);
    if (s.cut) { /* arc glow */
        for (int d = -7; d <= 7; ++d) { PX(gx + d, gy - 6, lv_dim(RED, 4, 8)); PX(gx + d, gy + 6, lv_dim(RED, 4, 8)); }
        for (int d = -5; d <= 5; ++d) { PX(gx - 7, gy + d, lv_dim(RED, 4, 8)); PX(gx + 7, gy + d, lv_dim(RED, 4, 8)); }
    }
    /* jog direction arrows */
    const uint16_t ac = s.spd == 10 ? ORA : GRN;
    if (s.jx > 0) { for (int k = 0; k < 4; ++k) LN(gx + 9 + k, gy - 3 + k, gx + 9 + k, gy + 3 - k, ac); }
    if (s.jx < 0) { for (int k = 0; k < 4; ++k) LN(gx - 9 - k, gy - 3 + k, gx - 9 - k, gy + 3 - k, ac); }
    if (s.jy > 0) { for (int k = 0; k < 4; ++k) LN(gx - 3 + k, gy - 8 - k, gx + 3 - k, gy - 8 - k, ac); }
    if (s.jy < 0) { for (int k = 0; k < 4; ++k) LN(gx - 3 + k, gy + 8 + k, gx + 3 - k, gy + 8 + k, ac); }

    /* origin marker (bottom-left corner of the bed) */
    const int ox = mapx(0), oy = mapy(0);
    const uint16_t oc = s.xy0 ? GRN : GRY;
    LN(ox, oy - 5, ox, oy, oc); LN(ox, oy, ox + 5, oy, oc);
    if (s.xy0) { FR(ox - 1, oy - 7, 9, 9, GRN); }
}

static void overlays(const St &s)
{
    char t[32];
    /* position readout, example data, top-left inside the bed */
    if (s.id != S_LEGEND) {
        snprintf(t, sizeof t, "X%5.1f Y%4.1f", s.x, s.y);
        FL(TX0 + 1, TY0 + 1, tw5(t) + 2, 9, BLK);
        TX(TX0 + 2, TY0 + 2, t, s.link ? WHT : GRY);
    }
    auto banner = [&](const char *m, uint16_t c, uint16_t bg) {
        const int w = tw5(m, 2) + 8, x = 120 - w / 2, y = 62;
        FL(x, y, w, 20, bg); FR(x, y, w, 20, c); TX(x + 4, y + 3, m, c, 2);
    };
    if (s.id == S_BOOT) {
        const char *m = "NO LINK"; const int w = tw5(m, 2) + 8, x = 120 - w / 2, y = 50;
        FL(x, y, w, 34, BLK); FR(x, y, w, 34, AMB); TX(x + 4, y + 3, m, AMB, 2);
        const char *m2 = "PAIRING BLE..."; TX(120 - tw5(m2) / 2, y + 23, m2, GRY);
    }
    if (s.xy0) banner("XY ZERO SET", GRN, BLK);
    if (s.z0) banner("Z=0 SET", GRN, BLK);
    if (s.hold) {
        const int w = 120, x = 120 - w / 2, y = 56;
        FL(x, y, w, 30, BLK); FR(x, y, w, 30, AMB);
        const char *m = "START HOLD"; TX(120 - tw5(m) / 2, y + 3, m, AMB);
        FR(x + 6, y + 15, w - 12, 10, WHT);
        FL(x + 8, y + 17, (w - 16) / 2, 6, AMB);   /* 50 % */
        T35(x + w - 6 - lv_w35("50%"), y + 4, "50%", WHT);
    }
    if (s.cut) {
        const char *m = "STOP"; const int w = tw5(m, 3) + 14, x = TX0 + TW - 4 - w, y = TY0 + 3;   /* top-right of the bed: clear of the torch and the position readout */
        FL(x, y, w, 31, lv_hex(0x300000)); FR(x, y, w, 31, RED); FR(x + 1, y + 1, w - 2, 29, RED);
        TX(x + 7, y + 5, m, WHT, 3);
    }
    if (s.stopped) banner("STOPPED", RED, BLK);
}

static void keycap(int x, int y, const char *k)
{
    int w = tw5(k) + 4;   /* rev0.3: border + >= 1 px pad each side + label */
    if (w < 30) w = 30;   /* rev0.2 width kept for short labels */
    FR(x, y, w, 9, INKD); TX(x + (w - tw5(k)) / 2, y + 1, k, AMB);
}
static void legend(void)
{
    FL(TX0, TY0, TW, TH, lv_hex(0x02060a));
    FR(FX0, FY0, TW + 2, TH + 2, INK);
    TX(TX0 + 4, TY0 + 3, "KEY MAP", MAG);
    T35(TX0 + TW - 4 - lv_w35("MYPLASM GAMEPAD MAP ON ADV KEYS"), TY0 + 4, "MYPLASM GAMEPAD MAP ON ADV KEYS", GRY);
    const char *L[][2] = {{",", "X- JOG"}, {"/", "X+ JOG"}, {".", "Y- JOG"}, {";", "Y+ JOG"}, {"[", "Z UP"}, {"]", "Z DOWN"}, {"O", "XY ZERO"}, {"P", "Z=0"}};
    const char *R[][2] = {{"L", "PLASMA ON/OFF"}, {"M", "SPD 100% MAX"}, {"N", "SPD 10% FINE"}, {"ENTER", "HOLD 2S START"}, {"ENTER", "SHORT = STOP"}, {"ESC", "STOP"}, {"SPACE", "STOP"}, {"K", "KEY MAP"}};
    for (int i = 0; i < 8; ++i) {
        const int y = TY0 + 15 + i * 10;
        keycap(TX0 + 3, y - 1, L[i][0]); TX(TX0 + 36, y, L[i][1], WHT);   /* rev0.3b: >= 2 px after the box */
        keycap(TX0 + 78, y - 1, R[i][0]); TX(TX0 + 114, y, R[i][1], WHT);  /* rev0.3b: column moved left, >= 2 px after the widest box */
    }
}

static void render(const St &s, const char *out, int idx)
{
    for (int i = 0; i < 135 * 240; ++i) scr[i] = 0;
    rain();
    header(s);
    if (s.id == S_LEGEND) legend(); else { table(s); overlays(s); }
    status(s);
    lv_theme_ink(0, 0, 240, 135, scr);
    char p[512]; snprintf(p, sizeof p, "%s/f%02d.rgb", out, idx); wr565(p, scr, 135 * 240);
    printf("PLASMA f%02d theme=%d link=%d x=%.1f y=%.1f spd=%d\n", idx, lv_theme, s.link, s.x, s.y, s.spd);
}

int main(int argc, char **argv)
{
    sim_main(argc, argv);          /* runs the tour: boot + theme (VAPOR GRID default) + rain state, sets lv_now */
    pal_init();
    const char *out = argv[2];
    St S[12] = {
      /*id      link   x      y     spd z      plasma mode      jx jy xy0 z0 hold cut stop ble */
      {S_BOOT,   false, 0,    0,    100, "--",  false, "BOOT",   0, 0, 0, 0, 0, 0, 0, "BLE NO LINK"},
      {S_IDLE,   true,  0,    0,    100, "--",  false, "JOG",    0, 0, 0, 0, 0, 0, 0, "BLE LINKED"},
      {S_JOGX,   true,  36.0, 0,    100, "--",  false, "JOG",    1, 0, 0, 0, 0, 0, 0, "BLE LINKED"},
      {S_DIAG,   true,  18.0, 14.0, 10,  "--",  false, "JOG",    1, 1, 0, 0, 0, 0, 0, "BLE LINKED"},
      {S_ZUP,    true,  18.0, 14.0, 100, "UP",  false, "JOG",    0, 0, 0, 0, 0, 0, 0, "BLE LINKED"},
      {S_XY0,    true,  0,    0,    100, "--",  false, "JOG",    0, 0, 1, 0, 0, 0, 0, "BLE LINKED"},
      {S_Z0,     true,  24.0, 30.0, 100, "0",   false, "JOG",    0, 0, 0, 1, 0, 0, 0, "BLE LINKED"},
      {S_PLASMA, true,  24.0, 30.0, 100, "0",   true,  "JOG",    0, 0, 0, 0, 0, 0, 0, "BLE LINKED"},
      {S_HOLD,   true,  24.0, 30.0, 100, "0",   true,  "START",  0, 0, 0, 0, 1, 0, 0, "BLE LINKED"},
      {S_CUT,    true,  62.5, 30.0, 100, "0",   true,  "CUT",    1, 0, 0, 0, 0, 1, 0, "BLE LINKED"},
      {S_STOPPED,true,  62.5, 30.0, 100, "UP",  false, "STOP",   0, 0, 0, 0, 0, 0, 1, "BLE LINKED"},
      {S_LEGEND, true,  0,    0,    100, "--",  false, "KEYS",   0, 0, 0, 0, 0, 0, 0, "BLE LINKED"},
    };
    for (int i = 0; i < 12; ++i) render(S[i], out, i + 1);
    return 0;
}
