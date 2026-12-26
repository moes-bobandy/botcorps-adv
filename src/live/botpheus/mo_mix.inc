/* v1.2.11 speed: pixel loops visit only the rows of the band being drawn (b_ylo / b_yhi); the skipped rows were clipped anyway. */
/* ==== MOCK 2026-11-13 morpheus-mix (from morpheus-towers-3 mo_looks.inc): the three pillar looks MIXED per device by threat level
 * (MO_LOOKOF[i]: HIGH -> 1 T1 code glass, MEDIUM -> 3 T3 sentinel lantern, LOW -> 2 T2 construct white light), 18 devices (WIFI + BLUETOOTH removed 2026-11-14), and the device
 * icon art replaced by crisp anti-aliased vector emblems (mo_emblem.h). The look code below is towers-3's, only switched at run time.
 * towers-3 header: three NEW pillar looks + matching folders (MO_LOOK 1 code glass, 2 construct light, 3 sentinel post).
 * Mobandy: v12 ghost glass and v13.1 lacquer/shoji both rejected; no square pane / block grid on any face; the tower body carries
 * continuously scrolling folder/file line-items (folder icon, name, size); folders far more striking (double outline, cut corners,
 * header strip + device glyph, scanline/texture, glow on the active folder, trace/shimmer on landing). Motion untouched. EX.DATA only. */
static const char *const MO3_FN[MO_N][8] = {   /* dojo-10 (Mobandy 2026-11-21): the 10 kept devices, rows verbatim from the 18-device table, EVIL TWIN in KEYFOB's slot */
    {"KICK.PKT", "DISAS.LOG", "FLOOD.SIG", "BSSID.LST", "CHAN.MAP", "PMF.DEF", "80211W.CF", "WPA3.DEF"},
    {"OPEN.NET", "WEP.KEY", "AP.LST", "CRACK.SIG", "SNIFF.LOG", "WPA2.DEF", "WPA3.DEF", "LOCK.CFG"},
    {"FLOCK.CAM", "PLATE.LOG", "SSID.SIG", "PNGUIN.ID", "FSEXT.BAT", "GPS.MAP", "KEEP.DAYS", "ASK.DEF"},
    {"DJI.UAV", "TELLO.NET", "REMOTE.ID", "SKYDIO.ID", "ANAFI.ID", "GPS.LOG", "PILOT.LOC", "REPORT.TX"},
    {"FINDMY.AD", "APPLE.4C", "TYPE12.ID", "OWNER.KEY", "UWB.PING", "SOUND.CMD", "LOST.MODE", "BAG.CHECK"},
    {"TWIN.SSID", "BSSID.A", "BSSID.B", "ENC.DIFF", "BEACON.LG", "CAPTV.PRT", "KARMA.SIG", "LOCK.DEF"},
    {"META.CAM", "ID.01AB", "ID.058E", "LED.CHK", "CLIP.MP4", "PHOTO.JPG", "BLE.ADV", "ASK.DEF"},
    {"HC05.SIG", "HC06.SIG", "RNBT.ID", "CARD.DMP", "PIN.LOG", "PUMP.LOC", "TAP.PAY", "COVER.KEY"},
    {"FLIPR.NAM", "SUBGHZ.RF", "NFC.DMP", "IR.REMOTE", "BADUSB.JS", "POPUP.SPM", "BLE.SPAM", "PATCH.DEF"},
    {"STAG.TRK", "FD5A.UUID", "FD59.UUID", "OWNER.ID", "UWB.PING", "SMART.THG", "SCAN.DEF", "RING.CMD"},
};
/* vector emblem blit: 1 px halo (contrast ink), body, detail; coverage alpha into RGB565 (mo13_px blends, field-clipped) */
static int mo_ex[MO_N], mo_ey[MO_N], mo_eS[MO_N];   /* this frame's drawn emblem rect per pillar (dump / gate) */
/* v4: opaque-UI audit. Every emblem / on-tower folder / file-line pixel goes through mo_ui_px; a pixel drawn below the pillar's own
 * alpha (fade-out while another pillar is open) would be a translucent UI pixel. Counts are printed at exit (MOUI) for the gate. */
static long mo_ui_tot, mo_ui_part; static int mo_ui_a = 256, mo_ui_cnt = 1;   /* mo_ui_cnt = 0 while the T1 code rain (not UI) borrows the 3x5 text routine */
static inline void mo_ui_px(LvBand &B, int x, int y, uint16_t c, int al) { if (mo_ui_cnt) { ++mo_ui_tot; if (al < mo_ui_a) ++mo_ui_part; } mo13_px(B, x, y, c, al); }
struct MoUiRep { ~MoUiRep() { printf("MOUI tot=%ld part=%ld\n", mo_ui_tot, mo_ui_part); fflush(stdout); } };
static MoUiRep mo_ui_rep;
static int mo_txt_oc = -1;   /* v4: 1 px opaque outline colour behind on-tower text (-1 none) */
static void mo_emb_draw(LvBand &B, int i, int x0, int y0, int S, uint32_t bc, uint32_t dc, uint32_t hc, int a, int ha, int yhi = 9999)
{
    MoEmbV E; if (!mo_emb_view(MO_EID[i], S, E)) return; S = E.S; const int H = S + 2;   /* dojo-glitch: flash table first, cache otherwise */
    if (ha > 0) { mo_ex[i] = x0; mo_ey[i] = y0; mo_eS[i] = S; }   /* only the pillar emblems (with halo) are recorded; chip / folder glyphs are not */
    const uint16_t BC = lv_hex(bc), DC = lv_hex(dc), HC = lv_hex(hc);
    const int ya = B.y0 - y0 + 1 > 0 ? B.y0 - y0 + 1 : 0, yz = B.y0 + B.h - y0 + 1;   /* v1.2.11 speed: halo rows in this band (y0-1+y in B) */
    if (ha > 0) for (int y = ya; y < H && y < yz; ++y) { if (y0 - 1 + y > yhi) break; for (int x = 0; x < H; ++x) { const bool k = mo_ev(E, E.halo, y * H + x); if (k) mo_ui_px(B, x0 - 1 + x, y0 - 1 + y, HC, a); } }   /* v4: opaque outline */
    for (int y = ya > 0 ? ya - 1 : 0; y < S && y < yz - 1; ++y) { if (y0 + y > yhi) break; for (int x = 0; x < S; ++x) { const bool kb = mo_ev(E, E.body, y * S + x), kd = mo_ev(E, E.det, y * S + x);
        if (kb) mo_ui_px(B, x0 + x, y0 + y, BC, a); if (kd) mo_ui_px(B, x0 + x, y0 + y, DC, a); } }   /* v4: binary masks, opaque */
}
static inline int mo_embS(int fw) { return fw >= 50 ? 40 : fw >= 44 ? 32 : fw >= 20 ? 16 : fw >= 12 ? 10 : fw >= 8 ? 8 : 0; }   /* v3 steps (kept for reference) */
/* v4: idle emblem as large as the face allows (face interior = fw - 1 px), in 2 px steps with hysteresis so a drifting pillar does not
 * flip sizes frame to frame; close-up 40 px. Returns 0 when the face is too narrow (< 7 px). */
static int mo_eS_last[MO_N];
static const int MO_EMB_SFIX[MO_N] = {6, 18, 10, 11, 5, 9, 9, 13, 15, 4};   /* v5e: fixed idle emblem size per tower */
static int mo_embS4(int i, int fw)
{
    if (fw >= 50) return mo_eS_last[i] = 40;
    { int S = MO_EMB_SFIX[i], lim = fw - 3; if (S > lim) S = lim < 4 ? 0 : lim; return mo_eS_last[i] = S; }   /* v5e: fixed, inset >= 1 px */
    int fit = fw - 1; if (fit > 36) fit = 36; if (fit < 6) { mo_eS_last[i] = 0; return 0; }
    int &L = mo_eS_last[i]; if (L == 40 || L == 0 || L > fit + 1 || L < fit - 3) L = fit & ~1; return L;   /* v5: shrink only when the face is 2+ px too narrow (a 1 px overhang onto the edge line is drawn over it), so a +-1 px face wobble never flips the size */
}
/* GENERATED by src/folders18.py (2026-11-14): real per-device folder + line-item text. Do not edit by hand. */
/* 2026-12-26 Dojo live folders (Mobandy: "one pillar = one device type's scan results", purely informational).
 * Each pillar is a receive-only readout of its OWN device's real finds: the same lv_hunt_match rule the HUNT bots use, over the
 * finds the firmware already stored in lv_f (DEAUTH: the passive deauth watch). No actions, no TX. Nothing seen = says NO MATCH.
 * Layout and position are the locked DOWNLOAD folders; only the folder labels, fact lines and the tap sheet text change. */
static const char *const MO_FOLD_NAME[MO_N][3] = {   /* S1 scan terminal, S2 signal, S3 always-on device blurb */
    {"DEAUTH SCAN", "DEAUTH SIGNAL", "WHAT IS DEAUTH"},
    {"HACK SCAN", "HACK SIGNAL", "WHAT IS HACK"},
    {"FLOCK SCAN", "FLOCK SIGNAL", "WHAT IS FLOCK"},
    {"DRONE SCAN", "DRONE SIGNAL", "WHAT IS DRONE"},
    {"AIR TAG SCAN", "AIR TAG SIGNAL", "WHAT IS AIR TAG"},
    {"EVIL TWIN SCAN", "EVIL TWIN SIGNAL", "WHAT IS EVIL TWIN"},
    {"META SCAN", "META SIGNAL", "WHAT IS META"},
    {"SKIMMER SCAN", "SKIMMER SIGNAL", "WHAT IS SKIMMER"},
    {"FLIPPER SCAN", "FLIPPER SIGNAL", "WHAT IS FLIPPER"},
    {"SAMSUNG SCAN", "SAMSUNG SIGNAL", "WHAT IS SAMSUNG"},
};
/* The real list: during the Dojo render lv_f holds the example pillar world (lv_hc_swap), so the real finds are read from
 * lv_hc_w there; mo_swapped (set by itw_mo_scene) says which side holds them. No copy, no new buffer. */
static bool mo_swapped = false; static int mo_job_of(int i);
static inline const LvFind *mo_rf(int &n) { if (mo_swapped) { n = lv_hc_w.nf; return lv_hc_w.f; } n = lv_nf; return lv_f; }
static inline bool mo_has_det(int i) { return i >= 0 && i < MO_N && MO_HUNT[i] >= 0; }
static inline bool mo_is_deauth(int i) { return i >= 0 && i < MO_N && MO_HUNT[i] == LV_H_DEAUTH; }
static int mo_find(int i, int q)   /* index (in the real list) of pillar i's q-th match, strongest first as lv_sort keeps it; -1 none */
{
    if (!mo_has_det(i) || mo_is_deauth(i)) return -1;
    int n; const LvFind *F = mo_rf(n);
    for (int k = 0; k < n; ++k) if (lv_hunt_match(MO_HUNT[i], F[k]) && q-- == 0) return k;
    return -1;
}
static int mo_nfound(int i) { int n = 0; while (mo_find(i, n) >= 0) ++n; return n; }
static inline const LvFind &mo_fk(int k) { int n; const LvFind *F = mo_rf(n); return F[k]; }
static uint32_t mo_seen_t(int i)   /* lv_now of the newest stored scan that held a match (0 = never seen) */
{
    if (mo_is_deauth(i)) return (lv_deauth_have && lv_deauth_n) ? lv_deauth_t : 0;
    uint32_t t = 0; for (int q = 0;; ++q) { const int k = mo_find(i, q); if (k < 0) break; const uint32_t s = lv_store_t[mo_fk(k).kind ? 1 : 0]; if (s > t) t = s; }
    return t;
}
static void mo_ago(char *o, int sz, uint32_t t)
{
    if (!t) { snprintf(o, sz, "NEVER"); return; }
    const unsigned long s = (unsigned long)((uint32_t)(lv_now - t) / 1000u);
    if (s < 60) snprintf(o, sz, "%luS AGO", s); else if (s < 3600) snprintf(o, sz, "%luM AGO", s / 60); else snprintf(o, sz, "%luH AGO", s / 3600);
}
static void mo_up(char *o, int sz, const char *s, int maxc)   /* upper-case copy, cut to maxc chars (3x5 / 5x7 fonts are caps) */
{
    int k = 0; for (; s[k] && k < maxc && k < sz - 1; ++k) { const char c = s[k]; o[k] = (c >= 'a' && c <= 'z') ? (char)(c - 32) : ((unsigned char)c < 32 || (unsigned char)c > 126 ? '?' : c); }
    o[k] = 0;
}
static void mo_scan_word(char *o, int sz, int i)   /* honest scan state for pillar i */
{
    if (lv_job != LV_J_NONE) { snprintf(o, sz, "SCANNING %s", lv_job_name(lv_job)); return; }
    char a[16];
    if (mo_is_deauth(i)) { mo_ago(a, sizeof a, lv_deauth_have ? lv_deauth_t : 0); snprintf(o, sz, "LAST WATCH %s", a); return; }
    const uint32_t t = lv_store_t[0] > lv_store_t[1] ? lv_store_t[0] : lv_store_t[1];
    mo_ago(a, sizeof a, t); snprintf(o, sz, "LAST SCAN %s", a);
}
static const char *mo_fold_stat(int i)   /* short status: footer strip + sheet */
{
    static char s[16];
    if (!mo_has_det(i)) return "NO DETECTOR";
    if (mo_is_deauth(i)) { if (lv_deauth_have && lv_deauth_n) snprintf(s, sizeof s, "%lu FRAMES", (unsigned long)lv_deauth_n); else snprintf(s, sizeof s, lv_job == LV_J_DEAUTH ? "WATCHING" : "NO MATCH"); return s; }
    const int n = mo_nfound(i);
    if (n) snprintf(s, sizeof s, "%d FOUND", n); else snprintf(s, sizeof s, lv_job != LV_J_NONE ? "SCANNING" : "NO MATCH");
    return s;
}
static bool mo_wrap_line(const char *s, int maxc, int want, char *o, int sz)   /* row 'want' of s word-wrapped to maxc chars, caps */
{
    int ln = 0; const char *p = s;
    while (*p) {
        while (*p == ' ') ++p; if (!*p) break;
        int n = 0; const char *cut = nullptr; while (p[n] && n < maxc) { if (p[n] == ' ') cut = p + n; ++n; }
        const char *end = (!p[n] || p[n] == ' ') ? p + n : (cut ? cut : p + n);
        if (ln == want) { mo_up(o, sz, p, (int)(end - p)); return true; }
        ++ln; p = end;
    }
    o[0] = 0; return false;
}
static const char *mo_fold_act(int i, int j)   /* the folder's fact line: real scan state / readout, or the device blurb (S3) */
{
    static char L[40];
    if (j == 2) { mo_wrap_line(MO_DEV[i].what, 32, 0, L, sizeof L); return L; }
    if (!mo_has_det(i)) { snprintf(L, sizeof L, "NO DETECTOR IN THIS FIRMWARE"); return L; }
    const bool dea = mo_is_deauth(i); const int n = dea ? 0 : mo_nfound(i);
    const bool seen = dea ? (lv_deauth_have && lv_deauth_n) : n > 0;
    char a[16];
    if (j == 0) {   /* the START SCAN terminal's prompt line */
        if (mo_scan_st == MO_SCAN_RUN) snprintf(L, sizeof L, "SCANNING %s%s", dea ? "DEAUTH" : lv_job_name(lv_job == LV_J_NONE ? mo_job_of(i) : lv_job), ((lv_now / 400) & 1) ? "_" : "");
        else if (mo_scan_st == MO_SCAN_DONE) { if (dea) snprintf(L, sizeof L, "WATCH DONE  %lu FRAMES", (unsigned long)(lv_deauth_have ? lv_deauth_n : 0)); else snprintf(L, sizeof L, "SCAN DONE  %d FOUND", n); }
        else if (mo_scan_st == MO_SCAN_STOP) snprintf(L, sizeof L, "SCAN STOPPED  A = START SCAN");
        else snprintf(L, sizeof L, "> A = START SCAN");
        return L;
    }
    if (!seen) { snprintf(L, sizeof L, dea && lv_job == LV_J_DEAUTH ? "WATCHING FOR DEAUTH..." : "NO MATCH - NO SIGNAL"); return L; }
    mo_ago(a, sizeof a, mo_seen_t(i));
    if (dea) snprintf(L, sizeof L, "CH %u  SEEN %s", (unsigned)lv_deauth_ch, a);
    else snprintf(L, sizeof L, "BEST %d DBM  SEEN %s", mo_fk(mo_find(i, 0)).rssi, a);
    return L;
}
static int mo_job_of(int i)   /* the receive-only radio pass that can see pillar i's device */
{
    const int h = i >= 0 && i < MO_N ? MO_HUNT[i] : -1;
    if (h < 0) return LV_J_NONE;
    if (h == LV_H_DEAUTH) return LV_J_DEAUTH;
    if (h == LV_H_HACK) return LV_J_WIFI;
    if (h == LV_H_FLOCK || h == LV_H_DRONE) return LV_J_ALL;
    return LV_J_BLE;
}
static void mo_scan_for(int i) { const int j = mo_job_of(i); if (j != LV_J_NONE && lv_job == LV_J_NONE) lv_job_start(j, -1); }   /* START SCAN: scan / watch only, no TX */
static void mo_find_line(char *o, int sz, const LvFind &f)   /* one terminal row: MAC dBm CH / company id */
{
    char m[18]; lv_macstr(f.mac, m);
    if (f.kind == LV_K_WIFI) snprintf(o, sz, "%s %d CH%u", m, f.rssi, (unsigned)f.ch);
    else if (f.mfg != 0xFFFF) snprintf(o, sz, "%s %d %04X", m, f.rssi, (unsigned)f.mfg);
    else snprintf(o, sz, "%s %d BLE", m, f.rssi);
}
static const char *const MO_FOLD_TAG[MO_N][3] = {   /* dojo-10 (Mobandy 2026-11-21): the 10 kept devices, rows verbatim from the 18-device table, EVIL TWIN in KEYFOB's slot */
    {"HIGH", "WIFI", "DO"},
    {"HIGH", "WIFI", "DO"},
    {"LOW", "WI+BT", "DO"},
    {"LOW", "WI+BT", "DO"},
    {"MED", "BLE", "DO"},
    {"HIGH", "WIFI", "DO"},
    {"MED", "BLE", "DO"},
    {"HIGH", "BT", "DO"},
    {"HIGH", "BLE", "DO"},
    {"MED", "BLE", "DO"},
};
static const char *const MO_ITEM_K[MO_N][8] = {   /* dojo-10 (Mobandy 2026-11-21): the 10 kept devices, rows verbatim from the 18-device table, EVIL TWIN in KEYFOB's slot */
    {"TYPE", "FRAME", "SUBTYPE", "DISASOC", "SIGN", "BAND", "FIX", "STD"},
    {"TYPE", "LOCK", "OR", "WEP", "SNIFF", "SAFE", "ALSO OK", "DO"},
    {"MAKER", "TYPE", "SSID", "BLE CO", "BLE NAME", "OUIS", "RISK", "DO"},
    {"TYPE", "STD", "BLE SVC", "WIFI", "SENDS", "ALSO", "RISK", "DO"},
    {"MAKER", "NET", "CO ID", "TYPE", "HAS", "ALERTS", "RISK", "DO"},
    {"TYPE", "SSID", "BSSIDS", "LOCK", "LURE", "RISK", "USE", "DO"},
    {"MAKER", "BRAND", "ALSO", "SVC", "CAM", "LED", "RISK", "DO"},
    {"TYPE", "MOD 1", "MOD 2", "MOD 3", "MOD 4", "SPP", "RISK", "DO"},
    {"RADIO", "ALSO", "RFID", "SVC", "CO ID", "OUI", "RISK", "DO"},
    {"MAKER", "NET", "SVC", "ALSO", "PLUS", "RISK", "APP", "DO"},
};
static const char *const MO_ITEM_V[MO_N][8] = {   /* dojo-10 (Mobandy 2026-11-21): the 10 kept devices, rows verbatim from the 18-device table, EVIL TWIN in KEYFOB's slot */
    {"ATTACK", "DEAUTH", "12", "10", "BURST", "2.4 GHZ", "PMF", "802.11W"},
    {"AP", "OPEN", "WEP", "BROKEN", "EASY", "WPA3", "WPA2", "VPN"},
    {"FLOCK", "ALPR CAM", "FLOCK-", "09C8", "PENGUIN", "49", "TRACKED", "ASK CITY"},
    {"UAS", "F3411", "FFFA", "VEND IE", "SERIAL", "OP LOC", "FILMING", "REPORT"},
    {"APPLE", "FIND MY", "004C", "12", "UWB+NFC", "IOS+AND", "STALKING", "PULL BAT"},
    {"ROGUE AP", "SAME", "TWO", "DIFFERS", "PORTAL", "PHISHING", "VPN", "FORGET"},
    {"META", "RAY-BAN", "SNAP", "FD5F", "PHO+VID", "CAPTURE", "FILMING", "ASK"},
    {"SKIMMER", "HC-05", "HC-06", "RN42", "BT04-A", "1101", "CARD", "TAP PAY"},
    {"SUB-GHZ", "NFC+IR", "125KHZ", "3081", "0E29", "0CFA22", "CLONING", "UPDATE"},
    {"SAMSUNG", "ST FIND", "FD5A", "FD59", "UWB", "TRACKING", "SMARTTH.", "SCAN"},
};
static void mo3_size(const char *nm, char *out) { unsigned h = 7; for (const char *q = nm; *q; ++q) h = h * 31 + (unsigned char)*q; const int k = 6 + (int)(h % 94); snprintf(out, 12, "%d.%dKB", k / 10, k % 10); }
static const uint32_t MO_EMB_COL[MO_N] = {0x3dcccc, 0xace600, 0xccc35c, 0xff0055, 0x26ffc9, 0xff00aa, 0x00ff6a, 0xffd400, 0x0080ff, 0x0000ff};   /* v5: per-device emblem colour (src/emb_colors.py) */
static const uint32_t MO_EMB_DET[MO_N] = {0x1c120c, 0x1c120c, 0x1c120c, 0xffffff, 0x1c120c, 0xffffff, 0x1c120c, 0x1c120c, 0xffffff, 0xffffff};
static inline int mo3_cl(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline uint16_t mo3_mx(uint32_t a, uint32_t b, float u) { const int k = (int)lv_lroundf((u < 0 ? 0 : u > 1 ? 1 : u) * 64); return lv_mix(lv_hex(a), lv_hex(b), k, 64); }
/* clipped 3x5 text (rows ylo..yhi, columns <= xhi), soft fade over the window's top / bottom 4 rows */
static void mo3_t35(LvBand &B, int x, int y, const char *s, uint16_t c, int a, int ylo, int yhi, int xhi)
{
    for (; *s; ++s, x += 4) { if (x + 2 > xhi) break; int ch = (uint8_t)*s; if (ch < 0x20 || ch > 0x7e) ch = '?'; const uint16_t g = LV_F35[ch - 0x20];
        for (int k = 0; k < 15; ++k) if (g >> (14 - k) & 1) { const int yy = y + k / 3; if (yy < ylo || yy > yhi) continue;
            if (mo_txt_oc >= 0) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) { const int oy = yy + dy; if (oy < ylo || oy > yhi) continue;
                const int r2 = k / 3 + dy, c2 = k % 3 + dx; if (r2 >= 0 && r2 < 5 && c2 >= 0 && c2 < 3 && (g >> (14 - (r2 * 3 + c2)) & 1)) continue; mo_ui_px(B, x + c2, oy, lv_hex((uint32_t)mo_txt_oc), a); }
            mo_ui_px(B, x + k % 3, yy, c, a); } }   /* v4: hard clip, opaque (was a 4-row alpha fade) */
}
static void mo3_pxc(LvBand &B, int x, int y, uint16_t c, int a, int ylo, int yhi) { if (y < ylo || y > yhi) return; mo_ui_px(B, x, y, c, a); }   /* v4: hard clip, opaque */
static void mo3_fold5(LvBand &B, int x, int y, uint16_t c, int a, int ylo, int yhi)   /* 5x4 folder glyph: tab + box */
{
    static const char *const F[4] = {"##...", "#####", "#...#", "#####"};
    for (int r = 0; r < 4; ++r) for (int k = 0; k < 5; ++k) if (F[r][k] == '#') mo3_pxc(B, x + k, y + r, c, a, ylo, yhi);
}
/* the scrolling file list INSIDE the pillar body: rows rise continuously (whole-pixel steps, no blur) */
static void mo3_files(LvBand &B, int i, int x0, int x1, int ylo, int yhi, uint16_t ic, uint16_t tc, uint16_t sc, int a, float speed)
{
    if (yhi - ylo < 6 || x1 - x0 < 3) return;
    if (!b_yhit(B, ylo - 1, yhi + 1)) return;   /* v1.2.11 speed: every pixel is clipped to ylo..yhi (+1 outline) */
    if (x1 < B.x0 || x0 >= B.x0 + B.w) return;   /* v1.2.34 dojo-lag: the list is wholly outside this band (writes already clipped) */
    const int fw = x1 - x0 + 1, rowh = fw >= 40 ? 15 : fw >= 22 ? 8 : 4;
    const int pos = (int)(lv_now / 1000.0f * speed) + MO_EID[i] * 37, base = pos / rowh, frac = pos % rowh;
    for (int k = 0;; ++k) { const int y = ylo + 2 - frac + k * rowh; if (y > yhi) break; const int e = (base + k) % 8; const char *nm = MO_ITEM_K[i][e];   /* real KEY (was a made-up file name) */
        if (y + rowh < ylo) continue;
        if (!b_yhit(B, y - 1, y + rowh)) continue;   /* v1.2.11 speed: a row draws only y-1 .. y+12 (outline incl.) */
        if (rowh == 15) { mo3_fold5(B, x0 + 2, y, ic, a, ylo, yhi); mo3_t35(B, x0 + 9, y, nm, tc, a, ylo, yhi, x1);
            char sz[12]; snprintf(sz, sizeof sz, "%s", MO_ITEM_V[i][e]); mo3_t35(B, x0 + 9, y + 7, sz, sc, a, ylo, yhi, x1);   /* real VALUE (was a fake KB size) */
            const int bw = x1 - (x0 + 9 + lv_w35(sz) + 3) - 1, fl = bw * (int)((7 + e * 13 + MO_EID[i] * 5) % 10 + 1) / 10;   /* a tiny transfer bar per file */
            for (int q = 0; q < bw; ++q) if (q < fl || (q & 1) == 0) mo3_pxc(B, x0 + 9 + lv_w35(sz) + 3 + q, y + 9, q < fl ? ic : sc, a, ylo, yhi); }   /* v4: opaque (unfilled = dotted, was 1/3 alpha) */
        else if (rowh == 8) { mo3_fold5(B, x0 + 1, y, ic, a, ylo, yhi); mo3_t35(B, x0 + 8, y, MO_ITEM_V[i][e], tc, a, ylo, yhi, x1); }   /* one-line rows: the VALUE (the fact) */
        else { mo3_pxc(B, x0, y, ic, a, ylo, yhi); mo3_pxc(B, x0 + 1, y, ic, a, ylo, yhi); mo3_pxc(B, x0, y + 1, ic, a, ylo, yhi); mo3_pxc(B, x0 + 1, y + 1, ic, a, ylo, yhi);
            const int L = mo3_cl((int)strlen(nm) * (fw - 3) / 10, 1, fw - 3); for (int q = 0; q < L; ++q) mo3_pxc(B, x0 + 3 + q, y + 1, tc, a, ylo, yhi); } }
}
/* device icon with a per-look ink map; S = 8 / 16 / 32 (integer nearest-neighbour) */
static void mo3_icon(LvBand &B, int i, int x0, int y0, int S, uint32_t ck, uint32_t cb, uint32_t cc, int ak, int ab, int yhi = 9999)
{
    for (int y = 0; y < S; ++y) { if (y0 + y > yhi) break; for (int x = 0; x < S; ++x) { const int r = y * 16 / S, c = x * 16 / S; char ch;
        if (MO_ICON[i] < 0) { const char d = MO_DEAUTH[r * 12 / 16][c * 12 / 16]; ch = d == '.' ? '.' : d == 'c' ? 'c' : 'k'; } else ch = LV_ICON_ART[MO_ICON[i]][r][c];
        if (ch == '.') continue; if (ch == 'k') mo13_px(B, x0 + x, y0 + y, lv_hex(ck), ak); else if (ch == 'c') mo13_px(B, x0 + x, y0 + y, lv_hex(cc), ak); else mo13_px(B, x0 + x, y0 + y, lv_hex(cb), ab); } }
}
static void mo3_glow_icon(LvBand &B, int i, int x0, int y0, int S, uint32_t g, int a)   /* 1 px soft bloom round the icon silhouette */
{
    for (int y = -1; y <= S; ++y) for (int x = -1; x <= S; ++x) { int n = 0;
        for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) { const int yy = y + dy, xx = x + dx; if (yy < 0 || xx < 0 || yy >= S || xx >= S) continue;
            const int r = yy * 16 / S, c = xx * 16 / S; const char ch = MO_ICON[i] < 0 ? MO_DEAUTH[r * 12 / 16][c * 12 / 16] : LV_ICON_ART[MO_ICON[i]][r][c]; n += ch != '.'; }
        if (n) mo13_px(B, x0 + x, y0 + y, lv_hex(g), a * (n > 4 ? 4 : n) / 4); }
}
static void mo3_shadow(LvBand &B, int x0, int x1, int yb, uint32_t c, int a)   /* soft contact shadow on the tatami */
{
    if (!b_yhit(B, yb + 1, yb + 3)) return;   /* v1.2.11 speed */
    for (int r = 1; r <= 3; ++r) { const int ext = 1 + r; const int k = a * (4 - r) / 4;
        for (int x = x0 - ext; x <= x1 + ext + 2; ++x) { const int ed = x < x0 ? x0 - x : x > x1 + 2 ? x - x1 - 2 : 0; mo13_px(B, x, yb + r, lv_hex(c), k * (ext + 1 - ed) / (ext + 1)); } }
}

#ifndef MO_BODY
#define MO_BODY 0
#endif
#ifndef MO_DOJO_SCANFILL
#define MO_DOJO_SCANFILL 0
#endif
static inline uint32_t mo_tc(int i) { const int th = MO_THREAT[i]; return th == 0 ? 0xff385c : th == 1 ? 0xffb000 : 0x30ff90; }   /* threat colour */
static inline float mo_sig(int i) { int l = mo_db(i) + 100; if (l < 4) l = 4; if (l > 60) l = 60; return (l - 4) / 56.0f; }   /* example signal 0..1 (lv_rd_level) */
static inline uint32_t mo_mixc(uint32_t a, uint32_t b, float t) { if (t < 0) t = 0; if (t > 1) t = 1; uint32_t o = 0;
    for (int sh = 0; sh <= 16; sh += 8) { const int ca = (a >> sh) & 255, cb = (b >> sh) & 255; o |= (uint32_t)(ca + (cb - ca) * t + 0.5f) << sh; } return o; }
/* three-stop horizontal shading: lit (left) -> mid -> shadow (right), plus a gentle darkening toward the base */
static inline uint32_t mo_shade3(uint32_t lit, uint32_t mid, uint32_t dk, float u, float v) {
    const uint32_t c = u < 0.35f ? mo_mixc(lit, mid, u / 0.35f) : mo_mixc(mid, dk, (u - 0.35f) / 0.65f); return mo_mixc(c, dk, v * 0.22f); }
static inline uint32_t mo_bcol(int i) {   /* the body base colour per look */
    return MO_BODY == 4 ? 0xe0b040 : MO_BODY == 5 ? MO_EMB_COL[i] : 0xf2e6d0; }
/* perf-all r2: the rows where mo11_tower_fx's MO_BODY 5 front body (below) writes every pixel x0..x1 opaque (a >= 256 in mo11_bl):
 * the same row range, field clip (mo13_px), scene clip (mo_bl) and alpha it uses. false = not opaque / not this body. */
/* perf-all r2: == lv_hex(mo_mixc(a, b, t)) for an already-clamped t: the same per-channel float expression, unrolled, packed straight to RGB565 */
static inline uint16_t mo_mixc_hex(uint32_t a, uint32_t b, float t)
{
    const int a0 = a & 255, b0 = b & 255, a1 = (a >> 8) & 255, b1 = (b >> 8) & 255, a2 = (a >> 16) & 255, b2 = (b >> 16) & 255;
    const uint32_t c0 = (uint32_t)(a0 + (b0 - a0) * t + 0.5f), c1 = (uint32_t)(a1 + (b1 - a1) * t + 0.5f), c2 = (uint32_t)(a2 + (b2 - a2) * t + 0.5f);
    return lv_rgb((uint8_t)c2, (uint8_t)c1, (uint8_t)c0);
}
static uint16_t mo_bm;   /* perf-all r2: body-row blend memo value */
/* mock 2026-12-01: feed lv_scene_radar's existing face/edge path the pillar's MO_EMB_COL (and a lit accent edge). */
static void mo11_scanfill_ink(const LvTower &T, uint16_t &face, uint16_t &edge, int br)
{
    const int i = T.i; uint32_t col = (i >= 0 && i < MO_N) ? MO_EMB_COL[i] : (uint32_t)MO11_LAQ;
#if MO_DOJO_TOWER_LOOK
    if (i == itw_mo_sel && itw_mo_sel >= 0) {   /* mock 2026-12-02: the open colored tower changes with scan state */
        if (mo_scan_st == MO_SCAN_RUN) {
            const float w = 0.22f + 0.38f * (0.5f + 0.5f * sinf((float)(int)(lv_now - mo_scan_t0) / 140.0f));
            col = mo_mixc(col, 0xffffff, w);
        } else if (mo_scan_st == MO_SCAN_STOP) col = mo_mixc(col, 0x000000, 0.45f);
        else if (mo_scan_st == MO_SCAN_DONE) col = mo_mixc(col, 0xa0ff60, 0.35f);
    }
#endif
    face = lv_hex(col);
    const uint16_t e_lo = lv_hex(mo_mixc(col, 0x000000, 0.25f)), e_hi = lv_hex(mo_mixc(col, 0xffffff, 0.50f));
    edge = lv_mix(e_lo, e_hi, br, 8);
    if (i == itw_mo_sel) {
#if MO_DOJO_TOWER_LOOK
        if (mo_scan_st == MO_SCAN_RUN) edge = lv_hex(mo_mixc(col, 0xffffff, 0.80f));
        else if (mo_scan_st == MO_SCAN_DONE) edge = lv_hex(0xd8ff6a);
        else if (mo_scan_st == MO_SCAN_STOP) edge = lv_hex(mo_mixc(col, 0xffffff, 0.25f));
        else
#endif
        edge = lv_hex(mo_mixc(col, 0xffffff, 0.60f));
    }
    else if (mo_closing && i == mo_last) { const float p = mo12_p(i); if (p > 0) edge = lv_mix(edge, lv_hex(mo_mixc(col, 0xffffff, 0.60f)), (int)(256 * p), 256); }
}
/* stained-glass emblem set into the face: translucent panes in the pillar colours, lead came, glass sheen. Never a solid plate. */
/* stained-glass emblem set into the face: translucent panes in the pillar colours, dark lead came, glass sheen. Never a solid plate. */
static void mo_emb_glass(LvBand &B, int i, int x0, int y0, int S, int a, int yhi)
{
    MoEmbV E; if (!mo_emb_view(MO_EID[i], S, E)) return; S = E.S; const int H = S + 2;
    const uint32_t bc = MO_EMB_COL[i], dc = MO_EMB_DET[i];
    const uint32_t lead = mo_mixc(bc, 0x000000, 0.78f), lip = mo_mixc(bc, 0xffffff, 0.50f);
    const int ya = B.y0 - y0 + 1 > 0 ? B.y0 - y0 + 1 : 0, yz = B.y0 + B.h - y0 + 1;
    auto hit = [&](int x, int y) -> int {   /* 0 empty, 1 body, 2 detail */
        if (x < 0 || y < 0 || x >= S || y >= S) return 0;
        if (mo_ev(E, E.det, y * S + x)) return 2;
        if (mo_ev(E, E.body, y * S + x)) return 1;
        return 0; };
    /* 1 px recessed lip around the emblem (perimeter only — interior stays the tower/rain) */
    { const int xa = x0 - 1, xb = x0 + S, ya2 = y0 - 1, yb2 = y0 + S;
      for (int x = xa; x <= xb; ++x) {
          if (ya2 <= yhi) mo13_px(B, x, ya2, lv_hex(lip), a * 130 / 256);
          if (yb2 <= yhi) mo13_px(B, x, yb2, lv_hex(lead), a * 150 / 256); }
      for (int y = ya2 + 1; y <= yb2 - 1; ++y) {
          if (y > yhi) break;
          mo13_px(B, xa, y, lv_hex(lip), a * 130 / 256);
          mo13_px(B, xb, y, lv_hex(lead), a * 150 / 256); } }
    /* lead came from the halo: dark, readable at small sizes, still a blend so the tower shows at the edge */
    if (a > 0) for (int y = ya; y < H && y < yz; ++y) { if (y0 - 1 + y > yhi) break;
        for (int x = 0; x < H; ++x) {
            if (!mo_ev(E, E.halo, y * H + x)) continue;
            const int gx = x0 - 1 + x, gy = y0 - 1 + y;
            const bool hi = (x + y) <= (H * 2 / 5);
            mo13_px(B, gx, gy, lv_hex(hi ? mo_mixc(lead, 0xffffff, 0.18f) : lead), a * 220 / 256); } }
    /* coloured glass panes: same hues as the pillar, a step darker than the scan-fill so the logo reads, always < opaque */
    for (int y = ya > 0 ? ya - 1 : 0; y < S && y < yz - 1; ++y) { if (y0 + y > yhi) break;
        for (int x = 0; x < S; ++x) {
            const int k = hit(x, y); if (!k) continue;
            uint32_t c = k == 2 ? dc : mo_mixc(bc, 0x000000, 0.18f);
            const float u = S > 1 ? x / (float)(S - 1) : 0.0f;
            c = mo_mixc(c, 0xffffff, u < 0.30f ? 0.22f * (1.0f - u / 0.30f) : 0.0f);
            const int sh = x + y - S; if (sh >= -1 && sh <= 1) c = mo_mixc(c, 0xffffff, 0.42f);
            const bool rim = !hit(x - 1, y) || !hit(x, y - 1);
            if (rim) c = mo_mixc(c, 0xffffff, 0.18f);
            int ga = a * (k == 2 ? 190 : 205) / 256; if (ga > 220) ga = 220;
            mo13_px(B, x0 + x, y0 + y, lv_hex(c), ga); } }
}
static bool mo11_body_rows(const LvTower &T, int &ra, int &rb)
{
#if MO_DOJO_SCANFILL
    (void)T; (void)ra; (void)rb; return false;   /* let lv_scene_radar's b_blend face fill run; no opaque enamel overpaint */
#elif MO_BODY == 5
    const int i = T.i; if (i < 0 || i >= MO_N) return false;
    const bool open = i == itw_mo_sel || (mo_closing && i == mo_last);
    const int a = open ? 256 : mo11_fade(); if (a < 256) return false;
    const int x0 = T.x0, x1 = T.x1, yt = T.yt, yb = T.yb; if (x1 - x0 < 2) return false;
    const int yv = yb < 246 || !open ? yb : 246;
    ra = yt; if (ra < LV_RD_Y0 + 1) ra = LV_RD_Y0 + 1; if (ra < mo_cy0) ra = mo_cy0;
    rb = yv; if (rb > LV_RD_Y1) rb = LV_RD_Y1;
    return ra <= rb;
#else
    (void)T; (void)ra; (void)rb; return false;
#endif
}
static void mo11_tower_fx(LvBand &B, const LvTower &T)
{
    const int i = T.i; if (i < 0 || i >= MO_N) return;
    const bool open = i == itw_mo_sel || (mo_closing && i == mo_last); const float cp = open ? mo12_p(i) : 0.0f;
    const int a = open ? 256 : mo11_fade();
    const int x0 = T.x0, x1 = T.x1, yt = T.yt, yb = T.yb, fw = x1 - x0; if (fw < 2) return;
    const float kd = 1.0f + 1.0f * cp;
    const int bx0 = x0 + (int)lv_lroundf((T.bx0 - x0) * kd), bx1 = x1 + (int)lv_lroundf((T.bx1 - x1) * kd), byt = yt + (int)lv_lroundf((T.byt - yt) * kd), byb = yb + (int)lv_lroundf((T.byb - yb) * kd);
    const float t = lv_now / 1000.0f;
    const int yv = yb < 246 || !open ? yb : 246;   /* visible bottom of the body (the open panel covers 247..) */
    /* v1.2.34 dojo-lag: skip this pillar when its cap, sides, front and contact shadow all miss the band (writes already clip). 16 px pad covers mo3_shadow (x1+6, yb+3) and side-face overhang. */
    { int xa = x0 < bx0 ? x0 : bx0, xb = x1 > bx1 ? x1 : bx1, ya = yt < byt ? yt : byt, yb2 = yv > byb ? yv : byb; if (yb > yb2) yb2 = yb;
      if (xb + 16 < B.x0 || xa - 16 >= B.x0 + B.w || yb2 + 16 < B.y0 || ya - 16 >= B.y0 + B.h) return; }
    const int S = mo_embS4(i, fw); mo_ui_a = a;
    const int L = MO_BODY >= 4 ? 3 : (MO_LOOKOF[i] == 1 ? 1 : 3);   /* towers3c: all 18 take the new body; MO_LOOKOF still picks the height group */   /* v5d: the 5 HIGH towers = T1 black Matrix code glass, the other 13 = see-through wood (T3) */
    if (L == 1) {
    /* ===== T1 MATRIX CODE GLASS: smoked green-black glass, falling code inside, hologram device in the core, glowing edges ===== */
    if (cp < 0.3f) mo3_shadow(B, x0, x1, yb, 0x1e2a20, a * 90 / 256);
    /* v4: no soft outer glow (it muddied the edges) */
    auto side = [&](int xf, int xbk) { const int dir = xbk > xf ? 1 : -1, n = abs(xbk - xf); if (n < 1) return;
        for (int s = 0; s <= n; ++s) { const int x = xf + dir * s; const float u = s / (float)n; const int top = (int)lv_lroundf(yt + (byt - yt) * u), bot = (int)lv_lroundf(yb + (byb - yb) * u);
            for (int y = b_ylo(B, top); y <= b_yhi(B, bot); ++y) mo13_px(B, x, y, mo3_mx(0x05160d, 0x000201, u * 0.7f + 0.3f * (y - top) / (float)(bot - top + 1)), a);
            if (s % 3 == 1) { const int hd = top + (int)fmodf(t * (22 + (x * 7) % 17) + x * 13, (float)(bot - top + 18)); for (int q = 0; q < 10; ++q) { const int y = hd - q; if (y >= top && y <= bot) mo13_px(B, x, y, lv_hex(q ? MO11_G : MO11_GH), a * (q ? 120 - q * 10 : 200) / 256); } } }
        mo13_line(B, xbk, byt, xbk, byb, lv_hex(0x0a6a30), a); mo13_line(B, xf, yt, xbk, byt, lv_hex(MO11_GH), a); };
    if (bx1 > x1) side(x1, bx1);
    if (bx0 < x0) side(x0, bx0);
    if (byt < yt) { const float X[4] = {(float)x0, (float)bx0, (float)bx1, (float)x1}, Y[4] = {(float)yt, (float)byt, (float)byt, (float)yt}; mo_quad(B, X, Y, lv_hex(0x1a5a34), a); mo13_line(B, bx0, byt, bx1, byt, lv_hex(MO11_GH), a); }
    /* front glass: smooth vertical ramp + a soft vertical reflection band */
    for (int y = b_ylo(B, yt); y <= b_yhi(B, yv); ++y) { const float v = (y - yt) / (float)(yb - yt + 1); const uint16_t base = mo3_mx(0x03120a, 0x000201, v);
        const int hx = x0 + 1 + fw / 5; for (int x = x0; x <= x1; ++x) mo13_px(B, x, y, x == hx ? mo3_mx(0x03120a, 0x3a8a58, 0.45f - 0.3f * v) : base, a); }   /* v4: opaque glass + one crisp highlight column */
    const bool big = fw >= 40;
    /* v5e: Matrix rain = lv_radar.h's CYD code streaks (field rain law, same constants + colours), mapped into this tower's face */
    { const int W_ = fw - 3, H_ = yv - yt - 1, ns = fw >= 40 ? 18 : (fw / 2 > 3 ? fw / 2 : 3);   /* v5f: denser */
      if (W_ > 0 && H_ > 4) for (int s_ = 0; s_ < ns; ++s_) {
        const int x = x0 + 2 + (s_ * 53 + 17 + MO_EID[i] * 7) % W_, len = 10 + (s_ * 7) % 18, sp = 40 + (s_ * 29) % 70;
        const int head = yt + 1 + (int)(lv_now / 1000.0f * sp + s_ * 37 + MO_EID[i] * 11) % (H_ + len);
        for (int k = 0; k < len; ++k) { const int y = head - k; if (y > yt && y < yv) mo13_px(B, x, y, lv_hex(k < 2 ? 0xd8ffe6 : k < len / 2 ? 0x10d858 : 0x00a83c), k < len / 2 ? a : a * (8 - (k - len / 2) * 7 / (len - len / 2)) / 8); } } }   /* v5f: bright head + continuous fading trail */
    /* hologram device in the core */
    const int iy = yt + (S >= 32 ? 6 : 3);   /* v4: no bob */
    if (S) { const int ix = x0 + 1 + (fw - 1 - S) / 2; mo_emb_draw(B, i, ix, iy, S, MO_EMB_COL[i], MO_EMB_DET[i], 0x010805, a, a); }
    else if (fw >= 5) { const int gx = (x0 + x1) / 2 - 1; for (int r = 0; r < 5; ++r) for (int c = 0; c < 3; ++c) if (MO13_GLY[MO_KIND[i]][r][c] == '#') mo13_px(B, gx + c, yt + 3 + r, lv_hex(0xc8ffdc), a); }
    /* the file list window */
    const int ly0 = (S ? iy + S + (big ? 17 : 3) : yt + 10), ly1 = yv - (big ? 4 : 2);
    if (big) { for (int y = ly0 - 3; y <= ly1 + 1; ++y) mo13_span(B, y, x0 + 2, x1 - 2, lv_hex(0x010604), a);
        mo13_line(B, x0 + 2, ly0 - 4, x1 - 2, ly0 - 4, lv_hex(MO11_GH), a); mo3_t35(B, x0 + 3, ly0 - 11, "FILES", lv_hex(MO11_GH), a, 0, 999, x1);
        { char n[8]; snprintf(n, sizeof n, "%d", 8); mo3_t35(B, x1 - 5, ly0 - 11, n, lv_hex(0x5ac080), a, 0, 999, x1); } }
    mo_txt_oc = 0x010805; mo3_files(B, i, x0 + 2, x1 - 2, ly0, ly1, lv_hex(MO11_GH), lv_hex(big ? 0xd8ffe6 : 0x7dffb0), lv_hex(0x5ac080), a, big ? 9.0f : 6.0f); mo_txt_oc = -1;
    /* glowing edges */
    mo13_line(B, x0, yt, x0, yv, lv_hex(0x7dffb0), a); mo13_line(B, x1, yt, x1, yv, lv_hex(MO11_GH), a); mo13_line(B, x0, yt, x1, yt, lv_hex(0xd8ffe6), a); mo13_line(B, x0, yb, x1, yb, lv_hex(0x0a6a30), a);
    if (S) mo_emb_draw(B, i, x0 + 1 + (fw - 1 - S) / 2, iy, S, MO_EMB_COL[i], MO_EMB_DET[i], 0x010805, a, a);   /* v4: emblem on top of the edges */
    } else if (L == 2) {
    /* ===== T2 CONSTRUCT WHITE LIGHT: luminous white slab, soft shadow, crisp green wire edges, floating green emblem ===== */
    if (cp < 0.3f) mo3_shadow(B, x0, x1, yb, 0x5a5448, a * 120 / 256);   /* v4: no soft white outer glow */
    auto side = [&](int xf, int xbk) { const int dir = xbk > xf ? 1 : -1, n = abs(xbk - xf); if (n < 1) return;
        for (int s = 0; s <= n; ++s) { const int x = xf + dir * s; const float u = s / (float)n; const int top = (int)lv_lroundf(yt + (byt - yt) * u), bot = (int)lv_lroundf(yb + (byb - yb) * u);
            for (int y = b_ylo(B, top); y <= b_yhi(B, bot); ++y) mo13_px(B, x, y, lv_hex(0xc4ccc8), a * 150 / 256); }   /* v4: see-through side */
        mo13_line(B, xbk, byt, xbk, byb, lv_hex(MO11_G), a); mo13_line(B, xf, yt, xbk, byt, lv_hex(MO11_G), a); mo13_line(B, xf, yb, xbk, byb, lv_hex(0x5a8a6a), a); };
    if (bx1 > x1) side(x1, bx1);
    if (bx0 < x0) side(x0, bx0);
    if (byt < yt) { const float X[4] = {(float)x0, (float)bx0, (float)bx1, (float)x1}, Y[4] = {(float)yt, (float)byt, (float)byt, (float)yt}; mo_quad(B, X, Y, lv_hex(0xffffff), a * 170 / 256); mo13_line(B, bx0, byt, bx1, byt, lv_hex(MO11_G), a); }
    for (int y = b_ylo(B, yt); y <= b_yhi(B, yv); ++y) mo13_span(B, y, x0, x1, lv_hex(0xf4f8f6), a * 120 / 256);   /* v4: SEE-THROUGH white light front (~47%), flat = crisp; the room / pillars behind show through */
    /* v4: the soft rising light band removed (alpha shimmer) */
    const bool big = fw >= 40;
    const int iy = yt + (S >= 32 ? 7 : 3);   /* v4: no bob */
    if (S) { const int ix = x0 + 1 + (fw - 1 - S) / 2;
        if (S >= 32) { const float cx = ix + S / 2.0f - 0.5f, cy = iy + S / 2.0f - 0.5f, R = S * 0.5f + (S >= 32 ? 5 : 2);   /* thin green orbit ring under the emblem */
            for (int k = 0; k < 160; ++k) { const float th = k * 6.2832f / 160; mo13_px(B, (int)lv_lroundf(cx + R * cosf(th)), (int)lv_lroundf(cy + R * 0.32f * sinf(th) + S * 0.5f + 1), lv_hex(MO11_G), a * 150 / 256); } }
        mo_emb_draw(B, i, ix, iy, S, 0x005a20, 0x00b843, 0xffffff, a, a); }
    else if (fw >= 5) { const int gx = (x0 + x1) / 2 - 1; for (int r = 0; r < 5; ++r) for (int c = 0; c < 3; ++c) if (MO13_GLY[MO_KIND[i]][r][c] == '#') mo13_px(B, gx + c, yt + 3 + r, lv_hex(MO11_G), a); }
    const int ly0 = (S ? iy + S + (big ? 12 : 4) : yt + 10), ly1 = yv - (big ? 4 : 2);
    if (big) mo13_line(B, x0 + 3, ly0 - 5, x1 - 3, ly0 - 5, lv_hex(MO11_G), a);
    mo_txt_oc = 0xffffff; mo3_files(B, i, x0 + 2, x1 - 2, ly0, ly1, lv_hex(0x008a32), lv_hex(0x1e2a24), lv_hex(0x2e4a3a), a, big ? 9.0f : 6.0f); mo_txt_oc = -1;   /* v4: dark text, white outline, opaque */
    mo13_line(B, x0, yt, x0, yv, lv_hex(MO11_G), a); mo13_line(B, x1, yt, x1, yv, lv_hex(MO11_G), a); mo13_line(B, x0, yt, x1, yt, lv_hex(MO11_GH), a); mo13_line(B, x0, yb, x1, yb, lv_hex(MO11_G), a);
    if (S) mo_emb_draw(B, i, x0 + 1 + (fw - 1 - S) / 2, iy, S, 0x005a20, 0x00b843, 0xffffff, a, a);   /* v4: emblem on top of the edges */
    } else {
    /* ===== T3 SEE-THROUGH WOOD (2026-11-14): translucent wood glass (grain + warm tone, the room shows through), thin brass bands,
     * the device emblem and the scrolling file line-items inside the pillar, green trim. Geometry / emblem sizes / file list as before. ===== */
    if (cp < 0.3f) mo3_shadow(B, x0, x1, yb, 0x2a2118, a * 80 / 256);
    const int bh = fw >= 40 ? 4 : fw >= 14 ? 2 : 1;   /* thin brass band height */
    const int bt0 = yt + (fw >= 40 ? 4 : 2), bb0 = yb - (fw >= 40 ? 10 : 3) - bh;
    auto brass = [&](int k, int n) -> uint16_t { const float v = k / (float)(n > 1 ? n - 1 : 1); return v < 0.35f ? mo3_mx(0xfff0b0, 0xd8aa52, v / 0.35f) : mo3_mx(0xd8aa52, 0x6a4a18, (v - 0.35f) / 0.65f); };
    auto grain = [&](int x, int y, float u) -> uint16_t {   /* wood grain: wavy vertical figure, light / dark streaks */
        const float g = sinf((x - x0) * (fw >= 40 ? 0.55f : 1.3f) + 1.6f * sinf(y * 0.11f + MO_EID[i] * 1.3f) + MO_EID[i]);
        (void)u; return lv_hex(g > 0.15f ? 0x8a5428 : 0x4a2a12); };   /* v4: two-tone grain (crisp streaks, no ramp) */
    auto side = [&](int xf, int xbk) { const int dir = xbk > xf ? 1 : -1, n = abs(xbk - xf); if (n < 1) return;
        for (int s = 0; s <= n; ++s) { const int x = xf + dir * s; const float u = s / (float)n; const int top = (int)lv_lroundf(yt + (byt - yt) * u), bot = (int)lv_lroundf(yb + (byb - yb) * u);
            if (x < B.x0 || x >= B.x0 + B.w || bot < B.y0 || top >= B.y0 + B.h) continue;   /* v1.2.10 speed: column outside this band (mo13_px would clip every pixel) */
            const uint16_t sc = MO_BODY == 4 ? lv_hex(mo_mixc(0xa8741c, 0x5a3a0c, u)) : MO_BODY == 5 ? lv_hex(mo_mixc(mo_mixc(MO_EMB_COL[i], 0x000000, 0.45f), mo_mixc(MO_EMB_COL[i], 0x000000, 0.7f), u)) : MO_BODY == 6 ? lv_hex(mo_mixc(0xb01c26, 0x5a0a10, u)) : mo3_mx(0x6a4020, 0x2a160a, u);   /* v1.2.10 speed: depends on the column only (same value as before) */
            for (int y = b_ylo(B, top); y <= b_yhi(B, bot); ++y) mo13_px(B, x, y, sc, a); }   /* v5e: solid side; towers3b: shaded side */
        mo13_line(B, xbk, byt, xbk, byb, lv_hex(MO_BODY == 0 ? 0x8a5a2a : MO_BODY == 4 ? 0x3a2406 : MO_BODY == 5 ? mo_mixc(MO_EMB_COL[i], 0x000000, 0.8f) : 0x3a0408), MO_BODY ? a : a * 200 / 256); mo13_line(B, xf, yt, xbk, byt, lv_hex(MO_BODY == 0 ? 0xd8aa52 : MO_BODY == 4 ? 0xfff4c0 : MO_BODY == 5 ? mo_mixc(MO_EMB_COL[i], 0xffffff, 0.5f) : 0xff6a6a), a); };
    if (bx1 > x1) side(x1, bx1);
    if (bx0 < x0) side(x0, bx0);
    if (byt < yt) { const float X[4] = {(float)x0, (float)bx0, (float)bx1, (float)x1}, Y[4] = {(float)yt, (float)byt, (float)byt, (float)yt}; mo_quad(B, X, Y, lv_hex(MO_BODY == 4 ? 0xfff2b0 : MO_BODY == 5 ? mo_mixc(MO_EMB_COL[i], 0xffffff, 0.45f) : MO_BODY == 6 ? 0xe8404a : 0xb08a3a), a);   /* v5e: solid cap; towers3b: cap highlight */ mo13_line(B, bx0, byt, bx1, byt, lv_hex(MO_BODY == 6 ? 0xff9a9a : 0xfff0b0), a); }
    /* translucent wood front: grain at ~38% (v3; v2 was 55%) so the room / rain behind shows through, a soft sheen near the lit edge, a faint warm inner light */
#if MO_DOJO_SCANFILL
    /* mock 2026-12-01: skip the opaque enamel / grain front fill. The face is already painted by lv_scene_radar's
     * b_blend(face, fa) in MO_EMB_COL. Caps, sides, LEDs, files, rims stay below. The if(0) disables the for-loop after #endif. */
    if (0)
#elif MO_BODY == 5   /* v1.2.10 speed: mo_shade3's first stage depends on the column only; computed once per column (identical values) */
    const uint32_t e_lit = mo_mixc(MO_EMB_COL[i], 0xffffff, 0.30f), e_mid = mo_mixc(MO_EMB_COL[i], 0x000000, 0.12f), e_dk = mo_mixc(MO_EMB_COL[i], 0x000000, 0.50f);
    uint32_t e_col[240]; const int ex0 = x0 < B.x0 ? B.x0 : x0, ex1 = x1 > B.x0 + B.w - 1 ? B.x0 + B.w - 1 : x1;
    for (int x = ex0; x <= ex1; ++x) { const float u = (x - x0) / (float)fw; e_col[x - ex0] = u < 0.35f ? mo_mixc(e_lit, e_mid, u / 0.35f) : mo_mixc(e_mid, e_dk, (u - 0.35f) / 0.65f); }
    /* perf-all r2: column-major body. Per channel, mo_mixc(e, e_dk, t) is monotone in t, and t = clamp(((y - yt) / (float)H) * 0.22f)
     * is monotone in y (every float step rounds monotonically), so the RGB565 result is monotone per channel down a column: when two
     * rows give the same colour, every row between them does too. Each column is split only where the colour changes. Same rows, same
     * clips (field rows, mo_cy0, band) and the same opaque write / blend as the old mo13_px -> mo_bl -> mo11_bl row loop. */
    { int ra = yt > B.y0 ? yt : B.y0; if (ra < LV_RD_Y0 + 1) ra = LV_RD_Y0 + 1; if (ra < mo_cy0) ra = mo_cy0;
      int rb = yv < B.y0 + B.h - 1 ? yv : B.y0 + B.h - 1; if (rb > LV_RD_Y1) rb = LV_RD_Y1;
      if (a > 0 && ra <= rb && ex0 <= ex1) {
        const float H = (float)(yb - yt + 1);
        auto tt_at = [&](int y) { const float v = (y - yt) / H; float tt = v * 0.22f; if (tt < 0) tt = 0; if (tt > 1) tt = 1; return tt; };
        uint16_t bk = 0, bv = 0, bm = 0; bool bh = false;
        auto put = [&](uint16_t *col, int y, uint16_t c) { uint16_t &p = col[(y - B.y0) * B.w];
            if (a >= 256) p = c; else { if (!bh || p != bk || c != bv) { bh = true; bk = p; bv = c; bm = lv_mix(p, c, a, 256); } p = bm; } };
        for (int x = ex0; x <= ex1; ++x) { const uint32_t e = e_col[x - ex0]; uint16_t *col = B.px + (x - B.x0);
            int st_lo[12], st_hi[12]; uint16_t st_cl[12], st_ch[12]; int sp = 0;
            const uint16_t c_lo = mo_mixc_hex(e, e_dk, tt_at(ra)), c_hi = ra == rb ? c_lo : mo_mixc_hex(e, e_dk, tt_at(rb));
            put(col, ra, c_lo); if (rb == ra) continue; put(col, rb, c_hi);
            st_lo[0] = ra; st_hi[0] = rb; st_cl[0] = c_lo; st_ch[0] = c_hi; sp = 1;
            while (sp) { --sp; const int lo = st_lo[sp], hi = st_hi[sp]; const uint16_t cl = st_cl[sp], ch = st_ch[sp];   /* rows lo, hi done */
                if (hi - lo < 2) continue;
                if (cl == ch) { for (int y = lo + 1; y < hi; ++y) put(col, y, cl); continue; }
                const int m = (lo + hi) >> 1; const uint16_t cm = mo_mixc_hex(e, e_dk, tt_at(m)); put(col, m, cm);
                if (sp + 2 > 12) { for (int y = lo + 1; y < hi; ++y) if (y != m) put(col, y, mo_mixc_hex(e, e_dk, tt_at(y))); continue; }
                st_lo[sp] = lo; st_hi[sp] = m; st_cl[sp] = cl; st_ch[sp] = cm; ++sp; st_lo[sp] = m; st_hi[sp] = hi; st_cl[sp] = cm; st_ch[sp] = ch; ++sp; } } } }
    if (0)
#endif
    for (int y = b_ylo(B, yt); y <= b_yhi(B, yv); ++y) { const float v = (y - yt) / (float)(yb - yt + 1);
        for (int x = x0; x <= x1; ++x) { const float u = (x - x0) / (float)fw, sh = 0.0f;   /* v1.2.10: the unused sheen expf() removed (its result was never drawn) */
#if MO_BODY == 4   /* D UNIFORM: polished SCANbot-style gold, lit left -> shadow right */
            mo13_px(B, x, y, lv_hex(mo_shade3(0xfff4c0, 0xe0b040, 0x8a5a14, u, v)), a);
#elif MO_BODY == 5   /* E VARIED: each body enamelled in its own device colour (the emblem colour), lit left -> shadow right */
            mo13_px(B, x, y, lv_hex(mo_shade3(mo_mixc(MO_EMB_COL[i], 0xffffff, 0.30f), mo_mixc(MO_EMB_COL[i], 0x000000, 0.12f), mo_mixc(MO_EMB_COL[i], 0x000000, 0.50f), u, v)), a);
#elif MO_BODY == 6   /* F LANTERN: white porcelain lit from inside; the warm core glow strength = the device's example signal */
            { const float g = mo_sig(i) * 0.75f * expf(-((u - 0.5f) * (u - 0.5f)) / 0.06f);
              mo13_px(B, x, y, lv_hex(mo_mixc(mo_shade3(0xfffaf0, 0xf2e6d0, 0xc0a888, u, v), 0xffb648, g)), a); }
#else
            mo13_px(B, x, y, grain(x, y, u), a);   /* v5e: SOLID wood (Mobandy 3:25 PM ET) */
#endif
            (void)sh; (void)v; } }   /* v4: blurred sheen + warm glow removed (muddy) */
    /* thin brass bands with a green trim line (the pillar's frame) */
#if MO_BODY == 0
    for (int k = 0; k < bh; ++k) { mo13_span(B, bt0 + k, x0, x1, brass(k, bh), a); mo13_span(B, bb0 + k, x0, x1, brass(k, bh), a); }
    if (fw >= 8) { mo13_span(B, bt0 + bh, x0 + 1, x1 - 1, lv_hex(MO11_G), a); mo13_span(B, bb0 - 1, x0 + 1, x1 - 1, lv_hex(MO11_G), a); }
#elif MO_BODY == 5
    /* EB: B's LED column on the right rail, in a dark recessed well. Slots run from under the emblem to the base band.
     * top slot = threat lamp (steady, threat colour); lit LEDs = the example signal level x slots; lit ones flicker at 1 + 7 x signal Hz.
     * LED size 4 / 3 / 2 px by face width (close-up / near / far); 1 px darker bevel on the lamp so it reads on any enamel. */
    { const int lw = fw >= 40 ? 4 : fw >= 20 ? 3 : 2, pitch = lw + 2, wx1 = x1 - 2, wx0 = wx1 - lw - 1;
      const int ytop = bt0 + bh + 2 * (fw >= 40 ? 4 : 2) + (S ? S + 2 : 0), ybot = bb0 - 2;
      const int ns = (ybot - ytop + 2) / pitch;
      if (fw >= 8 && ns >= 2) { const float sg = mo_sig(i); const int nl = (int)lv_lroundf(sg * (ns - 1));
        for (int y = b_ylo(B, ytop - 1); y <= b_yhi(B, ytop + ns * pitch - 1); ++y) for (int x = wx0; x <= wx1; ++x) mo13_px(B, x, y, lv_hex(0x08090b), a);   /* the well */
        for (int k = 0; k < ns; ++k) { const int ly = ytop + k * pitch, kk = ns - 1 - k;   /* k = 0 at the top */
          uint32_t c = 0x1c2420;
          if (k == 0) c = mo_tc(i);
          else if (kk < nl) c = fmodf(t * (1.0f + 7.0f * sg) + kk * 0.37f + MO_EID[i] * 0.11f, 1.0f) < 0.6f ? 0x5cff9c : 0x0e5a2c;
          for (int y = b_ylo(B, ly); y < ly + lw && y < B.y0 + B.h; ++y) for (int x = wx0 + 1; x < wx0 + 1 + lw; ++x) mo13_px(B, x, y, lv_hex(c), a);
          if (lw >= 3 && (k == 0 || kk < nl)) mo13_px(B, wx0 + 1, ly, lv_hex(mo_mixc(c, 0xffffff, 0.6f)), a); } } }   /* specular dot on lit LEDs */
#elif MO_BODY == 6
    /* F: red lacquer cap + base (the lantern's frame), shaded lit -> shadow, a bright lip on the cap */
    for (int y = yt; y <= bt0 + bh && y <= yv; ++y) for (int x = x0; x <= x1; ++x) mo13_px(B, x, y, lv_hex(y == yt ? 0xff8080 : mo_shade3(0xff4a50, 0xc81e28, 0x6a0a10, (x - x0) / (float)fw, 0)), a);
    for (int y = bb0; y <= yv; ++y) for (int x = x0; x <= x1; ++x) mo13_px(B, x, y, lv_hex(mo_shade3(0xff4a50, 0xc81e28, 0x6a0a10, (x - x0) / (float)fw, 0)), a);
#endif
    /* inside the wood: the device emblem + the scrolling file line-items, seen through */
    const int m = fw >= 40 ? 5 : fw >= 12 ? 2 : 1, px0 = x0 + m, px1 = x1 - m - (MO_BODY == 5 ? (fw >= 40 ? 4 : fw >= 20 ? 3 : 2) + 3 : 0), py0 = bt0 + bh + (fw >= 40 ? 4 : 2), py1 = (bb0 - (fw >= 40 ? 4 : 2) < yv ? bb0 - (fw >= 40 ? 4 : 2) : yv);
    if (px1 - px0 >= 2 && py1 - py0 >= 4) {
        const bool big = fw >= 40; const int Sl = S;   /* v4: same big idle emblem rule as T1 / T2 */
        const int iy = py0 + (big ? 4 : 2);
#if !MO_DOJO_SCANFILL
        if (Sl) { const int ix = x0 + 1 + (fw - 1 - Sl) / 2; mo_emb_draw(B, i, ix, iy, Sl, MO_EMB_COL[i], MO_EMB_DET[i], 0x1c120c, a, a, py1); }   /* v5: per-device colour */
#endif
        const int ly0 = Sl ? iy + Sl + (big ? 8 : 2) : py0 + 1, ly1 = py1 - 1;
        if (big) mo13_line(B, px0 + 2, ly0 - 4, px1 - 2, ly0 - 4, lv_hex(0xd8aa52), a);
        const bool lt5 = ((MO_EMB_COL[i] >> 16 & 255) * 3 + (MO_EMB_COL[i] >> 8 & 255) * 6 + (MO_EMB_COL[i] & 255)) / 10 > 120;   /* E: light enamel -> dark ink, dark enamel -> white ink */
        mo_txt_oc = MO_BODY >= 4 ? -1 : 0x1c120c; mo3_files(B, i, px0 + 1, px1 - 1, ly0, ly1, lv_hex(MO_BODY == 4 ? 0x5a3a08 : MO_BODY == 6 ? 0xa8141e : MO_BODY == 5 ? (lt5 ? 0x101010 : 0xffffff) : MO11_GH), lv_hex(MO_BODY == 4 ? 0x2a1604 : MO_BODY == 6 ? 0x2a1a10 : MO_BODY == 5 ? (lt5 ? 0x101010 : 0xffffff) : 0xfff0c8), lv_hex(MO_BODY == 4 ? 0x4a2a04 : MO_BODY == 6 ? 0x5a3a20 : MO_BODY == 5 ? (lt5 ? 0x202020 : 0xf0f0f0) : 0xffd878), a, big ? 9.0f : 6.0f); mo_txt_oc = -1;   /* v4: cream text, dark outline, opaque */
    }
    /* edges: lit brass left / top, dark right, green inner rail */
#if MO_BODY == 0
    mo13_line(B, x0, yt, x0, yv, lv_hex(0xd8aa52), a); mo13_line(B, x1, yt, x1, yv, lv_hex(0x3a2010), a); mo13_line(B, x0, yt, x1, yt, lv_hex(0xfff0b0), a); mo13_line(B, x0, yb, x1, yb, lv_hex(0x3a2010), a);
    if (fw >= 10) { mo13_line(B, x0 + 1, bt0 + bh + 1, x0 + 1, bb0 - 2, lv_hex(MO11_G), a); }
#elif MO_BODY == 4
    mo13_line(B, x0, yt, x0, yv, lv_hex(0xfffbe8), a); mo13_line(B, x1, yt, x1, yv, lv_hex(0x4a2e08), a); mo13_line(B, x0, yt, x1, yt, lv_hex(0xffffff), a); mo13_line(B, x0, yb, x1, yb, lv_hex(0x3a2406), a);
#elif MO_BODY == 5   /* E: crisp light rim (lit edge) whose brightness = the device's example signal, dark rim on the shadow side */
    { const uint32_t rim = mo_mixc(MO_EMB_COL[i], 0xffffff, 0.25f + 0.65f * mo_sig(i));
      mo13_line(B, x0, yt, x0, yv, lv_hex(rim), a); mo13_line(B, x0, yt, x1, yt, lv_hex(rim), a); if (fw >= 16) { mo13_line(B, x0 + 1, yt, x0 + 1, yv, lv_hex(rim), a); mo13_line(B, x0, yt + 1, x1, yt + 1, lv_hex(rim), a); }
      mo13_line(B, x1, yt, x1, yv, lv_hex(mo_mixc(MO_EMB_COL[i], 0x000000, 0.75f)), a); mo13_line(B, x0, yb, x1, yb, lv_hex(mo_mixc(MO_EMB_COL[i], 0x000000, 0.75f)), a); }
#else
    mo13_line(B, x0, yt, x0, yv, lv_hex(0x8a1018), a); mo13_line(B, x1, yt, x1, yv, lv_hex(0x4a0408), a); mo13_line(B, x0, yb, x1, yb, lv_hex(0x4a0408), a);
#endif
#if MO_DOJO_SCANFILL
    if (S && px1 - px0 >= 2 && py1 - py0 >= 4) mo_emb_glass(B, i, x0 + 1 + (fw - 1 - S) / 2, py0 + (fw >= 40 ? 4 : 2), S, a, py1);
#elif MO_BODY == 4 || MO_BODY == 5
    if (S && px1 - px0 >= 2 && py1 - py0 >= 4) { const int ex = x0 + 1 + (fw - 1 - S) / 2, ey = py0 + (fw >= 40 ? 4 : 2);   /* the emblem's plate: 1 px around the emblem */
        for (int y = ey - 1; y <= ey + S && y <= py1; ++y) mo13_span(B, y, ex - 1, ex + S, lv_hex(y == ey + S ? (MO_BODY == 4 ? 0xfff4c0 : 0x5a5a64) : 0x14100c), a); }
    if (S && px1 - px0 >= 2 && py1 - py0 >= 4) mo_emb_draw(B, i, x0 + 1 + (fw - 1 - S) / 2, py0 + (fw >= 40 ? 4 : 2), S, MO_EMB_COL[i], MO_EMB_DET[i], 0x1c120c, a, a, py1);
#else
    if (S && px1 - px0 >= 2 && py1 - py0 >= 4) mo_emb_draw(B, i, x0 + 1 + (fw - 1 - S) / 2, py0 + (fw >= 40 ? 4 : 2), S, MO_EMB_COL[i], MO_EMB_DET[i], 0x1c120c, a, a, py1);
#endif
    }
}
/* ---- the 3 right-hand folders, per look (DOWNLOAD structure kept: tab, device glyph, big name, big size, action line, 70x7 bar, drop stagger) ---- */
static void mo3_perim(int x, int y, int w, int h, int p, int &px, int &py)
{
    const int P = 2 * (w + h); p = ((p % P) + P) % P;
    if (p < w) { px = x + p; py = y; } else if (p < w + h) { px = x + w; py = y + (p - w); } else if (p < 2 * w + h) { px = x + w - (p - w - h); py = y + h; } else { px = x; py = y + h - (p - 2 * w - h); }
}
static void mo12_folder(LvBand &B, int i, int j, int ys, float ph, int tl)
{
    const int x = MO12_FX, w = MO12_FW, y = ys + 8, h = MO12_FH, tw = 60; const bool solid = ph >= 0.65f; const int cut = 7;
    const float t = lv_now / 1000.0f;
const int MO_LOOK = MO_LOOKOF[i];   /* the opened pillar's own look */
    uint32_t BODY, SCAN, HEAD, OUT, IN, TAB, TABT, NAME, SIZE, ACT, BARF, BARB, GLOW, SHAD, IK, IB, IC;
    if (MO_LOOK == 1) { BODY = 0x03140b; SCAN = 0x072a17; HEAD = 0x0b3a22; OUT = 0x10d858; IN = 0x0a6a30; TAB = 0x10d858; TABT = 0x03140b; NAME = 0xd8ffe6; SIZE = 0x10d858; ACT = 0x5ac080; BARF = 0x10d858; BARB = 0x0a6a30; GLOW = 0x10d858; SHAD = 0x0a1a10;
        IK = 0xc8ffdc; IB = 0x10d858; IC = 0xffffff; }
    else if (MO_LOOK == 2) { BODY = 0xfafdfb; SCAN = 0xeef5f1; HEAD = 0xdcf5e6; OUT = 0x00a83c; IN = 0x9fe0b4; TAB = 0x00a83c; TABT = 0xffffff; NAME = 0x1e2a24; SIZE = 0x00a83c; ACT = 0x6a7a72; BARF = 0x00a83c; BARB = 0xcfe8d8; GLOW = 0x10d858; SHAD = 0x5a5448;
        IK = 0x006a26; IB = 0x00b843; IC = 0xffffff; }
    else { BODY = 0x1c120c; SCAN = 0x24170e; HEAD = 0x3a2414; OUT = 0xd8aa52; IN = 0x00a83c; TAB = 0xd8aa52; TABT = 0x1c120c; NAME = 0xf6f0e2; SIZE = 0x10d858; ACT = 0xc8b088; BARF = 0xd8aa52; BARB = 0x3a2414; GLOW = 0xffd878; SHAD = 0x1e1a16;
        IK = 0xfff0c8; IB = 0xd8aa52; IC = 0xffffff; }
    (void)IC;
    const uint16_t ink = lv_hex(NAME);
    /* drop shadow */
    if (solid) for (int yy = b_ylo(B, y - 4); yy < y + h + 4 && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, x + 4, x + w + 3, lv_hex(SHAD), MO_LOOK == 2 ? 50 : 100);
    /* active glow: the folder loading now, or a slow cycle once all are loaded */
    const bool act = false;   /* v5f: no decorative glow cycle */
    const int ga = act ? (int)(70 + 50 * sinf(t * 6.0f)) : 26;
    if (solid) for (int r = 3; r >= 1; --r) { const int al = ga * (4 - r) / 3; mo_hspan(B, y - 9 - r, x - r, x + tw + r, lv_hex(GLOW), al); mo_hspan(B, y - 1 - r, x + tw, x + w + r - 1, lv_hex(GLOW), al);
        mo_hspan(B, y + h + r - 1, x - r, x + w + r - 1, lv_hex(GLOW), al); for (int yy = y - 9 - r; yy < y + h + r; ++yy) { mo_bl(B, x - r, yy, lv_hex(GLOW), al); mo_bl(B, x + w - 1 + r, yy, lv_hex(GLOW), al); } }
    /* body with cut corners (T1: bottom-right; T2: top-right + bottom-left; T3: square, brass corner caps) */
    auto xr = [&](int yy) { int e = x + w - 1; if (MO_LOOK == 1 && yy > y + h - 1 - cut) e -= yy - (y + h - 1 - cut); if (MO_LOOK == 2 && yy < y + cut) e -= (y + cut) - yy; return e; };
    auto xl = [&](int yy) { int s = x; if (MO_LOOK == 2 && yy > y + h - 1 - cut) s += yy - (y + h - 1 - cut); return s; };
    for (int yy = b_ylo(B, y); yy < y + h && yy < B.y0 + B.h; ++yy) { const float v = (yy - y) / (float)h; uint16_t c = MO_LOOK == 2 ? mo3_mx(0xffffff, 0xe8f0ec, v) : lv_hex(((yy - y) & 1) ? SCAN : BODY);
        if (!solid) { mo_bl(B, xl(yy), yy, lv_hex(OUT), 256); mo_bl(B, xr(yy), yy, lv_hex(OUT), 256); continue; }
        mo_hspan(B, yy, xl(yy), xr(yy), c, 256); }   /* v4: opaque */
    if (solid) for (int yy = b_ylo(B, y + 2); yy < y + 17 && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, xl(yy) + 3, xr(yy) - 3, lv_hex(HEAD), 256);   /* header strip */
    /* tab (slanted end) */
    for (int r = 0; r < 9; ++r) mo_hspan(B, y - 9 + r, x, x + tw - 6 + (r < 5 ? r : 5), lv_hex(TAB), 256);
    if (!solid) return;
    /* double outline: 2 px outer + 1 px inner, following the cuts */
    for (int yy = b_ylo(B, y); yy < y + h && yy < B.y0 + B.h; ++yy) { mo_bl(B, xl(yy), yy, lv_hex(OUT), 256); mo_bl(B, xl(yy) + 1, yy, lv_hex(OUT), 256); mo_bl(B, xr(yy), yy, lv_hex(OUT), 256); mo_bl(B, xr(yy) - 1, yy, lv_hex(OUT), 256);
        if (yy >= y + 3 && yy <= y + h - 4) { mo_bl(B, xl(yy) + 3, yy, lv_hex(IN), 256); mo_bl(B, xr(yy) - 3, yy, lv_hex(IN), 256); } }
    mo_hspan(B, y, x + tw - 1, xr(y), lv_hex(OUT), 256); mo_hspan(B, y + 1, x + tw - 1, xr(y + 1), lv_hex(OUT), 256); mo_hspan(B, y + h - 1, xl(y + h - 1), xr(y + h - 1), lv_hex(OUT), 256); mo_hspan(B, y + h - 2, xl(y + h - 2), xr(y + h - 2), lv_hex(OUT), 256);
    mo_hspan(B, y + 3, xl(y + 3) + 3, xr(y + 3) - 3, lv_hex(IN), 256); mo_hspan(B, y + h - 4, xl(y + h - 4) + 3, xr(y + h - 4) - 3, lv_hex(IN), 256);
    mo_hspan(B, y - 10, x, x + tw - 6, lv_hex(OUT), 256);
    if (MO_LOOK == 3) { const uint16_t cap = lv_hex(0xfff0b0); const int L = 7;   /* brass corner caps */
      mo12_rect(B, x - 2, y - 2, L, 3, cap, 256); mo12_rect(B, x - 2, y - 2, 3, L, cap, 256); mo12_rect(B, x + w - L + 1, y - 2, L, 3, cap, 256); mo12_rect(B, x + w - 2, y - 2, 3, L, cap, 256);
      mo12_rect(B, x - 2, y + h - 1, L, 3, cap, 256); mo12_rect(B, x - 2, y + h - L + 1, 3, L, cap, 256); mo12_rect(B, x + w - L + 1, y + h - 1, L, 3, cap, 256); mo12_rect(B, x + w - 2, y + h - L + 1, 3, L, cap, 256); }
    /* content (positions = v13.1, so the text audit boxes are unchanged) */
    static const char *const MO13_FN[MO_N][3] = {   /* dojo-10 (Mobandy 2026-11-21): the 10 kept devices, rows verbatim from the 18-device table, EVIL TWIN in KEYFOB's slot */
        {"DEAUTH.PKT", "FLOOD.SIG", "PMF.DEF"},
        {"OPEN.NET", "WEP.SIG", "WPA3.DEF"},
        {"FLOCK.CAM", "SSID.SIG", "PLATE.DEF"},
        {"DRONE.UAV", "REMOTEID.SIG", "REPORT.DEF"},
        {"AIRTAG.TRK", "FINDMY.SIG", "BAGCHK.DEF"},
        {"TWIN.AP", "2BSSID.SIG", "LOCKCHK.DEF"},
        {"META.CAM", "MAKERID.SIG", "LEDCHK.DEF"},
        {"SKIMMER.CRD", "HC05.SIG", "TAPPAY.DEF"},
        {"FLIPPER.RF", "NAME.SIG", "POPUP.DEF"},
        {"SMARTTAG.TRK", "FD5A.SIG", "TAGSCAN.DEF"},
    };
    static const char *const MO13_ACT[3] = {"WHAT IT IS", "HOW SPOTTED", "PROTECT"};
    char tab[16]; snprintf(tab, sizeof tab, "SCROLL %d", j + 1); b_text35(B, x + 5, y - 6, tab, lv_hex(TABT));
    if (B.y0 == 0) mo12_aud(x + 5, y - 6, lv_w35(tab), 5, x + 1, y - 7, x + tw - 5, y - 1, "tab");
    mo_emb_draw(B, i, x + 5, y + 5, 10, IK, IB, 0, 256, 0);   /* device emblem (vector, 10 px) in the header strip */
    const char *nm = MO_FOLD_NAME[i][j]; b_text(B, x + 17, y + 7, nm, ink);   /* real folder name: ID / DETECT / ACTION */
    /* v5f (Mobandy 3:24 / 3:48 PM ET): digital instruments, every element = a real value (folders18 + EX.DATA rssi + threat table) */
    auto seg7 = [&](int sx_, int sy_, char ch, uint16_t on, uint16_t off) {   /* 5x9 seven-segment digit, unlit segments dim */
        static const char *const D7 = "0123456789-ABCDEF"; static const uint8_t M7[17] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f,0x40,0x77,0x7c,0x39,0x5e,0x79,0x71};
        const char *p_ = strchr(D7, ch); const uint8_t m = p_ ? M7[p_ - D7] : 0;
        auto sg = [&](int k, int rx, int ry, int rw, int rh) { mo12_rect(B, sx_ + rx, sy_ + ry, rw, rh, (m >> k) & 1 ? on : off, 256); };
        sg(0, 1, 0, 3, 1); sg(1, 4, 1, 1, 3); sg(2, 4, 5, 1, 3); sg(3, 1, 8, 3, 1); sg(4, 0, 5, 1, 3); sg(5, 0, 1, 1, 3); sg(6, 1, 4, 3, 1); };
    auto seg7s = [&](int sx_, int sy_, const char *s_, uint16_t on, uint16_t off) { for (int k = 0; s_[k]; ++k) seg7(sx_ + k * 7, sy_, s_[k], on, off); return sx_ + (int)strlen(s_) * 7; };
    const uint16_t LIT = lv_hex(MO_LOOK == 2 ? 0x00a83c : 0x30ff90), DIM = lv_hex(MO_LOOK == 2 ? 0xcfe8d8 : MO_LOOK == 3 ? 0x3a2414 : 0x0a3a20), LBL = lv_hex(ACT);
    const int th = MO_THREAT[i]; const uint16_t TC = lv_hex(th == 0 ? 0xff385c : th == 1 ? 0xffb000 : 0x30c060);
    const char *fact = mo_fold_act(i, j);
    b_text35(B, x + 6, y + 19, fact, j == 0 && mo_scan_st == MO_SCAN_RUN ? LIT : lv_hex(ACT));   /* S1 prompt / S2 reading / S3 blurb row 1 */
    const int iy0 = y + 27, iy = y + 34;   /* readout rows / instrument labels, instruments */
    const int nf = mo_nfound(i); const bool dea = mo_is_deauth(i);
    if (j == 0) {   /* SCAN: terminal list of this device's real finds (MAC dBm CH / company id) */
        char r_[40];
        if (!mo_has_det(i)) b_text35(B, x + 6, iy0, "NOT SCANNED FOR - NO MATCH", LBL);
        else if (dea) {
            if (lv_deauth_have) { snprintf(r_, sizeof r_, "> %lu DEAUTH / DISASSOC", (unsigned long)lv_deauth_n); b_text35(B, x + 6, iy0, r_, LIT);
                                  snprintf(r_, sizeof r_, "> %lu MGMT FRAMES  CH %u", (unsigned long)lv_mgmt_n, (unsigned)lv_deauth_ch); b_text35(B, x + 6, iy0 + 7, r_, LIT); }
            else b_text35(B, x + 6, iy0, "NO WATCH RUN YET", LBL);
        } else if (!nf) { b_text35(B, x + 6, iy0, mo_scan_st == MO_SCAN_RUN ? "LISTENING..." : "NO MATCH - NOTHING FOUND", LBL);
                          if (mo_scan_st != MO_SCAN_RUN) { mo_scan_word(r_, sizeof r_, i); b_text35(B, x + 6, iy0 + 7, r_, LBL); } }
        else for (int q = 0; q < 3 && q < nf; ++q) {
            if (q == 2 && nf > 3) { snprintf(r_, sizeof r_, "+%d MORE  OPEN FOR FULL LIST", nf - 2); b_text35(B, x + 6, iy0 + q * 7, r_, LBL); break; }
            char ln[36]; mo_find_line(ln, sizeof ln, mo_fk(mo_find(i, q))); snprintf(r_, sizeof r_, "> %s", ln); b_text35(B, x + 6, iy0 + q * 7, r_, LIT);
        }
    } else if (j == 1) {   /* SIGNAL: best real dBm, its level, and the real count (NO MATCH: dashes, empty meter) */
        const bool have = !dea && nf > 0; const int best = have ? mo_fk(mo_find(i, 0)).rssi : 0;
        char db[8]; if (have) snprintf(db, sizeof db, "%d", best); else snprintf(db, sizeof db, "--");
        b_text35(B, x + 6, iy0, "DBM", LBL); b_text(B, x + 6, iy + 1, db, have ? LIT : LBL);
        int nl = 0; if (have) { int lev = best + 100; if (lev < 4) lev = 4; if (lev > 60) lev = 60; nl = (lev * 10 + 30) / 60; }
        b_text35(B, x + 40, iy0, "LEVEL", LBL);
        for (int k = 0; k < 10; ++k) { const int bh_ = 2 + k * 7 / 9; mo12_rect(B, x + 40 + k * 5, iy + 9 - bh_, 4, bh_, k < nl ? LIT : DIM, 256); }
        int cnt = dea ? (lv_deauth_have ? (int)(lv_deauth_n > 999 ? 999 : lv_deauth_n) : 0) : nf; if (cnt > 999) cnt = 999;
        char n7[8]; snprintf(n7, sizeof n7, "%d", cnt);
        b_text35(B, x + 96, iy0, dea ? "FRAMES" : "COUNT", LBL); b_text(B, x + 96, iy + 1, n7, cnt ? LIT : LBL);
    } else {   /* WHAT IS: the device's own blurb, always on screen (what it is, then how it is spotted) */
        char r_[40]; int row = 1, k = 1;
        while (row < 4 && mo_wrap_line(MO_DEV[i].what, 32, k, r_, sizeof r_)) { b_text35(B, x + 6, y + 19 + row * 7, r_, lv_hex(ACT)); ++row; ++k; }
        for (k = 0; row < 4 && mo_wrap_line(MO_DEV[i].spot, 32, k, r_, sizeof r_); ++k, ++row) b_text35(B, x + 6, y + 19 + row * 7, r_, LIT);
    }
    (void)TC; (void)th;
    (void)tl; (void)BARF; (void)BARB; (void)SIZE;
    if (B.y0 == 0) { mo12_aud(x + 17, y + 7, (int)strlen(nm) * 6 - 1, 7, x + 16, y + 3, x + w - 4, y + 17, "fname");
                     mo12_aud(x + 6, y + 19, lv_w35(fact), 5, x + 2, y + 18, x + w - 4, y + 25, "fact"); }
}

/* mock 2026-12-01: tap-opened folder shows this action sheet in the left field (folders, pad, typist, glass tower path unchanged).
 * Dojo timber/paper card. EX.DATA only — not a live radio. */
/* mock 2026-12-01 (t2032u/t2033u): translucent warm wood + grain. alpha < 256 lets the already-drawn scene show through. */
#ifndef MO_DOJO_WOOD
#define MO_DOJO_WOOD 1
#endif
/* v1.2.36 perf (Mobandy 2026-12-02 9:17 AM ET "Dojo is supposed to be smoother"): the wood grain was the whole Dojo idle regression (sim: 43.7 ms
 * without it, 64.4 ms with it). It evaluated mo_wood_col + a 1-px mo11_hrow blend for ~17k pixels every frame. Same maths, cheaper: the grain value
 * g (0..31) is computed inline, its colour comes from a 32-entry table built with the original mo_mixh expression, and the blend over the plate
 * (which is one flat colour, or two with the seam rows) is cached per (plate colour, g) so lv_mix runs once per distinct pair, not once per pixel.
 * Every pixel is still lv_mix(dst, woodcol(g), a, 256): 0 px changed vs d2fb7f7. */
static uint16_t mo_wood_tab[32]; static bool mo_wood_tab_ok = false;
static inline int mo_wood_g(int x, int y)
{
    unsigned h = (unsigned)(x * 19u + (unsigned)(x >> 2) * 11u + (unsigned)y * 3u);
    h ^= (unsigned)x * 0x9e37u + (unsigned)y * 0x85ebu;
    int g = (int)(h & 31);
    const int vein = (x * 2 + y / 6) & 15;
    if (vein == 0) g += 10;
    if (vein == 7) g -= 8;
    if (g < 0) g = 0; if (g > 31) g = 31;
    return g;
}
static void mo_wood_fill(LvBand &B, int x0, int y0, int w, int h, int a)
{
    if (a <= 0 || w <= 0 || h <= 0) return;
    const int xa = x0, xb = x0 + w - 1, y1 = y0 + h - 1;
    if (!b_yhit(B, y0, y1)) return;
    if (!mo_wood_tab_ok) {
        for (int g = 0; g < 32; ++g) mo_wood_tab[g] = g < 16 ? mo_mixh(0x5a3016, 0x8a5428, g, 16) : mo_mixh(0x8a5428, 0xc49a58, g - 16, 16);
        mo_wood_tab_ok = true;
    }
    const int xl = xa > B.x0 ? xa : B.x0, xr = xb < B.x0 + B.w - 1 ? xb : B.x0 + B.w - 1;   /* same clip as mo11_hrow */
    if (xl > xr) return;
    for (int y = b_ylo(B, y0); y <= y1 && y < B.y0 + B.h; ++y) {
        uint16_t *q = B.px + (y - B.y0) * B.w + (xl - B.x0);
        uint16_t mix[32]; uint32_t have = 0; uint16_t lk = 0; bool first = true;
        for (int x = xl; x <= xr; ++x, ++q) {
            const uint16_t d = *q;
            if (first || d != lk) { lk = d; have = 0; first = false; }
            const int g = mo_wood_g(x, y);
            if (!(have & (1u << g))) { mix[g] = lv_mix(d, mo_wood_tab[g], a, 256); have |= 1u << g; }
            *q = mix[g];
        }
    }
}

static void mo_info_sheet(LvBand &B, int i, int j)
{
    if (i < 0 || i >= MO_N || j < 0 || j > 2) return;
    const int MO_LOOK = MO_LOOKOF[i];
    uint32_t BODY, OUT, IN, HEAD, TAB, NAME, ACT, GLOW;
    if (MO_LOOK == 1) { BODY = 0x03140b; OUT = 0x10d858; IN = 0x0a6a30; HEAD = 0x0b3a22; TAB = 0x10d858; NAME = 0xd8ffe6; ACT = 0x5ac080; GLOW = 0x10d858; }
    else if (MO_LOOK == 2) { BODY = 0xfafdfb; OUT = 0x00a83c; IN = 0x9fe0b4; HEAD = 0xdcf5e6; TAB = 0x00a83c; NAME = 0x1e2a24; ACT = 0x6a7a72; GLOW = 0x10d858; }
    else { BODY = 0x1c120c; OUT = 0xd8aa52; IN = 0x00a83c; HEAD = 0x3a2414; TAB = 0xd8aa52; NAME = 0xf6f0e2; ACT = 0xc8b088; GLOW = 0xffd878; }
    const int x = 4, y = 56, w = 84, h = 188;
    if (!b_yhit(B, y - 2, y + h + 1)) return;
    const uint16_t body = lv_hex(BODY), out = lv_hex(OUT), in = lv_hex(IN), head = lv_hex(HEAD), tab = lv_hex(TAB);
    const uint16_t ink = lv_hex(NAME), muted = lv_hex(ACT), glow = lv_hex(GLOW), pap = lv_hex(0xe8dec8);
    /* 2026-12-02 look mock: drop the wood card; fill with the folder look's own body so text does not blend. */
    (void)head;
#if MO_DOJO_TOWER_LOOK
    for (int yy = b_ylo(B, y); yy < y + h && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, x, x + w - 1, body, 256);
    for (int yy = b_ylo(B, y); yy < y + 22 && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, x, x + w - 1, head, 180);
#else
    (void)body;
    for (int yy = b_ylo(B, y); yy < y + h && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, x, x + w - 1, lv_hex(0x5a3016), 256);
    mo_wood_fill(B, x, y, w, h, 140);   /* grain on the solid plate only; tower pixels are already covered */
    for (int yy = b_ylo(B, y); yy < y + 22 && yy < B.y0 + B.h; ++yy) mo_hspan(B, yy, x, x + w - 1, lv_hex(0x3a2414), 120);
#endif
    b_frame(B, x, y, w, h, out); b_frame(B, x + 1, y + 1, w - 2, h - 2, out); b_frame(B, x + 3, y + 3, w - 6, h - 6, in);
    b_text35(B, x + 6, y + 6, MO_FOLD_NAME[i][j], MO_LOOK == 2 ? lv_hex(0x006a26) : pap);
    /* 2026-12-26 live folders: the tap sheet is a terminal readout of this pillar's own real finds (S1 / S2) or its device guide (S3). Info only, no options, no TX. */
    const bool det = mo_has_det(i), dea = mo_is_deauth(i); const int nf = mo_nfound(i);
    const bool live = dea ? (lv_deauth_have && lv_deauth_n) : nf > 0;
    const bool run = mo_scan_st == MO_SCAN_RUN;
    b_text35(B, x + 6, y + 13, j == 2 ? "DEVICE GUIDE" : (live ? "LIVE SCAN  RX ONLY" : (!det ? "NO DETECTOR" : (run ? "SCANNING" : "NO MATCH"))), muted);
    mo_emb_draw(B, i, x + 6, y + 26, 16, MO_LOOK == 2 ? 0x006a26 : 0xe8dec8, MO_LOOK == 1 ? 0x10d858 : (MO_LOOK == 2 ? 0x00b843 : 0xd8aa52), 0, 256, 0);
    b_text(B, x + 26, y + 28, MO_DEV[i].name, ink);
    const char *st = live ? "LIVE" : ((det && run) ? "SCANNING" : "NOT SEEN");
    const int pulse = (live || run) ? ((lv_now / 400) & 1) : 0;
    const int sw = lv_w35(st) + 6; mo12_rect(B, x + 26, y + 38, sw, 9, pulse ? glow : lv_hex(IN), 256);
    b_text35(B, x + 29, y + 40, st, MO_LOOK == 2 ? lv_hex(0xffffff) : lv_hex(0x03140b));
    mo_hspan(B, y + 50, x + 5, x + w - 6, in, 256);
    const uint16_t lit = lv_hex(MO_LOOK == 2 ? 0x00a83c : 0x30ff90), dim = lv_hex(MO_LOOK == 2 ? 0xcfe8d8 : MO_LOOK == 3 ? 0x3a2414 : 0x0a3a20);
    (void)tab;
    const bool armc = j == 0 && det;   /* v1.2.41: the S1 SCAN sheet of every pillar with a detector carries the HUNT ARM chip */
    int ry = y + 55; const int ry1 = armc ? y + h - 22 - MO_ARM_H - 2 : y + h - 22;   /* 3x5 rows, 8 px pitch, clear of the footer line */
    auto row = [&](const char *s_, uint16_t c) { if (ry <= ry1 && s_[0]) b_text35(B, x + 6, ry, s_, c); ry += 8; };
    char ln[40], a[24];
    if (j == 2) {   /* device guide: what it is / how it is spotted / how to protect yourself */
        const char *const SEC[3] = {"WHAT IT IS", "HOW SPOTTED", "PROTECT"}; const char *const TX_[3] = {MO_DEV[i].what, MO_DEV[i].spot, MO_DEV[i].prot};
        for (int s = 0; s < 3; ++s) { row(SEC[s], muted); for (int k = 0; mo_wrap_line(TX_[s], 19, k, ln, sizeof ln); ++k) row(ln, s == 0 ? ink : lit); ry += 2; }
    }
    else if (!det) { row("NO DETECTOR FOR", ink); row("THIS DEVICE IN", ink); row("THIS FIRMWARE.", ink); ry += 4; row("NOTHING SHOWN", muted); row("AS FOUND.", muted); }
    else if (dea) {
        row("DEAUTH FRAMES", muted); if (lv_deauth_have) snprintf(ln, sizeof ln, "%lu", (unsigned long)lv_deauth_n); else snprintf(ln, sizeof ln, "NO WATCH YET"); row(ln, live ? lit : ink);
        row("MGMT FRAMES", muted); if (lv_deauth_have) snprintf(ln, sizeof ln, "%lu", (unsigned long)lv_mgmt_n); else snprintf(ln, sizeof ln, "-"); row(ln, ink);
        row("CHANNEL", muted); if (lv_deauth_have) snprintf(ln, sizeof ln, "%u", (unsigned)lv_deauth_ch); else snprintf(ln, sizeof ln, "-"); row(ln, ink);
        row("LAST SEEN", muted); mo_ago(a, sizeof a, live ? lv_deauth_t : 0); row(a, ink);
        ry += 2; mo_scan_word(ln, sizeof ln, i); ln[20] = 0; row(ln, muted);
    } else if (!nf) { row(run ? "LISTENING..." : "NOTHING FOUND", ink); row("FOR THIS DEVICE.", ink); ry += 4; mo_scan_word(ln, sizeof ln, i); ln[20] = 0; row(ln, muted); }
    else if (j == 0) {   /* SCAN: every match, MAC then dBm + channel / company id, then when it was seen */
        mo_ago(a, sizeof a, mo_seen_t(i)); snprintf(ln, sizeof ln, "SEEN %s", a); row(ln, muted); ry += 2;
        for (int q = 0; q < nf; ++q) {
            if (ry + 8 > ry1) { snprintf(ln, sizeof ln, "+%d MORE", nf - q); row(ln, muted); break; }
            const LvFind &f = mo_fk(mo_find(i, q)); lv_macstr(f.mac, a);
            if (f.alert) { snprintf(ln, sizeof ln, "!!%s", a); row(ln, lv_hex(0xff385c)); } else row(a, lit);   /* v1.2.41: armed-hunt hit */
            if (f.kind == LV_K_WIFI) { char nm[12]; mo_up(nm, sizeof nm, f.name, 9); snprintf(ln, sizeof ln, " %d CH%u %s", f.rssi, (unsigned)f.ch, nm); }
            else if (f.mfg != 0xFFFF) snprintf(ln, sizeof ln, " %d DBM  %04X", f.rssi, (unsigned)f.mfg);
            else snprintf(ln, sizeof ln, " %d DBM  BLE", f.rssi);
            ln[20] = 0; row(ln, ink); ry += 2;
        }
    } else {   /* SIGNAL: one row per match, real dBm + a 6-step level bar */
        mo_ago(a, sizeof a, mo_seen_t(i)); snprintf(ln, sizeof ln, "SEEN %s", a); row(ln, muted); ry += 2;
        for (int q = 0; q < nf; ++q) {
            if (ry > ry1 - 8 && q < nf - 1) { snprintf(ln, sizeof ln, "+%d MORE", nf - q); row(ln, muted); break; }
            const int db = mo_fk(mo_find(i, q)).rssi; snprintf(ln, sizeof ln, "%d %d", q + 1, db);
            int lev = db + 100; if (lev < 4) lev = 4; if (lev > 60) lev = 60; const int nl = (lev * 6 + 30) / 60;
            if (ry <= ry1) for (int k = 0; k < 6; ++k) mo12_rect(B, x + 44 + k * 5, ry, 4, 5, k < nl ? lit : dim, 256);
            row(ln, ink);
        }
    }
    if (!armc) { b_text35(B, x + 6, y + h - 14, "RX ONLY  NO TX", muted); return; }
    /* v1.2.41 HUNT ARM chip (MO_ARM_R): 76 x 36 touch target at the foot of the S1 sheet; the RX ONLY line moves inside it */
    const bool on = lv_hunt_armed(MO_HUNT[i]); const LvRect R = MO_ARM_R;
    const uint16_t af = on ? lv_hex(0xff385c) : lv_hex(MO_LOOK == 2 ? 0xdcf5e6 : MO_LOOK == 1 ? 0x0b3a22 : 0x3a2414);
    const uint16_t at = on ? lv_hex(0xffffff) : ink, as = on ? lv_hex(0xffe0e6) : muted;
    for (int yy = R.y0; yy <= R.y1; ++yy) if (yy >= B.y0 && yy < B.y0 + B.h) mo_hspan(B, yy, R.x0, R.x1, af, 256);
    b_frame(B, R.x0, R.y0, R.x1 - R.x0 + 1, R.y1 - R.y0 + 1, on ? lv_hex(0xffffff) : out);
    const char *t1 = on ? "!! ARMED" : "ARM HUNT"; b_text(B, (R.x0 + R.x1 + 1) / 2 - (int)strlen(t1) * 3, R.y0 + 4, t1, at);
    const char *t2 = on ? "TAP TO DISARM" : "TAP TO ARM"; b_text35(B, (R.x0 + R.x1 + 1) / 2 - lv_w35(t2) / 2, R.y0 + 15, t2, as);
    b_text35(B, (R.x0 + R.x1 + 1) / 2 - lv_w35("RX ONLY  NO TX") / 2, R.y0 + 25, "RX ONLY  NO TX", as);
}
