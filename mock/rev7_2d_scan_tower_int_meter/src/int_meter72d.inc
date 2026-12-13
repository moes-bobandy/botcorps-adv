/* rev7.2d INT meter (MOCK, v1.2.37 firmware renderer: b_fill/b_pix/b_line/b_text/b_text35, LV_RD_HM_* thermometer palette, lv_rd_bg rain, pad_via chrome).
 * Included inside radmock5.cpp's INT block; draws into in2 (240x135) through a band whose y0=34 so the firmware rain (LV_RD_Y0=34..246) lands on it. */
{
    const char V = getenv("RM_INT")[0]; const char *SG = getenv("RM_SIG") ? getenv("RM_SIG") : "mid";
    const LvFind &f = lv_f[lv_rd_sel >= 0 ? lv_rd_sel : 0];
    /* EXAMPLE hunt data (mock): weak = the sim's real read of the target; mid/strong/alert = example reads as the hunter closes in */
    int rssi = f.rssi, trend = -3, reads = 7;
    if (!strcmp(SG, "mid")) { rssi = -64; trend = 3; reads = 11; }
    else if (!strcmp(SG, "strong")) { rssi = -43; trend = 0; reads = 16; }
    else if (!strcmp(SG, "alert")) { rssi = -58; trend = 6; reads = 12; }
    const int lev = rssi + 100 < 4 ? 4 : rssi + 100 > 60 ? 60 : rssi + 100;
    const int HM_N = LV_RD_HM_N, tg = (lev * HM_N + 30) / 60;
    /* trend wording = lv_radar.h:1322-1324 */
    const char *tw; char td[16]; uint32_t tk;
    if (trend > 0) { tw = "WARMER"; snprintf(td, sizeof td, "%+dDB", trend); tk = 0xff8020; }
    else if (trend < 0) { tw = "COLDER"; snprintf(td, sizeof td, "%+dDB", trend); tk = 0x40c8ff; }
    else { tw = "STEADY"; td[0] = 0; tk = 0xc0c0c0; }   /* firmware STEADY detail is READ n, shown on its own line here */
    const uint16_t INK = lv_ink(LV_ACC), INKD = lv_ink(LV_ACCD), DIM = lv_hex(LV_RD_HM_DIM), WHT = lv_hex(0xffffff), GRY = lv_hex(0xc0c0c0);
    LvBand IB{in2, 0, 34, 240, 135};
    const int OY = 34;
    auto PX = [&](int x, int y, uint16_t c) { b_pix(IB, x, OY + y, c); };
    auto FL = [&](int x, int y, int w, int h, uint16_t c) { b_fill(IB, x, OY + y, w, h, c); };
    auto TX = [&](int x, int y, const char *s, uint16_t c, int sc = 1) { b_text(IB, x, OY + y, s, c, sc); };
    auto T35 = [&](int x, int y, const char *s, uint16_t c) { b_text35(IB, x, OY + y, s, c); };
    auto LN = [&](int x0, int y0, int x1, int y1, uint16_t c) { b_line(IB, x0, OY + y0, x1, OY + y1, c); };
    for (int i = 0; i < 135 * 240; ++i) in2[i] = 0;
    { const int sk = 0;   /* the firmware 'code streaks' (lv_radar.h:1153-1157, v1.2.37 default: LV_BG_ENGINE 0), same generator, drawn into the INT band */
      if (lv_rain) for (int s = 0; s < 18; ++s) {
        const int x = (s * 53 + 17) % 236 + 2, len = 10 + (s * 7) % 18, sp = 40 + (s * 29) % 70;
        const int head = LV_RD_Y0 + (int)((lv_now / 1000.0f * sp + s * 37)) % (LV_RD_Y1 - LV_RD_Y0 + len);
        for (int k = 0; k < len; k += 2) { const int y = head - k; if (y >= LV_RD_Y0 && y <= LV_RD_Y1) b_blend(IB, x, y, sk == 1 ? lv_hex(k == 0 ? 0x10d858 : 0x00a83c) : lv_rd_rain_col(8), k == 0 ? 8 : 6 - k * 5 / len); }
      } }
    /* header rows 0-13: the rev7.2b header (tower name + LOCK k/n, or the mocked TRACK ALERT takeover) */
    {   LvBand HB{in2, 0, 0, 240, 14};
        for (int y = 0; y < 14; ++y) for (int x = 0; x < 240; ++x) in2[y * 240 + x] = 0;
        if (!strcmp(SG, "alert")) {
            const bool flash = (lv_now / 350) & 1;
            b_fill(HB, 0, 0, 240, 14, flash ? lv_hex(0x6a0000) : lv_hex(0x3a0000));
            const int ph = (int)(lv_now / 40);
            for (int y = 0; y < 14; ++y) { if (!(y <= 1 || y >= 12)) continue; for (int x = 0; x < 240; ++x) b_pix(HB, x, y, (((x + (y <= 1 ? y : -y) + ph) / 5) & 1) ? lv_hex(flash ? 0xff2020 : 0xe00000) : lv_hex(0xffb000)); }
            char m[48]; snprintf(m, sizeof m, "TRACK ALERT: %.13s WARMER +6DB", f.name);
            const int tw2 = (int)strlen(m) * 6 - 1, tx = (240 - tw2) / 2;
            b_text(HB, tx + 1, 4, m, lv_hex(0x200000)); b_text(HB, tx, 3, m, lv_hex(0xffffff));
        } else {
            char lab[24]; lv_label(f, lab, 20); const uint16_t dc = lv_rd_col(f, 8, 8);
            int n = 0, k = 0; for (int i = 0; i < lv_nf; ++i) if (!lv_rd_ignored(lv_f[i].mac)) { ++n; if (i <= lv_rd_sel) ++k; }
            char st[24]; snprintf(st, sizeof st, "LOCK %d/%d", k, n);
            b_text(HB, 4, 3, lab, dc); b_text35(HB, 236 - lv_w35(st), 5, st, lv_hex(0xff2ad4));
            b_fill(HB, 0, 13, 240, 1, lv_ink(LV_ACCD));
        }
    }
    /* body frame rows 14-134: firmware pad chrome (frame in the theme ink + 2x2 vias in the corners) */
    b_frame(IB, 0, OY + 14, 240, 121, INK);
    pad_via(IB, 2, OY + 16, INK); pad_via(IB, 236, OY + 16, INK); pad_via(IB, 2, OY + 131, INK); pad_via(IB, 236, OY + 131, INK);
    char dbs[12]; snprintf(dbs, sizeof dbs, "%d", rssi);
    char rd[16]; snprintf(rd, sizeof rd, "READ %d", reads);
    const char *kind = f.kind == LV_K_WIFI ? "WIFI" : "BLE";
    const uint16_t hmc = lv_hex(LV_RD_HM_COL[tg < 1 ? 0 : tg - 1]);
    if (V == 'A') {   /* ===== needle dial: 270 deg sweep, 14 thermometer bands, needle at the signal; data panel on the right ===== */
        const int cx = 64, cy = 80; const float RO = 58, RI = 45; const float PI_ = 3.14159265f;
        for (int y = 16; y < 134; ++y) for (int x = 3; x < 126; ++x) {
            const float dx = x - cx + 0.0f, dy = cy - y + 0.0f, r = sqrtf(dx * dx + dy * dy); if (r < RI || r > RO) continue;
            float a = atan2f(dy, dx) * 180.0f / PI_; if (a < -90) a += 360;         /* sweep 225 .. -45 */
            if (a > 225.0f || a < -45.0f) continue;
            const float v = (225.0f - a) / 270.0f; const int b = (int)(v * HM_N); if (b < 0 || b >= HM_N) continue;
            const float fr = v * HM_N - b; if (fr < 0.07f || fr > 0.93f) continue;      /* gap between bands */
            if (b < tg) { uint32_t c = (r < RI + 1.5f || r > RO - 1.5f) ? LV_RD_HM_GLO[b] : (r > RO - 3.5f ? LV_RD_HM_HI[b] : LV_RD_HM_COL[b]); PX(x, y, lv_hex(c)); }
            else PX(x, y, DIM);
        }
        for (int k = 0; k <= HM_N; ++k) { const float a = (225.0f - 270.0f * k / HM_N) * PI_ / 180.0f; if (k % 2) continue;
            LN(cx + (int)lroundf(cosf(a) * (RO + 2)), cy - (int)lroundf(sinf(a) * (RO + 2)), cx + (int)lroundf(cosf(a) * (RO + 4)), cy - (int)lroundf(sinf(a) * (RO + 4)), INKD); }
        T35(cx - 44, 125, "WEAK", GRY); T35(cx + 44 - lv_w35("STRONG"), 125, "STRONG", GRY);
        const float v = (lev - 4) / 56.0f, a = (225.0f - 270.0f * v) * PI_ / 180.0f; const float cs = cosf(a), sn = sinf(a);
        for (int o = -1; o <= 1; ++o) { const int ox = o ? (int)lroundf(-sn * o) : 0, oy = o ? (int)lroundf(-cs * o) : 0;
            LN(cx + ox, cy + oy, cx + ox + (int)lroundf(cs * 54), cy + oy - (int)lroundf(sn * 54), o ? hmc : WHT); }
        FL(cx - 3, cy - 3, 7, 7, INK); FL(cx - 2, cy - 2, 5, 5, lv_hex(0x000000)); FL(cx - 1, cy - 1, 3, 3, WHT);
        /* data panel */
        LN(126, 18, 126, 132, INKD);
        T35(132, 21, "SIGNAL", GRY); T35(236 - lv_w35(kind), 21, kind, lv_hex(0x75d7e9));
        TX(132, 34, dbs, WHT, 4); T35(132 + (int)strlen(dbs) * 24 + 2, 54, "DB", GRY);
        TX(132, 74, tw, lv_hex(tk), 2); if (td[0]) TX(132, 92, td, lv_hex(tk), 2);
        T35(132, 121, rd, GRY);
    } else if (V == 'B') {   /* ===== signal history graph: dB over time, newest on the right (example reads) ===== */
        const int GX0 = 6, GX1 = 233, GY0 = 20, GY1 = 88, NC = 76;   /* 76 columns x 3 px */
        int ser[76]; uint32_t h = 2166136261u ^ (uint32_t)(lev * 131);
        for (int i = 0; i < NC; ++i) {
            h = h * 16777619u ^ (uint32_t)i; const int j = (int)((h >> 9) % 5) - 2;
            const float u = i / (float)(NC - 1); float base;
            if (!strcmp(SG, "weak")) base = rssi + 5 * sinf(u * 9.0f) + 4 * (1 - u);          /* hovering low, slipping colder */
            else if (!strcmp(SG, "mid")) base = rssi - 22 * (1 - u) * (1 - u);                /* climbing */
            else if (!strcmp(SG, "strong")) base = rssi - 40 * powf(1 - u, 2.4f);              /* climbed, plateau */
            else base = rssi - 6 - 16 * (1 - u) * (1 - u);
            ser[i] = (int)lroundf(base) + (i < NC - 2 ? j : 0);
        }
        ser[NC - 1] = rssi; ser[NC - 2] = rssi - trend;                                       /* last two reads = the trend the firmware shows */
        b_frame(IB, GX0 - 2, OY + GY0 - 2, GX1 - GX0 + 5, GY1 - GY0 + 5, INKD);
        const int GH0 = GY1 - GY0;
        for (int db = -90; db <= -50; db += 20) { const int gy = GY1 - (db + 100 - 4) * GH0 / 56; for (int x = GX0; x <= GX1; x += 3) PX(x, gy, lv_dim(INK, 3, 8)); }
        const int GH = GY1 - GY0;
        for (int i = 0; i < NC; ++i) {
            const int l = ser[i] + 100 < 4 ? 4 : ser[i] + 100 > 60 ? 60 : ser[i] + 100;
            const int hh = (l - 4) * GH / 56, x = GX0 + i * 3;
            for (int r = 0; r <= hh; ++r) { const int band = r * HM_N / (GH + 1); const bool last = i >= NC - 2;
                const uint32_t c = last ? LV_RD_HM_HI[band] : LV_RD_HM_COL[band];
                PX(x, GY1 - r, lv_hex(c)); PX(x + 1, GY1 - r, lv_hex(last ? LV_RD_HM_HI[band] : LV_RD_HM_GLO[band])); }
            PX(x, GY1 - hh, WHT);
        }
        LN(GX0, GY1 - (lev - 4) * GH / 56, GX1, GY1 - (lev - 4) * GH / 56, hmc);              /* now line */
        for (int db = -90; db <= -50; db += 20) { const int gy = GY1 - (db + 100 - 4) * GH0 / 56; char t[8]; snprintf(t, sizeof t, "%d", db); FL(GX0, gy - 7, lv_w35(t) + 2, 7, lv_hex(0)); T35(GX0 + 1, gy - 6, t, GRY); }
        FL(GX1 - 14, GY0 - 1, 15, 7, lv_hex(0)); T35(GX1 - 12, GY0, "NOW", WHT);
        TX(8, 99, dbs, WHT, 3); T35(8 + (int)strlen(dbs) * 18 + 2, 116, "DB", GRY);
        TX(112, 100, tw, lv_hex(tk), 2); TX(112, 118, td, lv_hex(tk));
        T35(236 - lv_w35(rd), 100, rd, GRY); T35(236 - lv_w35(kind), 108, kind, lv_hex(0x75d7e9));
    } else {   /* ===== hot/cold rings: the lit ring closes in on the target as the signal rises ===== */
        const int cx = 120, cy = 75; const float R0 = 56, R1 = 7; const float PI_ = 3.14159265f;
        auto circ = [&](float r, uint16_t c, int step) {   /* 1 px ring, dashed every `step` degrees-slot when step>0 */
            const int n = (int)(2 * PI_ * r * 1.5f) + 8; int lx = -999, ly = -999;
            for (int i = 0; i < n; ++i) { const float a = 2 * PI_ * i / n; const int x = cx + (int)lroundf(cosf(a) * r), y = cy + (int)lroundf(sinf(a) * r);
                if (x == lx && y == ly) continue; lx = x; ly = y; if (step && ((i * 24 / n) & 1)) continue; if (y > 15 && y < 134) PX(x, y, c); } };
        const float v = (lev - 4) / 56.0f; const float rl = R0 - v * (R0 - R1);
        circ(R0, DIM, 0); circ((R0 + R1) / 2, DIM, 1); circ(R1, DIM, 0);                    /* fixed guide rings: far / mid / on-target */
        for (int a = 0; a < 4; ++a) { const int dx = (a == 0) - (a == 2), dy = (a == 1) - (a == 3);
            LN(cx + dx * 4, cy + dy * 4, cx + dx * 8 * 7, cy + dy * 8 * 7, lv_dim(INK, 3, 8)); }
        /* the three hunt rings (lit, glow, trail) in hot/cold colour: cold cyan (firmware COLDER ink) -> thermometer greens -> hot reds */
        const uint32_t hc = tg <= 3 ? 0x40c8ff : LV_RD_HM_COL[tg - 1];
        circ(rl + 8, lv_dim(lv_hex(hc), 2, 8), 0); circ(rl + 4, lv_dim(lv_hex(hc), 5, 8), 0);
        circ(rl - 1, lv_hex(hc), 0); circ(rl, lv_hex(hc), 0); circ(rl + 1, lv_hex(hc), 0);
        FL(cx - 2, cy - 2, 5, 5, lv_hex(0xff2ad4)); FL(cx - 1, cy - 1, 3, 3, WHT);        /* the target */
        TX(8, 22, dbs, WHT, 3); T35(8 + (int)strlen(dbs) * 18 + 2, 39, "DB", GRY);
        T35(8, 50, "SIGNAL", GRY);
        TX(186, 22, tw, lv_hex(tk)); TX(186, 33, td, lv_hex(tk));
        T35(236 - lv_w35(rd), 46, rd, GRY); T35(236 - lv_w35(kind), 54, kind, lv_hex(0x75d7e9));
        T35(8, 104, "COLD", lv_hex(0x40c8ff)); T35(8, 112, "FAR", GRY); T35(236 - lv_w35("HOT"), 104, "HOT", lv_hex(0xff382c)); T35(236 - lv_w35("NEAR"), 112, "NEAR", GRY);
    }
    lv_theme_ink(0, 0, 240, 135, in2);   /* theme re-ink at INT rows (same call the header used) */
    printf("RADMOCK int meter %c %s rssi=%d lev=%d tg=%d trend=%+d reads=%d (example data except weak rssi)\n", V, SG, rssi, lev, tg, trend, reads);
}
