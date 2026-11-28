/* ---------- shared radar-world helpers (were part of the SCANbot game HOT COLD HUNT) ----------
 * v1.2.28: the HOT COLD HUNT screen (LV_SC_HCH) is physically removed (Mobandy 2026-11-28 "Physically remove the software").
 * Kept here only what the live HACKbot DOWNLOAD game (lv_scanbot_download.h) and the Dojo (lv_morpheus_v13.h /
 * lv_inside_towers.h) still call: the radar-globals world swap, the tower hit boxes, the card buttons / centred text, and
 * the radar-log helper. Code is unchanged. */
#define LV_HC_MAXT 12
/* the radar globals the game borrows while it draws (its own world: towers, lock, hunt meter, log) */
struct LvHcWorld {
    LvFind f[LV_MAXF]; int nf, sel; uint8_t selmac[6]; uint32_t t0; bool glow; uint32_t glow_t; bool holding;
    bool lock; uint32_t lock_t; uint8_t lockmac[6]; bool hunting; LvFind tgt; bool tgt_have; int trend, reads, miss;
    char tl[3][LV_RD_TW + 1]; uint32_t tl_t;
#if LV_RD_CHARGE
    bool cg; uint32_t cg_t, cg_rel_t; float cg_rel;
#if LV_RD_HUNT_METER
    LvRdHmEv hm_ev[LV_RD_HM_NEV]; int hm_nev, hm_lit, hm_pd; bool hm_on; uint32_t hm_ft;
#ifdef LV_RD_HM_SIM
    uint32_t hm_sim_t0;
#endif
#endif
#endif
#if LV_RD_INFO
    bool info;
#endif
};
static LvHcWorld lv_hc_w;
template <class T> static inline void lv_hc_sw(T &a, T &b) { T t = a; a = b; b = t; }
static void lv_hc_swap(void)   /* in <-> out; always called in pairs around radar code */
{
    LvHcWorld &w = lv_hc_w;
    for (int i = 0; i < LV_MAXF; ++i) lv_hc_sw(w.f[i], lv_f[i]);
    lv_hc_sw(w.nf, lv_nf); lv_hc_sw(w.sel, lv_rd_sel); for (int k = 0; k < 6; ++k) { lv_hc_sw(w.selmac[k], lv_rd_selmac[k]); lv_hc_sw(w.lockmac[k], lv_rd_lockmac[k]); }
    lv_hc_sw(w.t0, lv_rd_t0); lv_hc_sw(w.glow, lv_rd_glow); lv_hc_sw(w.glow_t, lv_rd_glow_t); lv_hc_sw(w.holding, lv_rd_holding);
    lv_hc_sw(w.lock, lv_rd_lock); lv_hc_sw(w.lock_t, lv_rd_lock_t); lv_hc_sw(w.hunting, lv_rd_hunting); lv_hc_sw(w.tgt, lv_rd_tgt);
    lv_hc_sw(w.tgt_have, lv_rd_tgt_have); lv_hc_sw(w.trend, lv_rd_trend); lv_hc_sw(w.reads, lv_rd_reads); lv_hc_sw(w.miss, lv_rd_miss);
    { char t[3][LV_RD_TW + 1]; memcpy(t, w.tl, sizeof t); memcpy(w.tl, lv_rd_tl, sizeof t); memcpy(lv_rd_tl, t, sizeof t); }
    lv_hc_sw(w.tl_t, lv_rd_tl_t);
#if LV_RD_CHARGE
    lv_hc_sw(w.cg, lv_rd_cg); lv_hc_sw(w.cg_t, lv_rd_cg_t); lv_hc_sw(w.cg_rel_t, lv_rd_cg_rel_t); lv_hc_sw(w.cg_rel, lv_rd_cg_rel);
#if LV_RD_HUNT_METER
    for (int i = 0; i < LV_RD_HM_NEV; ++i) lv_hc_sw(w.hm_ev[i], lv_rd_hm_ev[i]);
    lv_hc_sw(w.hm_nev, lv_rd_hm_nev); lv_hc_sw(w.hm_lit, lv_rd_hm_lit); lv_hc_sw(w.hm_pd, lv_rd_hm_pd); lv_hc_sw(w.hm_on, lv_rd_hm_on); lv_hc_sw(w.hm_ft, lv_rd_hm_ft);
#ifdef LV_RD_HM_SIM
    lv_hc_sw(w.hm_sim_t0, lv_rd_hm_sim_t0);
#endif
#endif
#endif
#if LV_RD_INFO
    lv_hc_sw(w.info, lv_rd_info);
#endif
}
struct LvHcHit { int i, xa, xb, ya, yb, cx; float Z; };
static LvHcHit lv_hc_hb[LV_HC_MAXT]; static int lv_hc_nhb = 0;
static const LvRect LV_HC_BTN_L = {18, 204, 117, 235}, LV_HC_BTN_R = {122, 204, 221, 235};   /* card buttons, drawn 100 x 32 */
static const uint16_t LV_HC_MAG = 0xF95A /* lv_hex(0xff2ad4) */;
static void lv_hc_log(const char *fmt, ...)
{
    char t[96]; va_list ap; va_start(ap, fmt); vsnprintf(t, sizeof t, fmt, ap); va_end(ap);
    lv_hc_swap(); lv_rd_log("%s", t); lv_hc_swap();
}
static int lv_hc_hit(int x, int y)   /* the tower whose (widened) box holds the finger, nearest centre wins */
{
    int best = -1, bd = 1 << 30;
    for (int k = 0; k < lv_hc_nhb; ++k) { const LvHcHit &h = lv_hc_hb[k]; if (x < h.xa || x > h.xb || y < h.ya || y > h.yb) continue;
        const int d = abs(x - h.cx) * 16 + (int)(h.Z * 4); if (d < bd) { bd = d; best = h.i; } }
    return best;
}
static void lv_hc_button(LvBand &B, const LvRect &r, const char *l, uint16_t c, bool on)   /* the radar's panel-button style, 32 px tall */
{
    const int w = r.x1 - r.x0 + 1, h = r.y1 - r.y0 + 1;
    b_fill(B, r.x0, r.y0, w, h, on ? lv_dim(c, 3, 8) : 0x0000); b_frame(B, r.x0, r.y0, w, h, c); b_frame(B, r.x0 + 2, r.y0 + 2, w - 4, h - 4, lv_dim(c, 3, 8));
    b_text(B, r.x0 + (w - (int)strlen(l) * 6 + 1) / 2, r.y0 + (h - 7) / 2, l, on ? lv_hex(0xffffff) : c);
}
static void lv_hc_ctext(LvBand &B, int y, const char *s, uint16_t c) { b_text35(B, 120 - lv_w35(s) / 2, y, s, c); }
