#if defined(BOTCORPS_ADV_LAND) && BOTCORPS_ADV_LAND && defined(BOTCORPS_CYD_LIVESCAN) && BOTCORPS_CYD_LIVESCAN
/*
 * Cardputer Adv landscape dual glue for BOTcyd v1.2.37 (env cardputer-adv-land / -launcher), LOCKED layout rev6.6
 * (tag lock/botcyd-adv-landscape-rev6.6). Derived from src/live/lv_ui.cpp (CYD glue, v1.2.37 5049370): same radio task,
 * NVS, CONTROLbot hooks. Differences: the UI's portrait 240x320 frames go to lv_land66.h, which drives
 *   EXT ILI9341 320x240 (SPI3) = the rev6.6 landscape home page, INT ST7789 240x135 = the bot's panel, 1:1 font.
 * Sub-screens (not yet in the landscape layout) show the portrait UI 3/4-scaled on EXT with a keyboard tap cursor.
 * No touch glass: CALbot is skipped, taps come from the keyboard. No SD in this build (HACKbot slots fall back to NVS).
 * Original CYD notes follow.
 *
 * CYD glue for the live-scan build (env cyd_livescan): ROM tinfl for the packed CONTROLbot / pager assets,
 * pushImage/DMA, release-fired taps, NVS theme (v1.2.28: the lk_blob_live clip blob and its palette path are
 * removed; no reachable screen played a clip), plus the real radios behind LvRadio:
 *   WiFi : warm async scanning on Core 0, epoch-tagged result handoff.
 *   BLE  : warm NimBLE async scanning on Core 0; no driver calls on the UI core.
 *   DEAUTH watch: passive promiscuous mgmt filter, channel hop 1-13, counts 0xC0/0xA0
 *          subtypes. Receive only, nothing is transmitted.
 * Only one stack is initialized; same-mode scans reuse it until STOP or a mode switch.
 */
#include <Arduino.h>
#include <Preferences.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <esp_partition.h>
#include <esp_ota_ops.h>
#include <esp_sleep.h>
#include <NimBLEDevice.h>
#include <M5Cardputer.h>
#include "display/botcorps_display.h"
#include "live/lv_ui.h"
#include "live/lv_core.h"
#include "live/lv_land66.h"
#include "live/lv_tapfilt.h"   /* v1.2.10: shared tap filter (sample between Dojo bands) */
extern "C" {
#include "miniz.h" /* esp_rom/include: ROM tinfl */
}

static tinfl_decompressor s_infl;
static uint8_t s_buf[LK_INFL_CAP];

static int lv_infl(const uint8_t *src, uint32_t len, uint8_t *dst, uint32_t cap)
{
    tinfl_init(&s_infl);
    size_t in = len, out = cap;
    tinfl_status st = tinfl_decompress(&s_infl, src, &in, dst, dst, &out, TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF);
    return st == TINFL_STATUS_DONE ? (int)out : -1;
}

/* ---------------- Adv output ---------------- */
static uint32_t s_px_pushed = 0;
static bool s_home = false;          /* EXT currently holds the rev6.6 landscape page */
static int s_cx = 120, s_cy = 160;   /* keyboard tap cursor (portrait coords), sub-screens */
#define ADV_FB_X 70                  /* sub-screen fallback: portrait 3/4 scaled = 180x240 at x70 */
static uint16_t s_cur_under[2][11];  /* EXT px under the cursor cross (h, v) */
static inline int adv_cur_hit(int ex, int ey, int *k, int *i)
{
    const int cx = ADV_FB_X + s_cx * 3 / 4, cy = s_cy * 3 / 4;
    if (ey == cy && ex >= cx - 5 && ex <= cx + 5) { *k = 0; *i = ex - (cx - 5); return 1; }
    if (ex == cx && ey >= cy - 5 && ey <= cy + 5) { *k = 1; *i = ey - (cy - 5); return 1; }
    return 0;
}
static const uint16_t ADV_CUR_C = 0xFFE0;
/* sub-screens: stream each portrait band straight to EXT, nearest 3/4 (dest j <- src j*4/3) */
static void adv_fallback_band(int x, int y, int w, int h, const uint16_t *px)
{
    if (!botcorps_dual_ok()) return;
    auto &ext = botcorps_content();
    static uint16_t line[180];
    int j = (y * 3 + 3) / 4; if (j * 4 / 3 < y) ++j;
    for (; j < 240; ++j) {
        const int sy = j * 4 / 3; if (sy >= y + h) break; if (sy < y) continue;
        int i0 = -1, n = 0;
        for (int i = 0; i < 180; ++i) {
            const int sx = i * 4 / 3; if (sx < x || sx >= x + w) { if (i0 >= 0) break; continue; }
            if (i0 < 0) i0 = i;
            uint16_t v = px[(sy - y) * w + (sx - x)]; int k, q;
            if (adv_cur_hit(ADV_FB_X + i, j, &k, &q)) { s_cur_under[k][q] = v; v = ADV_CUR_C; }
            line[n++] = v;
        }
        if (n) { ext.pushImage(ADV_FB_X + i0, j, n, 1, (const lgfx::rgb565_t *)line); s_px_pushed += n; }
    }
}
static void adv_cursor_move(int dx, int dy)
{
    if (!botcorps_dual_ok()) return;
    auto &ext = botcorps_content();
    const int cx = ADV_FB_X + s_cx * 3 / 4, cy = s_cy * 3 / 4;
    ext.startWrite();
    for (int i = 0; i < 11; ++i) { ext.drawPixel(cx - 5 + i, cy, s_cur_under[0][i]); ext.drawPixel(cx, cy - 5 + i, s_cur_under[1][i]); }
    s_cx += dx; s_cy += dy;
    if (s_cx < 5) s_cx = 5; if (s_cx > 234) s_cx = 234; if (s_cy < 5) s_cy = 5; if (s_cy > 314) s_cy = 314;
    const int nx = ADV_FB_X + s_cx * 3 / 4, ny = s_cy * 3 / 4;
    for (int i = 0; i < 11; ++i) { s_cur_under[0][i] = 0; s_cur_under[1][i] = 0; }
    ext.drawFastHLine(nx - 5, ny, 11, ADV_CUR_C); ext.drawFastVLine(nx, ny - 5, 11, ADV_CUR_C);
    ext.endWrite();
    lv_enter = true;   /* repaint the screen once so the px under the new cross are captured */
}
static void ui_blit(int x, int y, int w, int h, const uint16_t *px)
{
    l66_port_blit(x, y, w, h, px);
    if (lv_scr != LV_SC_HOME) { s_home = false; adv_fallback_band(x, y, w, h, px); }
}
static void ui_dma_flush(void) {}
static void ui_live_end(void) {}

/* the rev6.6 landscape home: EXT + INT from lv_land66.h after every UI tick */
static void adv_push_ext_rows(int y0, int y1, int x0, int x1, int page)
{
    if (!botcorps_dual_ok()) return;
    auto &ext = botcorps_content();
    static uint16_t row[L66_EW];
    ext.startWrite();
    for (int y = y0; y <= y1; ++y) { l66_ext_row(y, row, page); ext.pushImage(x0, y, x1 - x0 + 1, 1, (const lgfx::rgb565_t *)(row + x0)); }
    ext.endWrite();
    s_px_pushed += (uint32_t)((y1 - y0 + 1) * (x1 - x0 + 1));
}
static void adv_push_int(void)
{
    auto &m = botcorps_menu();
    static uint16_t row[L66_IW];
    m.startWrite();
    for (int y = 0; y < L66_IH; ++y) { l66_int_row(y, row); m.pushImage(0, y, L66_IW, 1, (const lgfx::rgb565_t *)row); }
    m.endWrite();
}
static void adv_int_help(void)
{
    auto &m = botcorps_menu();
    m.startWrite(); m.fillScreen(0x0000); m.setFont(&fonts::Font0); m.setTextSize(1); m.setTextColor(0xFFFF, 0x0000);
    m.setCursor(4, 6);   m.printf("BOTcyd %s  ADV landscape", LV_VERSION);
    m.setCursor(4, 22);  m.printf("SUB-SCREEN (portrait view)  scr %d", (int)lv_scr);
    m.setCursor(4, 44);  m.print("Fn ; . , /   move tap cursor");
    m.setCursor(4, 56);  m.print("Shift + Fn    move x4");
    m.setCursor(4, 68);  m.print("Enter         tap at cursor");
    m.setCursor(4, 80);  m.print("` or Del      back");
    m.setCursor(4, 104); m.print("rev6.6 landscape: home pages");
    m.endWrite();
}
static void adv_frame_out(void)
{
    static int s_page = -1, s_slot = -1;
    if (lv_scr != LV_SC_HOME) {
        static int s_last = -1;
        if (s_last != (int)lv_scr) { s_last = (int)lv_scr; adv_int_help(); if (botcorps_dual_ok()) botcorps_content().fillScreen(0x0000); lv_enter = true; }
        s_page = -1; return;
    }
    const bool settled = !lv_pg_anim && !lv_pg_dragging;
    const int page = lv_pg_page, slot = lv_cb_slot();
    const bool full = !s_home || page != s_page || slot != s_slot;
    if (!settled) return;
    /* entry / page change / theme change: that tick blitted the whole portrait page, so every capture is current */
    if (full) l66_dirty |= L66_D_FACE | L66_D_PAN | L66_D_BAN;
    const uint8_t d = l66_update(page, true);
    if (full) {
        s_home = true; s_page = page; s_slot = slot;
        adv_push_ext_rows(0, L66_EH - 1, 0, L66_EW - 1, page);
        adv_push_int();
        return;
    }
    if (d & L66_D_TPL) { adv_push_ext_rows(0, L66_EH - 1, 0, L66_EW - 1, page); if (d & L66_D_PAN) adv_push_int(); return; }   /* rev6.8 themed chrome */
    if (d & L66_D_BAN) adv_push_ext_rows(1, 23, 1, 318, page);
    if (d & L66_D_FACE) adv_push_ext_rows(L66_WY, L66_WY + L66_WS - 1, L66_WX, L66_WX + L66_WS - 1, page);
    if (d & L66_D_PAN) adv_push_int();
}

static const LkIo s_io{lv_infl, s_buf};

static bool s_tdown = false; static int s_tx = 0, s_ty = 0;   /* live finger state for lv_touch (radar hold-to-lock) */
static LvTapFilt s_tf = {};   /* v1.2.10: the old lv_read_tap statics, now shared with the Dojo band hook */
static void lv_touch_sample(void)
{
    int tx = 0, ty = 0;
    const bool down = false;   /* Adv: no touch glass */
    s_tdown = down; if (down) { s_tx = tx; s_ty = ty; }
    lv_tf_sample(s_tf, down, tx, ty, millis());
}
static bool lv_read_tap(int *ox, int *oy)
{
    lv_touch_sample();
    return lv_tf_take(s_tf, ox, oy);
}
#if LV_MO_INSIDE
/* v1.2.10 (Mobandy 2026-11-19 "DEVICEdojo totally doesn't operate"): the Dojo frame is long on the CYD, and touch was
 * only read between frames, so a normal tap went down AND up inside one frame and was never seen. While the Dojo
 * draws, read the touch panel after every band (touch is on its own VSPI bus, bus_shared=false; no draw changes).
 * Also the only safe place to hand the emblem cache back for a radio init: between bands no emblem pointer is live. */
static void ui_band_hook(void)
{
    if (!lv_band_touch_scr()) return;   /* v1.2.30: the GIBSON radar too (was the Dojo only) */
    lv_touch_sample();
    if (lv_scr == LV_SC_MO) mo_emb_service();
}
#endif

static void heap_log(const char *tag)
{
    Serial.printf("[live] heap %s free=%u min=%u largest=%u\n", tag, (unsigned)ESP.getFreeHeap(),
                  (unsigned)ESP.getMinFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
}

/* The UI owns requests; only this Core 0 task owns either radio driver. */
enum { LV_RK_NONE, LV_RK_WIFI, LV_RK_BLE, LV_RK_DEAUTH };
static TaskHandle_t s_radio_task = nullptr;
static portMUX_TYPE s_radio_mux = portMUX_INITIALIZER_UNLOCKED;
struct RadioRequest { int kind; uint32_t epoch, ms; };
static RadioRequest s_request = {LV_RK_NONE, 0, 0};
static LvFind s_radio_batch[LV_MAXF], s_radio_work[LV_MAXF];
static uint32_t s_batch_epoch = 0;
static int s_batch_n = 0;
static bool s_batch_ready = false;
static uint32_t s_deauth = 0, s_mgmt = 0;
static uint8_t s_ch = 1;
static bool s_deauth_done = false;
/* v1.2.28: the last radio failure, written by the radio task under s_radio_mux, read by the UI through r_sys(5) into the LOGbot log */
static char s_radio_err[56] = "";
static void radio_fail(const char *what, int code)
{
    char b[56];
    char c[12] = ""; if (code) snprintf(c, sizeof c, " %d", code);   /* esp_err_t / Arduino return code when the call gives one */
    snprintf(b, sizeof b, "%s%s h%uK b%uK", what, c, (unsigned)(ESP.getFreeHeap() / 1024),
             (unsigned)(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL) / 1024));   /* h = free heap, b = largest block */
    portENTER_CRITICAL(&s_radio_mux);
    memcpy(s_radio_err, b, sizeof b);
    portEXIT_CRITICAL(&s_radio_mux);
    Serial.printf("[live] radio FAIL: %s\n", b);
}

static RadioRequest radio_request(void)
{
    portENTER_CRITICAL(&s_radio_mux);
    const RadioRequest r = s_request;
    portEXIT_CRITICAL(&s_radio_mux);
    return r;
}
static int r_request(int kind, uint32_t ms)
{
    if (!s_radio_task) return -2;
#ifdef LV_QEMU_TOUR
    if (kind != LV_RK_NONE) return -2;   /* QEMU has no working radio PHY */
#endif
    portENTER_CRITICAL(&s_radio_mux);
    s_request.kind = kind; ++s_request.epoch; s_request.ms = ms;
    s_batch_ready = false; s_batch_n = 0;
    s_deauth_done = false;
    if (kind == LV_RK_DEAUTH) { s_deauth = s_mgmt = 0; s_ch = 1; }
    portEXIT_CRITICAL(&s_radio_mux);
    xTaskNotifyGive(s_radio_task);
    return 0;
}
static void r_stop(void) { (void)r_request(LV_RK_NONE, 0); }
static int r_wifi_start(void) { return r_request(LV_RK_WIFI, 0); }
static int r_ble_start(uint32_t ms) { return r_request(LV_RK_BLE, ms); }
static int r_deauth_start(uint32_t ms) { return r_request(LV_RK_DEAUTH, ms); }
static int r_poll(int kind, LvFind *out, int max)
{
    int n = -1;
    portENTER_CRITICAL(&s_radio_mux);
    if (s_request.kind == kind && s_batch_ready && s_batch_epoch == s_request.epoch) {
        n = s_batch_n < max ? s_batch_n : max;
        if (n > 0) memcpy(out, s_radio_batch, n * sizeof(LvFind));
        s_batch_ready = false;
    }
    portEXIT_CRITICAL(&s_radio_mux);
    return n;
}
static int r_wifi_poll(LvFind *out, int max) { return r_poll(LV_RK_WIFI, out, max); }
static int r_ble_poll(LvFind *out, int max) { return r_poll(LV_RK_BLE, out, max); }
static int r_deauth_poll(uint32_t *d, uint32_t *m, uint8_t *ch)
{
    portENTER_CRITICAL(&s_radio_mux);
    *d = s_deauth; *m = s_mgmt; *ch = s_ch;
    const bool done = s_deauth_done;
    const bool failed = s_batch_ready && s_batch_epoch == s_request.epoch && s_batch_n < -1;
    portEXIT_CRITICAL(&s_radio_mux);
    return failed ? -2 : done ? 0 : -1;
}
static void radio_publish(const RadioRequest &r, int n)
{
    portENTER_CRITICAL(&s_radio_mux);
    if (r.epoch == s_request.epoch && r.kind == s_request.kind) {
        if (n > 0) memcpy(s_radio_batch, s_radio_work, n * sizeof(LvFind));
        s_batch_n = n; s_batch_epoch = r.epoch; s_batch_ready = true;
    }
    portEXIT_CRITICAL(&s_radio_mux);
}
static void wifi_off(void)
{
    esp_wifi_set_promiscuous(false);
    esp_wifi_scan_stop(); WiFi.scanDelete(); WiFi.mode(WIFI_OFF);
}
static void ble_off(void)
{
    if (!NimBLEDevice::isInitialized()) return;
    NimBLEScan *sc = NimBLEDevice::getScan();
    if (sc->isScanning()) sc->stop();
    sc->clearResults(); NimBLEDevice::deinit(true);
}
static int radio_wifi_results(LvFind *out, int max, int sc)
{
    int n = 0;
    for (int i = 0; i < sc && n < max; ++i) {
        LvFind &f = out[n];
        memset(&f, 0, sizeof f);
        String ssid = WiFi.SSID(i);
        snprintf(f.name, sizeof f.name, "%s", ssid.c_str());
        const uint8_t *b = WiFi.BSSID(i);
        if (b) memcpy(f.mac, b, 6);
        f.rssi = (int8_t)WiFi.RSSI(i);
        f.ch = (uint8_t)WiFi.channel(i);
        f.auth = (uint8_t)WiFi.encryptionType(i); /* raw wifi_auth_mode_t, as lv_auth_name expects */
        f.kind = LV_K_WIFI;
        f.mfg = 0xFFFF;
        ++n;
    }
    return n;
}
static const uint16_t BLE_SVC16[] = {0xFD5A, 0xFEED, 0xFFFA, 0xFD44, 0xFE2C, 0xFD6F, 0xFE9F, 0x180F, 0x1812};
static int radio_ble_results(LvFind *out, int max, NimBLEScan *sc)
{
    NimBLEScanResults r = sc->getResults();
    int n = 0;
    for (int i = 0; i < r.getCount() && n < max; ++i) {
        const NimBLEAdvertisedDevice *d = r.getDevice(i);
        if (!d) continue;
        LvFind &f = out[n];
        memset(&f, 0, sizeof f);
        if (d->haveName()) snprintf(f.name, sizeof f.name, "%s", d->getName().c_str());
        const uint8_t *a = d->getAddress().getVal(); /* little-endian */
        for (int k = 0; k < 6; ++k) f.mac[k] = a[5 - k];
        f.rssi = (int8_t)d->getRSSI();
        f.kind = LV_K_BLE;
        f.mfg = 0xFFFF;
        if (d->haveManufacturerData()) {
            std::string m = d->getManufacturerData();
            if (m.size() >= 2) f.mfg = (uint16_t)((uint8_t)m[0] | ((uint8_t)m[1] << 8));
            if (f.mfg == 0x004C && m.size() >= 3) f.apple = (uint8_t)m[2];
        }
        for (const uint16_t u : BLE_SVC16) {
            const NimBLEUUID id(u);
            bool hit = d->isAdvertisingService(id);
            for (int k = 0; !hit && k < (int)d->getServiceDataCount(); ++k) hit = d->getServiceDataUUID(k) == id;
            if (hit) { f.svc = u; break; }
        }
        ++n;
    }
    return n;
}
static void IRAM_ATTR promisc_cb(void *buf, wifi_promiscuous_pkt_type_t type)
{
    if (type != WIFI_PKT_MGMT) return;
    const wifi_promiscuous_pkt_t *p = (const wifi_promiscuous_pkt_t *)buf;
    if (p->rx_ctrl.sig_len < 2) return;
    portENTER_CRITICAL(&s_radio_mux);
    ++s_mgmt;
    if (p->payload[0] == 0xC0 || p->payload[0] == 0xA0) ++s_deauth;
    portEXIT_CRITICAL(&s_radio_mux);
}
#if LV_MO_INSIDE
static void mo_emb_request_free(void)   /* radio core: ask the UI core to free the Dojo emblems, wait <= 2 s */
{
    mo_emb_hold = true; mo_emb_free_req = true;
    for (int k = 0; k < 400 && mo_emb_free_req; ++k) vTaskDelay(pdMS_TO_TICKS(5));
}
static void mo_emb_release(void) { mo_emb_hold = false; }
#else
static void mo_emb_request_free(void) {}
static void mo_emb_release(void) {}
#endif
static void radio_heap_prep(const char *tag)
{
    mo_emb_request_free();   /* v1.2.10: the UI core frees the Dojo emblems between bands (was a cross-core free mid-draw) */
    /* v1.2.28: same for the pager slide cache + CONTROLbot panel: this used to call lv_pg_leave_cache() here, on Core 0,
     * while the UI core could be mid-draw from those buffers. Ask the UI core (top of lv_tick), hold re-allocation, wait <= 2 s. */
    lv_heap_hold = true; lv_heap_free_req = true;
    for (int k = 0; k < 400 && lv_heap_free_req; ++k) vTaskDelay(pdMS_TO_TICKS(5));
    heap_log(tag);
}
static void radio_heap_release(void) { mo_emb_release(); lv_heap_hold = false; }

static void lv_radio_task(void *)
{
    int warm = LV_RK_NONE;
    uint32_t epoch = 0, end = 0, hop = 0;
    bool scanning = false, failed = false;
    for (;;) {
        const RadioRequest r = radio_request();
        if (r.kind != warm || r.epoch != epoch) {
            if (warm != r.kind || failed) {
                if (warm == LV_RK_BLE) ble_off();
                else if (warm != LV_RK_NONE) wifi_off();
                warm = LV_RK_NONE; failed = false;
                // The previous stack is fully deinitialized before the other can be initialized.
                if (r.kind == LV_RK_BLE) {
                    radio_heap_prep("scan prep BLE");
                    failed = !NimBLEDevice::init("");
                    radio_heap_release();
                    if (failed) radio_fail("BLE init", 0);
                    Serial.printf("[live] NimBLE init %s heap free=%u largest=%u\n", failed ? "FAIL" : "ok",
                                  (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
                    if (!failed) {
                        NimBLEScan *sc = NimBLEDevice::getScan();
                        sc->setActiveScan(true); sc->setInterval(100); sc->setWindow(99); sc->setMaxResults(LV_MAXF);
                    }
                } else if (r.kind != LV_RK_NONE) {
                    radio_heap_prep("scan prep WIFI");
                    WiFi.persistent(false); failed = !WiFi.mode(WIFI_STA);
                    radio_heap_release();
                    if (failed) radio_fail("WIFI init", 0);
                    Serial.printf("[live] WiFi.mode STA %s heap free=%u largest=%u\n", failed ? "FAIL" : "ok",
                                  (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
                    if (!failed) WiFi.disconnect(false, false);
                }
                warm = r.kind;
            } else if (scanning) {
                if (warm == LV_RK_WIFI) { esp_wifi_scan_stop(); WiFi.scanDelete(); }
                if (warm == LV_RK_BLE) { NimBLEDevice::getScan()->stop(); NimBLEDevice::getScan()->clearResults(); }
            }
            epoch = r.epoch; scanning = false;
            end = millis() + r.ms; hop = millis();
            if (warm == LV_RK_DEAUTH && !failed) {
                wifi_promiscuous_filter_t flt = {.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT};
                esp_wifi_set_promiscuous_filter(&flt); esp_wifi_set_promiscuous_rx_cb(promisc_cb);
                const esp_err_t pe = esp_wifi_set_promiscuous(true);
                failed = pe != ESP_OK;
                if (failed) radio_fail("PROMISC err", (int)pe);
            }
            if (failed) { Serial.printf("[live] radio mode %d init failed heap free=%u largest=%u\n", warm,
                                          (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)); radio_publish(r, -2); }
        }
        if (warm == LV_RK_NONE || failed) { ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(200)); continue; }
        if (warm == LV_RK_WIFI) {
            if (!scanning) {
                heap_log("scan start WIFI");
                const int ret = WiFi.scanNetworks(true, true);
                scanning = ret != WIFI_SCAN_FAILED;
                Serial.printf("[live] WiFi.scanNetworks ret=%d (FAILED=%d) heap free=%u largest=%u\n", ret, (int)WIFI_SCAN_FAILED,
                              (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
                if (!scanning) { radio_fail("WIFI scan start", ret); failed = true; radio_publish(r, -2); }
            } else {
                const int n = WiFi.scanComplete();
                if (n != WIFI_SCAN_RUNNING) {
                    if (n < 0) { radio_fail("WIFI scan end", n); failed = true; radio_publish(r, -2); }
                    else radio_publish(r, radio_wifi_results(s_radio_work, LV_MAXF, n));
                    WiFi.scanDelete(); scanning = false;
                }
            }
        } else if (warm == LV_RK_BLE) {
            NimBLEScan *sc = NimBLEDevice::getScan();
            if (!scanning) {
                // Installed NimBLE 2.x: duration is milliseconds; start is non-blocking.
                heap_log("scan start BLE");
                scanning = sc->start(r.ms ? r.ms : 5000, false, true);
                end = millis() + (r.ms ? r.ms : 5000) + 500;
                Serial.printf("[live] NimBLE scan start %s heap free=%u largest=%u\n", scanning ? "ok" : "FAIL",
                              (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
                if (!scanning) { radio_fail("BLE scan start", 0); failed = true; radio_publish(r, -2); }
            } else if (!sc->isScanning() || (int32_t)(millis() - end) >= 0) {
                if (sc->isScanning()) sc->stop();
                radio_publish(r, radio_ble_results(s_radio_work, LV_MAXF, sc));
                sc->clearResults(); scanning = false;
            }
        } else {
            const uint32_t now = millis();
            if ((int32_t)(now - hop) >= 0) {
                portENTER_CRITICAL(&s_radio_mux);
                const uint8_t ch = s_ch = s_ch >= 13 ? 1 : s_ch + 1;
                portEXIT_CRITICAL(&s_radio_mux);
                esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE); hop = now + 120;
            }
            if ((int32_t)(now - end) >= 0) {
                wifi_off(); warm = LV_RK_NONE;
                portENTER_CRITICAL(&s_radio_mux);
                if (r.epoch == s_request.epoch) { s_request.kind = LV_RK_NONE; s_deauth_done = true; }
                portEXIT_CRITICAL(&s_radio_mux);
            }
        }
        // Notification interrupts this wait on STOP/mode changes; never block the UI core.
        ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(20));
    }
}

static void r_sys(int what, char *out, int n)
{
    switch (what) {
    case 0:
        snprintf(out, n, "heap %u free, min %u, big %u", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(),
                 (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
        break;
    case 1:
        snprintf(out, n, "%s rev%d %uMHz", ESP.getChipModel(), (int)ESP.getChipRevision(), (unsigned)ESP.getCpuFreqMHz());
        break;
    case 2: {
        static const char *const R[] = {"unknown", "power-on", "ext", "sw", "panic", "int-wdt", "task-wdt", "wdt",
                                        "deepsleep", "brownout", "sdio"};
        const int r = (int)esp_reset_reason();
        snprintf(out, n, "reset: %s", r >= 0 && r <= 10 ? R[r] : "other");
        break;
    }
    case 3:
        snprintf(out, n, "flash %uKB app %uKB", (unsigned)(ESP.getFlashChipSize() / 1024), (unsigned)(ESP.getSketchSize() / 1024));
        break;
    case 5: {   /* v1.2.28: last radio failure (radio task), for the LOGbot log */
        char b[56];
        portENTER_CRITICAL(&s_radio_mux);
        memcpy(b, s_radio_err, sizeof b);
        portEXIT_CRITICAL(&s_radio_mux);
        snprintf(out, n, "%s", b);
        break;
    }
    default:
        snprintf(out, n, "adv landscape keyboard (no touch)");
        break;
    }
}

static void r_save_theme(int t)
{
    Preferences prefs;
    if (prefs.begin("botcorps", false)) { prefs.putUChar("lktheme", (uint8_t)t); prefs.end(); }
}

/* CALbot result: apply the 8-point matrix now, then persist with the SAME keys and order as
 * botcorps_cyd_run_touch_cal(): remove cv, tcal=1, c0..c7, cv=3 LAST (a partial write can't pass has_valid_cal). */
static bool r_cal_save(const uint16_t c8[8])
{
    (void)c8; Serial.println("[adv] CALbot: no touch glass on Adv, nothing saved");
    return false;
}

/* CONTROLbot ORIENT: 0 = setRotation(2) (portrait, USB at the bottom, default), 1 = setRotation(0) (flipped 180).
 * Touch follows the panel rotation inside LovyanGFX; the native-order c0..c7 cal stays valid either way. */
static void r_set_rot(int flip)
{
    /* Adv stays landscape (rev6.6). ORIENT only keeps its NVS value. */
    Preferences prefs;
    if (prefs.begin("botcorps", false)) { prefs.putUChar("lkrot", (uint8_t)(flip ? 1 : 0)); prefs.end(); }
    Serial.printf("[adv] ORIENT %s saved, glass stays landscape\n", flip ? "FLIP" : "PORT");
}

/* radar IGNORE / WATCH lists: 6-byte MACs back to back in NVS "botcorps" (keys rdign / rdwat) */
static int r_mac_load(const char *key, uint8_t *out, int max)
{
    Preferences prefs; if (!prefs.begin("botcorps", true)) return 0;
    const size_t n = prefs.isKey(key) ? prefs.getBytes(key, out, (size_t)max * 6) : 0; prefs.end(); return (int)(n / 6);
}
static void r_mac_save(const char *key, const uint8_t *macs, int n)
{
    Preferences prefs; if (!prefs.begin("botcorps", false)) return;
    if (n > 0) prefs.putBytes(key, macs, (size_t)n * 6); else prefs.remove(key);
    prefs.end(); Serial.printf("[live] NVS %s = %d MACs\n", key, n);
}

#if LV_DL_GAME
#include <SD.h>
/* v1.2.17 HACKbot save slots (locked 2026-11-20): SD /BOTcorps/hackbot/slot1.sav..slot3.sav (16-byte HB1 record), NVS
 * "botcorps" hbsl1..hbsl3 only when there is no SD. CYD ESP32-2432S028 TF slot: CS 5, SCK 18, MISO 19, MOSI 23 on the
 * Arduino VSPI SPIClass (SPI). The XPT2046 touch shares that peripheral on its own pins (25/32/39, CS 33) through
 * LovyanGFX, so the card is mounted only for the few ms of a load/save, then unmounted and the touch bus re-initialised
 * (Touch_XPT2046::init re-runs SPI.begin(25,39,32)). The panel is on HSPI and is not touched. Never formats the card
 * (format_if_empty=false), never writes outside /BOTcorps/hackbot, so the Launcher's SD files are left alone. */
/* Adv: SD (GPIO12 on the EXT panel's SPI3) is not mounted by this build; saves use NVS, LOGbot shows no SD. */
static bool cyd_sd_open(void) { return false; }
static void cyd_sd_close(void) {}
static void r_dl_path(int i, char *o, int n) { snprintf(o, n, LV_DL_SAV_NAME, i + 1); }
static void r_dl_key(int i, char *o, int n) { snprintf(o, n, "hbsl%d", i + 1); }
static int r_dl_load(uint8_t raw[LV_DL_NSLOT][16], bool have[LV_DL_NSLOT])
{
    int src = -1;
    if (cyd_sd_open()) {
        src = 1;
        for (int i = 0; i < LV_DL_NSLOT; ++i) {
            char p[40]; r_dl_path(i, p, sizeof p);
            if (!SD.exists(p)) continue;
            File f = SD.open(p, FILE_READ);
            if (f) { have[i] = f.read(raw[i], 16) == 16; f.close(); }
        }
        cyd_sd_close();
    } else {
        cyd_sd_close();
        Preferences prefs;
        if (prefs.begin("botcorps", true)) {
            src = 0;
            for (int i = 0; i < LV_DL_NSLOT; ++i) {
                char k[8]; r_dl_key(i, k, sizeof k);
                have[i] = prefs.isKey(k) && prefs.getBytes(k, raw[i], 16) == 16;
            }
            prefs.end();
        }
    }
    Serial.printf("[live] HACKbot slots load from %s: %d %d %d\n", src == 1 ? "SD /BOTcorps/hackbot" : src == 0 ? "NVS hbsl" : "NONE",
                  (int)have[0], (int)have[1], (int)have[2]);
    return src;
}
static int r_dl_save(int i, const uint8_t raw[16])
{
    char p[40]; r_dl_path(i, p, sizeof p);
    bool ok = false;
    if (cyd_sd_open()) {
        if (!SD.exists("/BOTcorps")) SD.mkdir("/BOTcorps");
        if (!SD.exists(LV_DL_SAV_DIR)) SD.mkdir(LV_DL_SAV_DIR);
        File f = SD.open(p, FILE_WRITE);
        if (f) { ok = f.write(raw, 16) == 16; f.close(); }
        if (ok) {   /* read back */
            uint8_t rb[16] = {0}; File g = SD.open(p, FILE_READ);
            ok = g && g.read(rb, 16) == 16 && !memcmp(rb, raw, 16); if (g) g.close();
        }
    }
    cyd_sd_close();
    if (ok) { Serial.printf("[live] HACKbot slot %d -> SD %s OK\n", i + 1, p); return 1; }
    Preferences prefs; char k[8]; r_dl_key(i, k, sizeof k);
    const bool nv = prefs.begin("botcorps", false) && prefs.putBytes(k, raw, 16) == 16; prefs.end();
    Serial.printf("[live] HACKbot slot %d -> SD failed/absent, NVS %s %s\n", i + 1, k, nv ? "OK" : "FAIL");
    return nv ? 0 : -1;
}
#endif

#if LV_CYD27_LOGSUB
#if !LV_DL_GAME
static bool cyd_sd_open(void) { return false; }
static void cyd_sd_close(void) {}
#endif
/* v1.2.26 LOGbot subscreen health + SAVE. Same mount-briefly rule as the HACKbot slots (touch shares VSPI): mount,
 * read / write, unmount, touch re-init. Writes only /logs/logbot_<n>.txt (n = first free 1..999), never deletes. */
static uint32_t r_log_heap(void) { return ESP.getFreeHeap(); }
static int r_log_sd(uint32_t *free_mb, uint32_t *size_mb)
{
    const uint32_t t0 = millis();
    int r = 0;
    if (cyd_sd_open()) {
        const uint64_t sz = SD.totalBytes(), used = SD.usedBytes();
        *size_mb = (uint32_t)(sz >> 20); *free_mb = (uint32_t)((sz - (used < sz ? used : sz)) >> 20); r = 1;
    }
    cyd_sd_close();
    Serial.printf("[live] LOGbot SD %s free=%luMB size=%luMB (%lu ms)\n", r ? "mounted" : "absent", (unsigned long)*free_mb, (unsigned long)*size_mb, (unsigned long)(millis() - t0));
    return r;
}
static int r_log_save(int filt, uint32_t from, uint32_t to, char *path, int n)
{
    static const char *const K[3] = {"WIFI", "BLE", "SYS"};
    int lines = 0, ok = 0;
    if (cyd_sd_open()) {
        if (!SD.exists("/logs")) SD.mkdir("/logs");
        int k = 1; for (; k < 1000; ++k) { snprintf(path, n, "/logs/logbot_%d.txt", k); if (!SD.exists(path)) break; }
        if (k < 1000) {
            File f = SD.open(path, FILE_WRITE);
            if (f) {
                /* v1.2.32 fix: count the bytes printf really wrote. f.size() on a file still open for write is stat() of the
                 * FAT dir entry, which FatFs only updates on sync/close, so it read 0 and every SAVE showed SD ERR. */
                size_t wrote = f.printf("# BOTcorps CYD %s LOGbot log, filter %s, saved at uptime %lus\n", LV_VERSION, filt == 0 ? "ALL" : K[filt - 1], (unsigned long)(millis() / 1000));
                for (uint32_t q = from; q < to; ++q) {
                    const LvLogE *e = lv_log_at(q); if (!e) continue;
                    if (filt != 0 && (int)e->kind != filt - 1) continue;
                    const uint32_t s = e->ms / 1000;
                    wrote += f.printf("[%lu:%02lu:%02lu] %-4s %s\n", (unsigned long)(s / 3600), (unsigned long)(s / 60 % 60), (unsigned long)(s % 60), K[e->kind % 3], e->t);
                    ++lines;
                }
                f.close();
                File g = SD.open(path, FILE_READ); ok = g && (size_t)g.size() == wrote && wrote > 0; if (g) g.close();   /* read back */
            }
        }
    }
    cyd_sd_close();
    Serial.printf("[live] LOGbot SAVE %s: %d lines %s\n", path, lines, ok ? "OK" : "FAILED");
    return ok ? lines : -1;
}
#endif

#if LV_BG_ENGINE
/* background engine: BG STYLE (0..4, 5 = OFF) + BG COLOR (0..5) in NVS "botcorps" lkbgs / lkbgc */
static void r_bg_save(int style, int col)
{
    Preferences prefs;
    if (prefs.begin("botcorps", false)) { prefs.putUChar("lkbgs", (uint8_t)style); prefs.putUChar("lkbgc", (uint8_t)col); prefs.end(); }
    Serial.printf("[live] NVS BG style=%d col=%d\n", style, col);
}
#endif

#if LV_CB
/* fw-3locks-1116 / v1.2.3: CONTROLbot panel. NVS "botcorps" (cbscan cbvol cbbri cbchime cbtime cbbar cbtone cbsleep).
 * BRIGHT / SLEEP drive the backlight (LovyanGFX setBrightness, GPIO21 PWM). TONE / CHIME use the saved speaker vol (cbvol, no UI). */
static const char *const LV_CB_NVS[8] = {"cbscan","cbvol","cbbri","cbchime","cbtime","cbbar","cbtone","cbsleep"};
static void r_cb_save(const LvCbSet &c)
{
    Preferences prefs;
    if (prefs.begin("botcorps", false)) {
        const uint8_t *v = &c.scan;
        for (int i = 0; i < 8; ++i) prefs.putUChar(LV_CB_NVS[i], v[i]);
        prefs.putUChar("cbcon", lv_cb_contrast);   /* v1.2.36: CONTRST step */
        prefs.end();
    }
    Serial.printf("[live] NVS %u %u %u %u %u %u %u %u\n", c.scan, c.vol, c.bri, c.chime, c.time, c.bar, c.tone, c.sleep);
}
static void r_cb_bright(int pct) { botcorps_menu().setBrightness((uint8_t)(pct * 255 / 100)); }   /* Adv: EXT has no backlight control; INT follows BRIGHT */
/* v1.2.36: CONTRST = ILI9341 GAMSET (0x26). Lovy's panel init already sends GAMSET 0x01 (G2.2) + the E0/E1 tables; this only swaps the curve.
 * Called from a tap (inside startWrite, DMA idle after waitDMA) and once at boot. */
static void r_cb_contrast(int step)
{
    if (step < 0 || step >= LV_CB_NCON) step = 2;
    if (!botcorps_dual_ok()) return;
    auto &ext = botcorps_content();   /* the EXT panel is an ILI9341 too */
    ext.startWrite();
    ext.writeCommand(0x26); ext.writeData(LV_CB_CON_GAMSET[step]);
    ext.endWrite();
    Serial.printf("[live] CONTRST step=%d GAMSET=0x%02X\n", step, (unsigned)LV_CB_CON_GAMSET[step]);
}
static void r_cb_tone(int hz, int vol)
{
    if (hz <= 0 || vol <= 0) { M5Cardputer.Speaker.stop(); return; }
    M5Cardputer.Speaker.setVolume((uint8_t)(vol * 255 / 100));
    M5Cardputer.Speaker.tone((float)hz, 80);
}
/* v1.2.12 CONTROLbot EXIT (Mobandy 2026-11-20 11:03 AM ET). Launcher 3.0 (bmorcelli, support_files/custom_4Mb.csv: nvs, otadata,
 * test @0x10000) keeps itself in the app "test" partition and installs apps into OTA slots. A -full.bin USB flash (huge_app.csv)
 * has no test partition: then there is no Launcher. Nothing is erased or overwritten either way. */
static const esp_partition_t *r_launcher_part(void)
{
    const esp_partition_t *p = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_TEST, NULL);
    if (!p || p == esp_ota_get_running_partition()) return nullptr;
    esp_app_desc_t desc;
    if (esp_ota_get_partition_description(p, &desc) != ESP_OK) return nullptr;   /* blank or invalid image header */
    return p;
}
static void r_cb_exit(void)
{
    const esp_partition_t *L = lv_cb_exit_mode ? r_launcher_part() : nullptr;   /* v1.2.32: the ARE YOU SURE? choice (OFF = power off even with a Launcher) */
    r_stop();   /* radio task idle before sleep */
    if (L) {
        /* v1.2.26 (Mobandy 2026-11-28 "exit to launcher"): NO esp_ota_set_boot_partition here. IDF v5.5.4
         * esp_rewrite_ota_data() masks the subtype with 0x0F, so APP_TEST (0x20) -> slot 0: it returned ESP_OK,
         * rewrote otadata to boot ota_0, and esp_restart() (a software reset, which the Launcher bootloader skips)
         * came straight back into an app, not the Launcher. Launcher 3.0's bootloader opens the Launcher on a
         * power-on reset or a deep-sleep wake (unless its "DeepSleep starts Launcher" option is off), so do that:
         * otadata untouched, 200 ms timer wake. */
        Serial.printf("[live] EXIT: Launcher at 0x%06x -> deep-sleep wake into Launcher\n", (unsigned)L->address);
        Serial.flush();
        botcorps_menu().setBrightness(0);
        esp_sleep_enable_timer_wakeup(200000);
        esp_deep_sleep_start();
    }
    /* no Launcher: power off = deep sleep; the G0 button wakes */
    Serial.println("[adv] EXIT: no Launcher -> deep sleep, G0 wakes"); Serial.flush();
    botcorps_menu().setBrightness(0); botcorps_menu().sleep();
    if (botcorps_dual_ok()) botcorps_content().sleep();
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_0, 0);
    esp_deep_sleep_start();
}
static void r_cb_load(void)
{
    Preferences prefs;
    if (prefs.begin("botcorps", true)) {
        uint8_t *v = &lv_cb_set.scan;
        for (int i = 0; i < 8; ++i) v[i] = prefs.getUChar(LV_CB_NVS[i], v[i]);
        { const uint8_t c = prefs.getUChar("cbcon", 2); lv_cb_contrast = c < LV_CB_NCON ? c : 2; }   /* v1.2.36: CONTRST step (default OFF = G2.2) */
        prefs.end();
    }
}
#endif

static const LvRadio s_radio{r_wifi_start, r_wifi_poll, r_ble_start, r_ble_poll, r_deauth_start, r_deauth_poll,
                             r_stop, r_sys, r_save_theme, r_cal_save, r_set_rot, r_mac_load, r_mac_save
#if LV_BG_ENGINE
                             , r_bg_save
#endif
                             };

static void ui_live_init(void)
{
    static bool initialized = false;
    if (initialized) return;
    initialized = true;
    // Account for every persistent UI allocation BEFORE reserving graphics headroom.
    /* v1.2.4: do not pre-alloc the 32 KB tint shadow; vacate before radio init */
    /* v1.2.28: the 19,190 B HOME port glow buffer (lv_port_under) is gone with the port layer. */
#if LV_RD_CHARGE
    if (!lv_rd_cgb) {
        lv_rd_cgb = (LvRdCgBuf *)malloc(sizeof(LvRdCgBuf));
        if (lv_rd_cgb) { lv_rd_px = lv_rd_cgb->px; lv_rd_py = lv_rd_cgb->py; }
    }
#endif
    if (!s_radio_task && xTaskCreatePinnedToCore(lv_radio_task, "lv_radio", 6144, nullptr, 1, &s_radio_task, 0) != pdPASS)
        Serial.println("[live] radio worker allocation FAILED");
    Serial.printf("[GFX-RAM] adv land66: static band %u B, heap=%u internal8=%u\n", (unsigned)(LV_BAND_PX * 2), (unsigned)ESP.getFreeHeap(),
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
}

void lv_ui_begin(void)
{
    botcorps_menu().setBrightness(0);   /* item 3: dark until the first themed frame is on the glass */
    if (botcorps_dual_ok()) botcorps_content().fillScreen(0x0000);
    botcorps_menu().fillScreen(0x0000);
    Preferences prefs;
#if LV_BG_ENGINE
    int th = 0, rot = 0, bgs = 0, bgc = 0;
    if (prefs.begin("botcorps", true)) { th = prefs.getUChar("lktheme", LV_THEME_DEFAULT); rot = prefs.getUChar("lkrot", 0); bgs = prefs.getUChar("lkbgs", 0); bgc = prefs.getUChar("lkbgc", 0); prefs.end(); }
    lv_rain = bgs < LV_NBGSTYLE; lv_bgstyle = bgs < LV_NBGSTYLE ? bgs : 0; lv_raincol = bgc < LV_NBGCOL ? bgc : 0;   /* background engine (defaults RAIN + GREEN) */
#else
    int th = 0, rot = 0;
    if (prefs.begin("botcorps", true)) { th = prefs.getUChar("lktheme", LV_THEME_DEFAULT); rot = prefs.getUChar("lkrot", 0); prefs.end(); }
#endif
    lv_flip = rot == 1;   /* label only on Adv */
    /* v1.2.22 theme refresh: NEON GRAPE (0), CIRCUIT (22) and SONAR (23) are gone; their indexes now hold CYBER TEAL /
     * VAPOR GRID / AMBER CRT. A theme saved before v1.2.22 (no lkthv key) that points at one of them, or a missing / bad
     * value, boots VAPOR GRID (the new default). lkthv = 22 marks the NVS as migrated so a later pick of 0 / 23 sticks. */
    {
        int thv = 0, had = 0;
        if (prefs.begin("botcorps", true)) { thv = prefs.getUChar("lkthv", 0); had = prefs.isKey("lktheme"); prefs.end(); }
        if (thv != 22) {
            if (!had || th == 0 || th == 22 || th == 23) th = LV_THEME_DEFAULT;
            if (th < 0 || th >= LV_NTHEME_ALL) th = LV_THEME_DEFAULT;
            if (prefs.begin("botcorps", false)) { prefs.putUChar("lktheme", (uint8_t)th); prefs.putUChar("lkthv", 22); prefs.end(); }
        }
    }
    if (th < 0 || th >= LV_NTHEME_ALL) th = LV_THEME_DEFAULT;   /* 0..28 (CONTROLbot themes) */
#if LV_CB
    /* v1.2.33: NV WHITE PHOSPHOR (14) is removed. A saved 14 boots IR WHITE-HOT (17), the one grey theme left, and is written back
     * so the NVS holds a valid theme. No other index moved, so no other saved theme changes. */
    if (th == LV_THEME_GONE) {
        th = LV_THEME_GONE_TO;
        if (prefs.begin("botcorps", false)) { prefs.putUChar("lktheme", (uint8_t)th); prefs.end(); }
    }
#endif
    ui_live_init(); // NVS/display startup allocations are now included in the heap budget.
    if (!l66_init([](size_t n) -> void * { return heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); }))
        Serial.println("[adv] land66 buffers FAILED (EXT/INT landscape off)");
    Serial.printf("[adv] theme=%d EXT %s\n", th, botcorps_dual_ok() ? "320x240" : "MISSING");
    heap_log("begin");
    const bool cal_ok = true;   /* Adv: no touch glass, CALbot is not on the boot path */
    lv_begin(&s_radio, ui_blit, th, millis(), cal_ok);
#if LV_CYD27_LOGSUB
    lv_log_sd_hook = r_log_sd; lv_log_heap_hook = r_log_heap; lv_log_save_hook = r_log_save;
    lv_log_pushf(LV_LOG_SYS, "BOOT v1.2.37 heap %uK", (unsigned)(ESP.getFreeHeap() / 1024));
    lv_log_pushf(LV_LOG_SYS, "ADV landscape rev6.6, keyboard");
#endif
#if LV_MO_INSIDE
    lv_band_hook = ui_band_hook;   /* v1.2.10: Dojo reads touch between bands */
#endif
#if LV_DL_GAME
    lv_dl_io_load_hook = r_dl_load; lv_dl_io_save_hook = r_dl_save;   /* v1.2.17: HACKbot save slots (SD, NVS if no SD) */
#endif
#if LV_CB
    r_cb_load(); lv_cb_apply();   /* backlight stays dark here (hook set below) */
    lv_cb_save_hook = r_cb_save; lv_cb_tone_hook = r_cb_tone;
    lv_cb_has_launcher = r_launcher_part() != nullptr; lv_cb_exit_hook = r_cb_exit; lv_cb_panel_dirty = true;
    Serial.printf("[live] CONTROLbot EXIT: %s\n", lv_cb_has_launcher ? "Launcher found (test partition)" : "NO LAUNCHER (deep-sleep power off)");
#if LV_CYD27_LOGSUB
    lv_log_pushf(LV_LOG_SYS, "EXIT -> %s", lv_cb_has_launcher ? "Launcher" : "power off (no Launcher)");
#endif
#endif
    /* item 3: draw frame 0 of the real (themed) first screen, THEN raise the backlight, so the panel turns on
     * already showing the correct themed frame instead of a black fill or a legacy/unthemed intro. */
    lv_tick(s_io, millis());
    adv_frame_out();
#if LV_CB
    lv_cb_bright_hook = r_cb_bright; r_cb_bright(lv_cb_set.bri);   /* CONTROLbot BRIGHT (NVS cbbri, default 80 %) */
    lv_cb_contrast_hook = r_cb_contrast; if (lv_cb_contrast != 2) r_cb_contrast(lv_cb_contrast);   /* v1.2.36: restore the saved CONTRST curve (default 2 = OFF = the boot curve, nothing sent) */
#else
    botcorps_menu().setBrightness(255);
#endif
}

/* v1.2.11 (Mobandy 2026-11-20 "everything is running horrible"): one serial line per screen every 5 s and on every
 * screen change, so a hardware run gives real numbers for every screen:
 *   [fps] scr=13 pg=-1 ticks=24 avg=41.2ms max=55.0ms fps=19.6 spi=150KB/f heap=41292 largest=29684
 * avg/max = one lv_tick (render + SPI push, the whole UI frame); fps = frames drawn per wall second;
 * spi = panel bytes per tick. Never draws. */
static void ui_fps_log(uint32_t now, uint32_t d)
{
    static uint32_t acc = 0, n = 0, mx = 0, t0 = 0, px0 = 0; static int scr = -1, pg = -1;
    const int pgn = lv_scr == LV_SC_HOME ? lv_pg_page : -1;
    if (scr < 0) { scr = lv_scr; pg = pgn; t0 = now; px0 = s_px_pushed; }
    const bool chg = lv_scr != scr || pgn != pg;
    if (!chg) { acc += d; ++n; if (d > mx) mx = d; }
    if (chg || (int32_t)(now - t0) >= 5000) {
        const uint32_t el = now - t0;
        if (n) Serial.printf("[fps] scr=%d pg=%d ticks=%lu avg=%.1fms max=%.1fms fps=%.1f spi=%luKB/f heap=%u largest=%u\n", scr, pg, (unsigned long)n,
                             acc / 1000.0f / n, mx / 1000.0f, el ? n * 1000.0f / el : 0.0f, (unsigned long)((s_px_pushed - px0) * 2 / n / 1024), (unsigned)ESP.getFreeHeap(), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
        acc = n = mx = 0; t0 = now; px0 = s_px_pushed; scr = lv_scr; pg = pgn;
        if (!chg) return;
        acc = d; n = 1; mx = d;
    }
}
/* Keyboard -> taps. HOME: , / (or Fn+, Fn+/) = left / right pin strip (page), Enter = face, ` / Del = left strip.
 * Sub-screens: Fn+; . , / move the tap cursor (Shift = x4), Enter taps it, ` / Del = Back. */
static Point2D_t s_kprev[16];
static int s_kprev_n = 0;
static void adv_tap(int x, int y)
{
    const char *a = lv_tap(x, y);
    Serial.printf("[adv] tap %d,%d scr=%d -> %s\n", x, y, (int)lv_scr, a ? a : "-");
}
static void adv_keys(void)
{
    const auto &kl = M5Cardputer.Keyboard.keyList();
    bool fn = false, shift = false; int fresh = -1;
    for (int i = 0; i < (int)kl.size(); ++i) {
        const uint8_t v = (uint8_t)M5Cardputer.Keyboard.getKeyValue(kl[i]).value_first;
        if (v == KEY_FN) { fn = true; continue; }
        if (v == KEY_LEFT_SHIFT) { shift = true; continue; }
        if (v == KEY_LEFT_CTRL || v == KEY_OPT || v == KEY_LEFT_ALT) continue;
        bool held = false;
        for (int j = 0; j < s_kprev_n; ++j) if (s_kprev[j] == kl[i]) { held = true; break; }
        if (!held) fresh = i;
    }
    s_kprev_n = 0;
    for (const auto &p : kl) if (s_kprev_n < 16) s_kprev[s_kprev_n++] = p;
    if (fresh < 0) return;
    const uint8_t code = (uint8_t)M5Cardputer.Keyboard.getKeyValue(kl[fresh]).value_first;
    const bool back = code == KEY_BACKSPACE || code == '`';
    if (lv_scr == LV_SC_CAL) { if (back || code == KEY_ENTER) { lv_go(LV_SC_HOME); Serial.println("[adv] CALbot skipped (no touch glass)"); } return; }
    if (lv_scr == LV_SC_HOME && !lv_ls_active() && !lv_mg_active()) {
        if (code == ',') adv_tap(26, 145);
        else if (code == '/') adv_tap(213, 145);
        else if (code == KEY_ENTER) adv_tap(120, 145);
        else if (back) adv_tap(26, 145);
        return;
    }
    const int st = shift ? 24 : 6;
    if (fn && code == ';') adv_cursor_move(0, -st);
    else if (fn && code == '.') adv_cursor_move(0, st);
    else if (fn && code == ',') adv_cursor_move(-st, 0);
    else if (fn && code == '/') adv_cursor_move(st, 0);
    else if (code == KEY_ENTER) adv_tap(s_cx, s_cy);
    else if (back) {
        if (lv_scr == LV_SC_HOME) adv_tap(26, 145);   /* pager sub-screens: left pin strip = Back */
        else { const char *a = lv_back(); Serial.printf("[adv] back -> %s\n", a ? a : "-"); }
    }
}
void lv_ui_loop(void)
{
    static uint32_t next = 0;
#if LV_MO_INSIDE
    mo_emb_service();
#endif
    adv_keys();
    const uint32_t now = millis();
    if ((int32_t)(now - next) < 0) { delay(1); return; }
    if ((int32_t)(now - next) >= 30) next = now;
    next += 30;
    const uint32_t t_us = micros();
    lv_tick(s_io, now);
    adv_frame_out();
    {
        static int last_scr = -1;
        if (lv_scr != last_scr) { char t[16]; snprintf(t, sizeof t, "scr=%d", (int)lv_scr); heap_log(t); last_scr = lv_scr; }
    }
    ui_fps_log(now, micros() - t_us);
}
#endif

