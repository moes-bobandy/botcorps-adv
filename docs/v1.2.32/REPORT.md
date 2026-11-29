# BOTcorps CYD v1.2.32 (branch fw/cyd-v1.2.32-2026-11-29, code commit 5fdf2cf, base v1.2.31 = bcd9c72 / docs c504f91)

SIM-ONLY. NOT tested on a CYD. NOT uploaded to SD, NOT flashed, NOT merged. Mobandy 2026-11-29 12:44-12:45 PM ET:
"Lock radar bot in and let's build the new firmware with radar bot and mogotchi bot and the back button delete mod" +
"Along with making sure the control UI that we developed is there too".

## What changed (src)
1. MOGOTCHIbot pager page (port of LOCKED/ui_mogotchibot, source ded8d71): page 6 = the ATTACKbot slot. LV_MOCK_MOGOTCHIBOT=1 in cyd_livescan.
   Real data (LV_MG_SAMPLE 0): every AP a Wi-Fi scan returns (any scan: SCAN chip, LOGbot, GIBSON, RADARbot, auto) is food (+4 each, max 25 APs per scan);
   hunger drains 1 per 6 s. FED UP >= 30, NEED SCAN < 30, RE-HATCH ME at 0; HATCH re-hatches. SCAN chip starts a normal Wi-Fi scan.
   No handshake capture exists (no offensive radio), so HS stays 0 and CAUGHT HS is not reachable on hardware. Pet state is RAM only (fresh hatch at power-on).
2. RADARbot pager page + subscreen (port of LOCKED/ui_radarbot, source 8d2d8b2): page 7. LV_MOCK_RADARBOT=1.
   Real data (LV_RS_SAMPLE 0): up to 8 strongest lv_f[] finds (Wi-Fi + BLE), range ring = live RSSI, bearing fixed per MAC (one antenna cannot measure bearing);
   LIST tap picks a device by MAC; FIND / TRACK show its live RSSI; CLOSER/FARTHER = last two scans. The sub auto-scans with LOGbot's 8 s / 20 s law.
   Empty state: "0 DEV", "-- DBM", status SCANNING / NO SIGNAL / SCAN FAILED.
   EX.DATA tags are drawn only in the sim sample build (LV_RS_SAMPLE / LV_MG_SAMPLE = 1), never on real data.
3. Back-button mod (LV_NO_BANNER_BACK=1): the Stripe Slot back in the top-left of the banner is not drawn on any screen and its 40x40 hit is gone.
   On the pager sub-screens (LOGbot sub, RADARbot sub) the LEFT pin strip (the same 3 zones that cycle pages on the pager) is Back.
   Kept as before: whole-banner tap (y <= 23) still returns home on GIBSON / HACKbot DL / Dojo (memory rule 2026-11-19); deck B BACK buttons; G2 long-press exit.
   GIBSON / HACKbot / Dojo have no pin strips, so their Back stays the deck B BACK + banner tap.
4. lv_store counts scans (lv_scan_seq, lv_wifi_seq, lv_wifi_eaten). Version v1.2.32 (LV_VERSION, G2 strings, BOOT log).
Pages with both flags: 8 pips centred on x=120 (CX0 92).

## Bins (/workspace/out/fw-bigbot-1117/v1.2.32/)
- BOTcorps-CYD-v1.2.32.bin (app-only, Launcher / 0x10000): 1,788,800 B, sha256 d3246f9beb84af1ba7bda4eecb704834ccacdc6f5ab80d6384dc1b27f41cc56c
  slot reference 2,741,824 B (v1.2.19) -> 953,024 B headroom. PASS (v1.2.31 was 1,776,368 B; +12,432 B).
- BOTcorps-CYD-v1.2.32-full.bin (merged, write at 0x0): 1,854,336 B, sha256 a1fe8e8ba95aad26bcdf40b7d6185de0f82b097aa3fb1d7f08a8c46d3223e737
  first 64 KiB byte-identical to v1.2.31 FULL; slice at 0x10000 == app bin.
- Build id "cyd-livescan v1.2.32 v1019z 5fdf2cf"; RAM 114,148 B (v1.2.31: 113,580 B), flash 1,788,291 B. Log gate/pio_build_5fdf2cf.log.

## Sim gates (host sim = the firmware's lv_core.h, FAKE radio). Sim-only, not a board pass.
- ALL THEMES (29 themes x pages 0-5, LOGbot sub, G2, GIBSON + deck, HACKbot DL x2, Dojo = 377 dumps) firmware flags vs v1.2.31: 65,829 diff px,
  17,604 inside the pager pip band (85..155, 25..29; 8 pips vs 6), 48,225 inside the removed banner slot (0..32, 0..23) on LOGbot sub / GIBSON / Dojo,
  OTHER = 0 px. DL / G2 = 0 px (no slot visible in those dumps). CONTROLbot page: pip band only. (gate/allthemes_fw_vs_v1231.txt)
- Same 377 dumps with every new flag off: 0 px vs v1.2.31 (gate/allthemes_flagsoff_vs_v1231.txt).
- LOCK gate (sample build, page 7 / page 6, locked scripts): RADARbot main = 210 px, pip band only; RADARbot subs (sweep, acid, amber, prism, finder,
  nearest, track) = 110-277 px each, all inside (1..32, 4..20) = the removed back slot. MOGOTCHIbot fed / hungry / feeding / dead = 204 px each, pip band only.
  With the back slot kept, RADARbot subs = 0 px vs the locked stills. (gate/lock_*_sample.txt)
- Real-data tour (gate/real.txt, gate/hun.txt; renders/fw_*): RADARbot sub fills from scans, LIST lock, TRACK; left pin on RADARbot sub -> backbot-radarsub,
  on LOGbot sub -> backbot-logsub, on a pager page -> pager-pin-left (unchanged). MOGOTCHIbot FED UP -> NEED SCAN -> RE-HATCH ME -> HATCH -> FED UP.

## Control UI in this bin (unchanged from v1.2.31, pixel gate: CONTROLbot page differs only in the pip band)
- CONTROLbot page = post-CALbot start page (v1.2.29 6c230b7, LV_PG_DEFAULT LV_PG_CTL).
- CONTROLbot panel RADAR RAIN / SLEEP / BRIGHT + RECAL TOUCH / ROTATE / BAR / EXIT(LNCHR|OFF) (v1.2.12 fb46c13; panel fix d72ae5c, freeze fix d6a8820;
  src/live/controlbot/lv_controlbot_panel.h:142-147).
- Main-screen control-panel typing terminals (CYD-17, v1.2.23, LV_CYD17_PANEL_TERM=1, CONTROLbot untouched LV_C17_CTL=0).
- LOGbot sub uniform chips (CYD-27 B, v1.2.26 fd3f103); GIBSON / HACKbot d-pad + control strip (v1.2.11 c08935a lv_select, v1.2.14 89aef6d, v1.2.31 L/R highlight);
  pin-strip scroll (v1.2.31).
- NOT included (no lock or approval found): /workspace/out/cyd-controlbot-contrast (CONTRST chip), cyd-controlbot-exit-wide (one wide EXIT chip),
  cyd-controlbot-exit-confirm (2026-11-29 07:35-08:49 AM ET mocks, uncommitted). Needs Mobandy's word if one of those is "the control UI we developed".

## Not verified (needs the CYD)
Touch feel of the left-pin Back on the subs, real scan cadence on the RADARbot sub, real AP counts feeding the pet, SPI timing of the two new pages.
