/* MOCK (rev7.0 LOGbot subscreen, landscape Adv). NOT firmware. Built on the rev6.8 tree (lv_land66.h / lv_land68_chrome.h UNCHANGED).
 * The REAL sim_live (v1.2.37 lv_core.h, lv_pager_logsub.h, lv_log.h) runs the tour: tap the LOGbot face -> LOGbot subscreen
 * (lv_ls_enter, variant B) -> chip taps (lv_lsb_tap). Then:
 *   cyd   : the portrait frame the sim drew (CYD original), 240x320
 *   extraw: rev6.8 compositor EXT 320x240 as is (log window = face art scaled to the 121 px box) - reference only
 *   extA  : MOCK A  = locked EXT chrome (pins, banner, 148 face window, plate, art box x99-219 y57-177) with the log window drawn
 *                     NATIVE 1:1 in the art box (121 x 121: 28 cols x 15 lines)
 *   extB  : MOCK B  = full-width readout on a 320x240 band (G2 precedent): health strip across the top, log window below
 *                     (78 cols x 26 lines), no chrome
 *   int   : INT 240x135 = the REAL panel (filter + action chips) through the l66 INT path; chip labels 1:1, centred in the scaled
 *           chip with the l66_layout_ctl rule (incl. the rev6.8b `dt == 3 -> +2` label offset)
 * The log window / strip drawers below are the v1.2.37 lv_lsb_face_row / lv_lsb_layout / lv_ls_strip_row bodies with the window
 * rect and the column / line counts as parameters. Fidelity gate: the same code with the CYD parameters must equal the sim frame.
 * Build: g++ -O1 -std=c++17 $(cat mock/tour/sim_flags.txt) -DLV_LAND66=1 -w tools/adv_land66/logmock.cpp -o logmock -lz */
#include <stdint.h>
#include <vector>
#include <string>
static void ls_tick(void);
#define SIM_TICK_HOOK ls_tick
#define main sim_main
#include "../livescan/sim_live.cpp"
#undef main
#include "../../src/live/lv_land66.h"
static void wr565(const char *p, const uint16_t *px, int n)
{
    FILE *f = fopen(p, "wb");
    for (int i = 0; i < n; ++i) { const uint16_t v = px[i]; const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        const uint8_t o[3] = {(uint8_t)((r << 3) | (r >> 2)), (uint8_t)((g << 2) | (g >> 4)), (uint8_t)((b << 3) | (b >> 2))}; fwrite(o, 1, 3, f); }
    fclose(f);
}
/* sim stand-ins: SD free space is a FIXED host stand-in (the sim's own hook reads the host disk, which changes every run);
 * LS_NOSD=1 = no card: the sd hook reports 0 and the save hook is removed, so SAVE takes the real path (lv_lsb_save_ok = -1 -> "SD ERR"). */
static bool ls_hooked = false;
static void ls_tick(void)
{
    if (!ls_hooked && lv_log_sd_hook) {
        ls_hooked = true;
        if (getenv("LS_NOSD")) { lv_log_sd_hook = [](uint32_t *, uint32_t *) -> int { return 0; }; lv_log_save_hook = nullptr; }   /* no card: SD cell NONE, SAVE -> SD ERR */
        else lv_log_sd_hook = [](uint32_t *fr, uint32_t *sz) -> int { *fr = 14900; *sz = 30436; return 1; };
    }
}
/* ---- window geometry ---- */
struct LsW { int X, Y, W, H; int x0() const { return X + 4; } int x1() const { return X + W - 5; } int y0() const { return Y + 3; } int y1() const { return Y + H - 4; }
             int cols() const { return (x1() - x0() + 1) / 4; } int nl() const { return (y1() - y0() + 1 - 3) / LV_LSB_PITCH; } };
static void ls_put35(uint16_t *row, const LsW &w, int x, int y, int gy, char ch, int role)
{
    const int bit = y - gy;
    if (bit < 0 || bit > 4 || y < w.y0() || y > w.y1()) return;
    int uc = (unsigned char)ch; if (uc >= 'a' && uc <= 'z') uc -= 32; if (uc <= 32 || uc > 126) return;
    const uint16_t g = LV_F35[uc - 32];
    for (int c = 0; c < 3; ++c) if (g >> (14 - (bit * 3 + c)) & 1) { const int px = x + c; if (px >= w.x0() && px <= w.x1()) row[px] = lv_lb_ink(role, px, y); }
}
static void ls_text35(uint16_t *row, const LsW &w, int y, int x, int gy, const char *s, int n, int role) { for (int i = 0; i < n && s[i]; ++i) ls_put35(row, w, x + i * 4, y, gy, s[i], role); }
struct LsLay { int n; uint32_t seq[64]; int line0[64], nl[64]; };
static void ls_layout(const LsW &w, LsLay &L)
{
    const int NL = w.nl(); const uint32_t end = lv_lsb_end();
    uint32_t sq[64]; int nlx[64]; int ne = 0, used = 0;
    uint32_t lo = lv_log_first(); if (lo < lv_lsb_from) lo = lv_lsb_from;
    for (uint32_t s = end; s > lo && ne < NL; ) {
        --s; const LvLogE *e = lv_log_at(s); if (!e || !lv_lsb_match(*e)) continue;
        int st[LV_LSB_MAXL], ln[LV_LSB_MAXL]; const int Ln = lv_lsb_wrap(e->t, w.cols() - LV_LSB_IND, st, ln);
        if (used + Ln > NL) break;
        sq[ne] = s; nlx[ne] = Ln; used += Ln; ++ne;
    }
    int line = NL - used; L.n = ne;
    for (int i = 0; i < ne; ++i) { const int j = ne - 1 - i; L.seq[i] = sq[j]; L.nl[i] = nlx[j]; L.line0[i] = line; line += nlx[j]; }
}
static void ls_win_row(uint16_t *row, int y, const LsW &w, const LsLay &L)
{
    if (y < w.Y || y > w.Y + w.H - 1) return;
    const uint16_t fill = lv_rgb(3, 5, 9); const int XE = w.X + w.W - 1, YE = w.Y + w.H - 1;
    for (int x = w.X; x <= XE; ++x) row[x] = fill;
    if (y == w.Y || y == YE || y == w.Y + 1 || y == YE - 1) { for (int x = w.X; x <= XE; ++x) row[x] = lv_lb_ink((y == w.Y || y == YE) ? C17_T1 : C17_MID, x, y); return; }
    row[w.X] = row[XE] = lv_lb_ink(C17_T1, w.X, y);
    row[w.X + 1] = row[XE - 1] = lv_lb_ink(C17_MID, w.X + 1, y);
    if (y < w.y0() || y > w.y1()) return;
    const int gy0 = w.y0() + 3; const int li = (y - gy0) / LV_LSB_PITCH; if (y < gy0 || li >= w.nl()) return;
    const int gy = gy0 + li * LV_LSB_PITCH;
    if (L.n == 0) {
        if (li == w.nl() / 2 - 1) {
            const char *m = lv_lsb_from ? "CLEARED" : (lv_lsb_filt == LV_LSB_ALL ? "NO LOG YET" : "NO LINES");
            const int mw = (int)strlen(m) * 4 - 1; ls_text35(row, w, y, w.X + (w.W - mw) / 2, gy, m, 24, C17_MID);
        }
        return;
    }
    for (int i = 0; i < L.n; ++i) {
        const int l0 = L.line0[i]; if (li < l0 || li >= l0 + L.nl[i]) continue;
        const LvLogE *e = lv_log_at(L.seq[i]); if (!e) return;
        const bool newest = (i == L.n - 1);
        const bool flare = newest && !lv_lsb_paused && (int32_t)(lv_now - e->ms) < 400;
        int st[LV_LSB_MAXL], ln[LV_LSB_MAXL]; lv_lsb_wrap(e->t, w.cols() - LV_LSB_IND, st, ln);
        const int k = li - l0;
        if (newest) for (int x = w.x0() - 1; x <= w.x1() + 1; ++x) if (y >= gy - 1 && y <= gy + 5) row[x] = lv_mix(row[x], lv_lb_ink(C17_T1, x, y), 3, 8);
        if (k == 0) { char ts[8]; lv_log_stamp(e->ms, ts); ls_text35(row, w, y, w.x0(), gy, ts, 5, newest ? C17_HOT : C17_MID); }
        const int age = L.n - 1 - i;
        const int role = newest ? (flare ? C17_HOT : C17_LEAD) : (age <= 2 ? C17_TAG : C17_BODY);
        ls_text35(row, w, y, w.x0() + LV_LSB_IND * 4 + 1, gy, e->t + st[k], ln[k], role);
        return;
    }
}
/* health strip (lv_ls_strip_row body): 4 cells SX0 + i*SW, rows top..top+35 (CYD: x34, 43 wide, top 34) */
struct LsS { int SX0, SW, top; };
static void ls_cell(uint16_t *row, int y, const LsS &S, int ci, int gy, const char *s, int role)
{
    const int w = (int)strlen(s) * 6 - 1, x0 = S.SX0 + ci * S.SW + (S.SW - w) / 2;
    lv_lb_gl_row(row, y, x0, gy, s, role, S.SX0, S.SX0 + 4 * S.SW - 1);
}
static void ls_strip_row(uint16_t *row, int y, const LsS &S)
{
    if (y < S.top || y > S.top + 35) return;
    const uint16_t fill = lv_rgb(24, 24, 24);
    for (int x = S.SX0; x < S.SX0 + 4 * S.SW; ++x) row[x] = fill;
    if (y >= S.top + 4 && y <= S.top + 30) for (int i = 1; i < 4; ++i) row[S.SX0 + i * S.SW - 1] = lv_lb_ink(C17_T1, S.SX0 + i * S.SW, y);
    const uint32_t sec = lv_now / 1000u;
    char up[12]; snprintf(up, sizeof up, "%u:%02u:%02u", (unsigned)(sec / 3600), (unsigned)(sec / 60 % 60), (unsigned)(sec % 60));
    char hp[12]; if (lv_log_heap_hook) { const uint32_t hb = lv_log_heap_hook(); snprintf(hp, sizeof hp, "%u.%uK", (unsigned)(hb / 1024u), (unsigned)(hb % 1024u * 10u / 1024u)); } else snprintf(hp, sizeof hp, "--");
    char tp[12]; if (lv_ls_tx >= 0) snprintf(tp, sizeof tp, "%d/%d", lv_ls_tx, lv_ls_ty); else snprintf(tp, sizeof tp, "NO TAP");
    char ta[12]; if (lv_ls_tx >= 0) { const uint32_t ag = (lv_now - lv_lsb_tap_t) / 1000u; if (ag < 60) snprintf(ta, sizeof ta, "%us AGO", (unsigned)ag); else snprintf(ta, sizeof ta, "%um AGO", (unsigned)(ag / 60 > 99 ? 99 : ag / 60)); } else snprintf(ta, sizeof ta, "--");
    char sd0[8], sd1[12];
    if (lv_lsb_sd == 1) { snprintf(sd0, sizeof sd0, "SD OK"); if (lv_lsb_sd_free >= 10240u) snprintf(sd1, sizeof sd1, "%u.%uG", (unsigned)(lv_lsb_sd_free / 1024u), (unsigned)(lv_lsb_sd_free % 1024u * 10u / 1024u)); else snprintf(sd1, sizeof sd1, "%uM", (unsigned)lv_lsb_sd_free); }
    else if (lv_lsb_sd == 0) { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, "NONE"); }
    else if (lv_lsb_sd == -2) { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, ".."); }
    else { snprintf(sd0, sizeof sd0, "SD"); snprintf(sd1, sizeof sd1, "--"); }
    const int g0 = S.top + 3, g1 = S.top + 13, g2 = S.top + 23;
    ls_cell(row, y, S, 0, g0, sd0, C17_MID);      ls_cell(row, y, S, 0, g1, sd1, C17_LEAD);   ls_cell(row, y, S, 0, g2, lv_lsb_sd == 1 ? "FREE" : "", C17_MID);
    ls_cell(row, y, S, 1, g0, "TOUCH", C17_MID);  ls_cell(row, y, S, 1, g1, tp, C17_LEAD);    ls_cell(row, y, S, 1, g2, ta, C17_MID);
    ls_cell(row, y, S, 2, g0, "HEAP", C17_MID);   ls_cell(row, y, S, 2, g1, hp, C17_LEAD);    ls_cell(row, y, S, 2, g2, "FREE", C17_MID);
    ls_cell(row, y, S, 3, g0, "UPTIME", C17_MID); ls_cell(row, y, S, 3, g1, up, C17_LEAD);    ls_cell(row, y, S, 3, g2, "H:M:S", C17_MID);
}
/* ---- INT labels: the chips are drawn by the real lv_lsb_btn into the panel; labels are pasted 1:1, centred in the scaled chip ---- */
static void ls_int_labels(void)
{
    l66_nilab = 0;
    const bool sv = (int32_t)(lv_now - lv_lsb_save_t) < 1200 && lv_lsb_save_t;
    const char *lab[7] = { "ALL", "WIFI", "BLE", "SYS", lv_lsb_paused ? "PAUSE" : "LIVE", "CLEAR",
                           sv ? (lv_lsb_save_ok > 0 ? "SAVED" : lv_lsb_save_ok == 0 ? "EMPTY" : "SD ERR") : "SAVE" };
    for (int i = 0; i < 7; ++i) {
        const LvRect r = i < 4 ? LV_LSB_F[i] : LV_LSB_A[i - 4];
        const int lw = (int)strlen(lab[i]) * 6 - 1, cx = (r.x0 + r.x1 - lw) / 2, cy = (r.y0 + r.y1 - 6) / 2;   /* lv_lsb_btn's own placement */
        const int cx0 = r.x0 - L66_PX, cy0 = r.y0 - L66_PY, cx1 = r.x1 - L66_PX, cy1 = r.y1 - L66_PY;       /* chip cell, panel coords */
        const int rx = cx - L66_PX, ry = cy - L66_PY, w = lw, h = 7;
        const int dl = rx - cx0, dr = cx1 - (rx + w - 1), dt = ry - cy0, db = cy1 - (ry + h - 1);
        int DX0, DX1, DY0, DY1; l66_dspan(L66_I240, L66_IW, cx0, cx1, &DX0, &DX1); l66_dspan(L66_I135, L66_IH, cy0, cy1, &DY0, &DY1);
        int px, py;
        if (abs(dl - dr) <= 1) px = (DX0 + DX1 + 1 - w) / 2; else if (dl < dr) px = DX0 + dl; else px = DX1 - dr - w + 1;
        if (abs(dt - db) <= 1) py = (DY0 + DY1 + 1 - h) / 2; else if (dt < db) py = DY0 + dt; else py = DY1 - db - h + 1;
        if (dt == 3) py += 2;   /* rev6.8b label rule, as l66_layout_ctl */
        l66_add_ilab(rx - 1, ry - 1, w + 2, h + 2, px - 1, py - 1);   /* 1 px margin: the lit chip's glyph halo */
    }
}
int main(int argc, char **argv)
{
    if (argc < 6) { fprintf(stderr, "usage: logmock <tour> <tmpdir> <outdir> <tag> <banner.bin>\n"); return 2; }
    const char *outd = argv[3], *tag = argv[4];
    if (!l66_init(malloc)) return 4;
    char *sa[3] = {argv[0], argv[1], argv[2]};
    const int rc = sim_main(3, sa);
    static LkIo s_gio{infl, ibuf}; lv_cb_io = &s_gio;
    setvbuf(stdout, nullptr, _IONBF, 0);
    char p[512];
    printf("LOGMOCK rc=%d scr=%d page=%d theme=%d ls_active=%d filt=%d paused=%d from=%u seq=%u now=%u save_ok=%d\n", rc, (int)lv_scr, lv_pg_page, (int)lv_theme, (int)lv_ls_active(), lv_lsb_filt, lv_lsb_paused, (unsigned)lv_lsb_from, (unsigned)lv_log_seq, (unsigned)lv_now, lv_lsb_save_ok);
    const int page = lv_pg_page; const bool sub = lv_ls_active();
    snprintf(p, sizeof p, "%s/%s_cyd.rgb", outd, tag); wr565(p, &fb[0][0], 240 * 320);
    l66_port_blit(0, 0, 240, 320, &fb[0][0]); l66_update(page, true);
    { FILE *f = fopen(argv[5], "rb"); if (!f || fread(l66_ban, 2, 23 * 318, f) != 23 * 318) { fprintf(stderr, "banner\n"); return 3; } fclose(f); }
    static uint16_t raw[240 * 320], A[240 * 320], B[240 * 320], in[135 * 240];
    for (int y = 0; y < 240; ++y) l66_ext_row(y, &raw[y * 320], page);
    memcpy(A, raw, sizeof raw);
    if (sub) {
        static const LsW WA{L66_NX, L66_NY, L66_NS, L66_NS}, WB{0, 40, 320, 198}, WC{LV_PG_FX_X0, LV_PG_FX_Y0, LV_PG_FX_S, LV_PG_FX_S};
        LsLay LA, LB, LC; ls_layout(WA, LA); ls_layout(WB, LB); ls_layout(WC, LC);
        const LsS SB{0, 80, 2}, SC{34, 43, 34};
        static uint16_t row[320];
        for (int y = 0; y < 240; ++y) { memcpy(row, &A[y * 320], 640); ls_win_row(row, y, WA, LA); memcpy(&A[y * 320], row, 640); }
        for (int y = 0; y < 240; ++y) { memset(row, 0, sizeof row); ls_strip_row(row, y, SB); ls_win_row(row, y, WB, LB); memcpy(&B[y * 320], row, 640); }
        long dw = 0, ds = 0; static uint16_t c[240];
        for (int y = 0; y < 320; ++y) {
            if (y >= WC.Y && y < WC.Y + WC.H) { memcpy(c, fb[y], 480); ls_win_row(c, y, WC, LC);
                for (int x = WC.X; x < WC.X + WC.W; ++x) dw += c[x] != fb[y][x]; }
            if (y >= SC.top && y <= SC.top + 35) { memcpy(c, fb[y], 480); ls_strip_row(c, y, SC); for (int x = SC.SX0; x < SC.SX0 + 4 * SC.SW; ++x) ds += c[x] != fb[y][x]; }
        }
        printf("LOGMOCK fidelity win_px_diff=%ld strip_px_diff=%ld  cols/nl A=%d/%d B=%d/%d CYD=%d/%d  entries A=%d B=%d CYD=%d\n", dw, ds, WA.cols(), WA.nl(), WB.cols(), WB.nl(), WC.cols(), WC.nl(), LA.n, LB.n, LC.n);
        ls_int_labels();
    }
    for (int y = 0; y < 135; ++y) l66_int_row(y, &in[y * 240]);
    if (getenv("LG70G")) {
        /* rev7.0g (Mobandy 7:16 AM, "Both: alert takes over when detected, otherwise status + SD + HEAP scroll"), log subscreen only.
         * LG_MODE = clear (default) | deauth | flock | drone | hack | homealert:<type> (reference: the HOME banner with that alert).
         * clear : rev7.0f marquee (same b_text_neon call, same scroll rule), text = firmware all-clear "NO THREATS - TAP SCAN" (lv_core.h:365/875)
         *         + "   " + rev7.0f "SD ...   HEAP ...".
         * alert : the firmware's own alert banner, rendered by the real home-screen path lv_scene_ticker -> lv_scene_ticker_tint
         *         (lv_ls_on cleared for the call so the home tint path is used, as on the LOGbot home), whole banner y1..23 incl. stripes. */
        const char *mode = getenv("LG_MODE") ? getenv("LG_MODE") : "clear";
        const bool homealert = !strncmp(mode, "homealert:", 10);
        const char *atype = homealert ? mode + 10 : mode;
        const bool alert = strcmp(atype, "clear") != 0 && strcmp(atype, "hack") != 0;   /* rev7.0h: HACK never alerts */
        char sd[40], hp[12];
        {
            char hp2[12]; if (lv_log_heap_hook) { const uint32_t hb = lv_log_heap_hook(); snprintf(hp2, sizeof hp2, "%u.%uK", (unsigned)(hb / 1024u), (unsigned)(hb % 1024u * 10u / 1024u)); } else snprintf(hp2, sizeof hp2, "--");
            snprintf(hp, sizeof hp, "%s", hp2);
            if (lv_lsb_sd == 1) { char f[12]; if (lv_lsb_sd_free >= 10240u) snprintf(f, sizeof f, "%u.%uG", (unsigned)(lv_lsb_sd_free / 1024u), (unsigned)(lv_lsb_sd_free % 1024u * 10u / 1024u)); else snprintf(f, sizeof f, "%uM", (unsigned)lv_lsb_sd_free); snprintf(sd, sizeof sd, "SD OK %s FREE", f); }
            else if (lv_lsb_sd == 0) snprintf(sd, sizeof sd, "SD NONE");
            else if (lv_lsb_sd == -2) snprintf(sd, sizeof sd, "SD ..");
            else snprintf(sd, sizeof sd, "SD --");
        }
        char amsg[LV_TKLEN] = "";
        if (alert) {
            if (!strcmp(atype, "deauth")) {   /* lv_core.h:588 lv_event(true, "DEAUTH ATTACK? %lu DEAUTH/DISASSOC FRAMES SEEN", d) */
                const unsigned long d = getenv("LG_DEAUTH_N") ? strtoul(getenv("LG_DEAUTH_N"), nullptr, 10) : 20ul;   /* sim deauth watch: 20 frames at the end of the 10 s watch */
                snprintf(amsg, sizeof amsg, "DEAUTH ATTACK? %lu DEAUTH/DISASSOC FRAMES SEEN", d);
            } else {   /* rev7.0h (Mobandy 8:06 AM): short FLOCK / DRONE alert lines in the deauth format. NEW strings (not in v1.2.37).
                        * HACK alert removed (Mobandy 8:08 AM): a HACK / OPEN-WEP match does not take over the banner. */
                const int h = !strcmp(atype, "flock") ? LV_H_FLOCK : LV_H_DRONE;
                int idx[LV_MAXF], n = 0;
                for (int i = 0; i < lv_nf; ++i) if (lv_hunt_match(h, lv_f[i])) idx[n++] = i;
                int nh = 0; for (int i = 0; i < lv_nf; ++i) if (lv_hunt_match(LV_H_HACK, lv_f[i])) ++nh;
                if (n) {
                    const LvFind &f = lv_f[idx[0]]; char nm[34]; lv_label(f, nm, sizeof nm);
                    if (h == LV_H_FLOCK) snprintf(amsg, sizeof amsg, "FLOCK CAMERA? %s %ddBm CH%u", nm, (int)f.rssi, (unsigned)f.ch);   /* NEW */
                    else snprintf(amsg, sizeof amsg, "DRONE NEARBY? %s %ddBm CH%u", nm, (int)f.rssi, (unsigned)f.ch);                /* NEW */
                } else snprintf(amsg, sizeof amsg, "(no match)");
                printf("LOGMOCK matches type=%s n=%d nf=%d hack_open_wep_matches=%d\n", atype, n, lv_nf, nh);
            }
        }
        const int off = getenv("LG_OFF") ? atoi(getenv("LG_OFF")) : 0;
        static uint16_t ban[23 * 318];
        if (alert) {
            const bool sl = lv_ls_on; if (!homealert) lv_ls_on = false;
            const uint32_t savenow = lv_now; if (getenv("LG_NOW")) lv_now = (uint32_t)strtoul(getenv("LG_NOW"), nullptr, 10);   /* reference: same clock as the subscreen frame (flash / stripe phase) */
            snprintf(lv_tk_msg, sizeof lv_tk_msg, "%s", amsg); lv_tk_alert = true; lv_tk_off = off;
            { LvTickCtx c{1, 318}; LvBand BB{ban, 1, 1, 318, 23}; lv_scene_ticker(BB, &c); }
            lv_now = savenow; lv_ls_on = sl;
            if (homealert || sub) for (int y = 1; y <= 23; ++y) memcpy(&A[y * 320 + 1], &ban[(y - 1) * 318], 318 * 2);
            printf("LOGMOCK alert mode=%s sub=%d tint=%d off=%d now=%u flash=%d msg='%s'\n", mode, (int)sub, (int)lv_cb_tint_active(), off, (unsigned)lv_now, (int)((lv_now / 350) & 1), amsg);
        } else {
            for (int y = 1; y <= 23; ++y) memcpy(&ban[(y - 1) * 318], &A[y * 320 + 1], 318 * 2);
            LvBand BB{ban, 1, 1, 318, 23};
            char msg[LV_TKLEN];
            snprintf(msg, sizeof msg, "NO THREATS - TAP SCAN   %s   HEAP %s FREE", sd, hp);
            const int w = (int)strlen(msg) * 12;
            if (sub) {
                for (int y = 4; y <= 20; ++y) for (int x = 0; x < 318; ++x) ban[(y - 1) * 318 + x] = A[4 * 320 + 10];
                const int tx = 318 + 1 - off;
                const uint32_t acc = lv_tk_alert ? 0xffffffu : LV_ACC[lv_theme];
                const uint16_t glow = lv_hex(acc), core = lv_lift(glow, 6);
                const int wave = (int)(lv_now % 480), tri = wave < 240 ? wave : 480 - wave, gk = 6 + (tri * 2) / 240;
                b_text_neon(BB, tx, 5, msg, glow, core, 2, gk);
                for (int y = 4; y <= 20; ++y) memcpy(&A[y * 320 + 1], &ban[(y - 1) * 318], 318 * 2);
            }
            printf("LOGMOCK marquee sub=%d off=%d w=%d loop_px=%d msg='%s' now=%u\n", (int)sub, off, w, 318 + w + 2, msg, (unsigned)lv_now);
        }
    }
    snprintf(p, sizeof p, "%s/%s_extraw.rgb", outd, tag); wr565(p, raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extA.rgb", outd, tag); wr565(p, A, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_extB.rgb", outd, tag); wr565(p, sub ? B : raw, 240 * 320);
    snprintf(p, sizeof p, "%s/%s_int.rgb", outd, tag); wr565(p, in, 135 * 240);
    printf("LOGMOCK ilab=%d\n", l66_nilab);
    return 0;
}
