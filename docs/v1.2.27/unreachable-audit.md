# v1.2.27 unreachable-screen audit (read-only)

**Sim-only / source+ELF audit. Not tested on your CYD.** No deletions, no rebuild, no SD, no flash.

- Tree: `fw/cyd-v1.2.27-2026-11-28` at `dc723cb` (docs tip may sit on top). ELF: `.pio/build/cyd_livescan/firmware.elf` from that link.
- App bin 2,631,248 B, sha256 `2639ae88f9d2fed4e3e8d4b4cca1e5367fa0c9fa369401a770ab8d1995ef8e55`.
- Tools (measured): `xtensa-esp32-elf-nm -C -S --size-sort`, GNU map, and unique `LK_CHUNK` sums from `src/lock/live/lock_data_live.h`.
- Question this answers: Mobandy, 2026-11-28 11:40 AM ET, "I think we still have old screens in the firmware" and "The glossary has been gone."

Every byte count is **measured** unless a sentence says **estimated**. "Reachable" means a finger can get there on the CYD from power-on, without USB serial (this bin has no Serial `lv_cmd` loop).

---

## How the six home bots actually route

Power-on always enters **CALbot** (`lv_begin` → `lv_go(LV_SC_CAL)`, `lv_core.h:2762-2772`). With `LV_CB=1`, CALbot exits to the **pager home** (`LV_CAL_EXIT` is `LV_SC_HOME`, `lv_core.h:2576`). The MORPHEUSbot boot clip (`LV_SC_BOOT`) is **not** played at power-on. `LV_SC_HOME_INTRO` is never entered (comment at `lv_core.h:2885-2887`).

The pager (`LV_CB=1`) owns every tap on `LV_SC_HOME` (`lv_tap` returns `lv_pg_tap` at `lv_core.h:3085`). Page order in this build (`LV_CYD19_LOGBOT=1`, `lv_pager.h:30-39`):

| Page | Bot | Face / panel tap | Destination |
|---|---|---|---|
| 0 | LOGbot | face | LOGbot subscreen (still `LV_SC_HOME`, `lv_ls_enter`, `lv_pager.h:771-776`) |
| 1 | BOTpheus | face | `LV_SC_MO` Dojo / Construct (`lv_pager.h:775`) |
| 2 | GIBSONbot | face | `LV_SC_RADAR` (`lv_pager.h:777`) |
| 3 | CONTROLbot | (stays on the pager page) | live v6 panel: SCAN / VOL / BRIGHT / SLEEP / BAR / RECAL TOUCH → `LV_SC_CAL` / ROTATE / EXIT → Launcher (`lv_controlbot_screen.h`, `lv_cb_recal_go` at `lv_core.h:2777-2780`) |
| 4 | TERMINALbot | face or CYD-17 typist panel | `LV_SC_TPSG2` (`lv_pager.h:780-789`, `LV_TPS_G2_ONLY=1`) |
| 5 | HACKbot | face | `LV_SC_DL` DOWNLOAD game (`lv_pager.h:776`) |

Sub-screens that those open, and how they come back:

- **LOGbot subscreen** → banner / back returns to the LOGbot pager page (`lv_back`, `lv_core.h:2948-2949`).
- **Dojo (`LV_SC_MO`)** → ticker or pad B returns home (`lv_morpheus_v13.h:843,956`). The footer (`y >= 287`) opens G2 (`lv_morpheus_v13.h:960`, `LV_SC_TERMBOT` = `LV_SC_TPSG2`).
- **Radar** → banner / back returns home. Pull-up on a data tower is the locked INFO monolith (`LV_RD_INFO_TOWER_PULL=1`). There is no INFO button on the 3-button row (`LV_RD_INFO_UI=0`, comment at `lv_radar.h:378`).
- **G2 typist** → ~1 s long-press returns home, or Dojo if G2 was opened from the footer (`lv_term_ps.h:1865-1892`). Stripe Slot back is off (`LV_CYD22_G2=1`).
- **DOWNLOAD** → back / pause-exit / slot-back return home (`lv_scanbot_download.h:794,803,844`).
- **CALbot** (boot or RECAL) → pager, still on CONTROLbot after a RECAL (`lv_core.h:2774-2775`).

That is the graph a person using the six home bots will actually walk. Everything below is either off that graph, or only hanging off a 30×11 pill on G2.

---

## Glossary: is there any reachable entry?

**There is no dedicated glossary button on any of the six home bots.** That is why it feels gone.

The old home-chip path that opened it is now dead code:

- With `LV_CB=1`, `lv_tap` returns at the pager (`lv_core.h:3085`) and never reaches the old `LV_HOME_CHIP` block (`lv_core.h:3128-3155`).
- Even if that block ran, `LV_MO_INSIDE=1`, so chip 0 goes to Dojo, not the glossary (`lv_core.h:3128-3131`). The comment there still says `"go gloss" still opens it`.

The only remaining entry is a **TTY command**:

```
go glossary
go gloss
```

at `lv_core.h:836-837` (inside `lv_cmd`). `lv_cmd` is only called from the TTY (`lv_open_tty` / the OSK Enter key, `lv_core.h:2909, 2919`). This bin has no Serial command loop.

TTY itself is **not** on the six-bot graph. It is only reachable if you:

1. Open TERMINALbot (G2).
2. Tap the small "live TERM" pill, 30×11 px at `{208,307}–{238,318}` (hit `{200,304}–{239,319}`), `lv_term_ps.h:943-944, 1853-1856`. This is a real, drawn control (`lv_term_ps.h:1755`).
3. On the **old** `LV_SC_TERM` board, tap the face `{75,30}–{165,150}` or the mini-terminal prompt (`lv_core.h:3154, 2956-2958`). That opens the TTY / OSK.
4. Type `go glossary`.

So: no home-bot route. A hidden 4-step path still exists. The glossary art (~59 KB compressed) is still linked because of that path plus the screen's own code. If Mobandy does not count a command typed on the old TERM keyboard as a route, the glossary is effectively gone and the 59 KB is reclaimable.

---

## Hidden finger path off G2 (not a home-bot, but still wired)

These are **reachable** if you find the G2 pill. They are the "old screens" that are easy to forget are still in the bin.

| Screen | How you get there | Flash still linked (measured) |
|---|---|---:|
| Old `LV_SC_TERM` (clip board, hunt tiles, mini-terminal, no-rain patch) | G2 pill `g2-live-term` | TERM clips in `lk_blob_live` **101,477**; TERM port layer **58,436** (`LV_PORT_TERM_RAIN` 42,080 + `C0` 15,288 + `RR` 1,056 + 12 B glow); TNR pack **3,238** (`LV_TNR_*`) |
| TTY + OSK keyboard (`LV_SC_TTY`) | old TERM face or prompt | `lv_scene_tty` 921 + `lv_scene_kbd` 1,185 + `LV_KROW` 32 + `LV_CS` 312 + helpers. `lv_cmd` itself is 2,913 (the command parser). |
| Old `LV_SC_SCAN` (clip SCANbot + find box) | TTY ticker, `go scan`, or old TERM mini-terminal buttons | SCAN clips **52,080**; SCAN port **124,144** (`RAIN` 49,000 + `GLOW` 36,348 + `C0` 36,252 + `GR`/`RR` 2,544); `lv_scene_box` 2,565 |

Shared port tables (`LV_PORT_PAL` 18,864, `LV_PORT_LUTS` 10,752, `PTHEMED` 786) stay if any of TERM/SCAN remain.

From TTY you can also type `go boot`, `go scan`, `tps` / `tpsb` / … (those typist variants were **dropped by the linker**; `lv_tps_frame` always draws the G2 scene when `LV_TPS_G2_ONLY=1`, `lv_term_ps.h:1813-1815`).

---

## Linked but not reachable (no finger route, including the G2 pill)

These have **no `lv_go` from a tap**, and no TTY command that still lands on them (or the command was remapped).

### 1. Device Glossary — no home-bot entry (see above)

| Item | File:lines | Flash B (measured) |
|---|---|---:|
| Packed layers `LV_GL_Z` + chunk tables `ZOFF`/`ZROW`/`ZL` | `src/live/lv_glossary_data_z.h` (generated; included from `lv_core.h:947-949`) | 39,726 + 136 + 68 + 56 = **39,986** |
| Palette, row offsets, rain tables, chip rects | same header: `LV_GL_PAL`, `LV_GL_*_OFF`, `RUN`, `SEQ`, `RCOL`, `CELL`, `ART`, `CHIP`, `LAYER`, `THEMED` | **18,247** |
| Runtime `lv_gl_*` / `lv_gloss_*` | `src/live/lv_glossary.h:1-152` (paint at `lv_core.h:3113-3118`, tick at `2788`) | **~1,200** text |
| **Glossary total** | | **59,490** flash, 14 B DRAM |

Evidence: only `lv_cmd` `"go glossary"` / `"go gloss"` (`lv_core.h:836-837`). No pager / chip / banner route. Original `lv_glossary_data.h` is still in the tree but is not compiled when `LV_PACK_GL=1`.

### 2. HOT COLD HUNT game (`LV_SC_HCH`) — compiled, never opened

| Item | File:lines | Bytes (measured) |
|---|---|---:|
| Face art `LV_HC_FACE` | `src/live/lv_scanbot_game.h` (included `lv_core.h:2196`) | 4,418 rodata |
| Scene / round / HUD / pad | `lv_hc_scene` 1,717, `lv_hc_top` 778, `lv_hc_new_round` 659, `lv_hc_swap` 569, plus helpers | 5,175 text |
| Working state `lv_hc_w` | BSS | 2,908 DRAM (plus ~500 B more) |
| **HCH total** | | **9,593** flash, **3,409** DRAM |

Evidence: `LV_HC_GAME=1` (needed so DOWNLOAD can share radar helpers), but **there is no `lv_go(LV_SC_HCH)` anywhere in `src/live`**, including `lv_cmd`. Enter/leave hooks exist (`lv_core.h:2312, 2348, 3065`) and are never used.

### 3. Old clip home, including HOME_INTRO — pager never plays them

With `LV_CB=1`, `lv_go(LV_SC_HOME)` sets `lv_play.seg = -1` (`lv_core.h:2337`) and the pager draws itself. `lv_tick` returns before clip playback or `lv_port_tick` (`lv_core.h:2851`). `lv_port_begin` still *indexes* the HOME port row (`lv_port.h:85`) but nothing paints it.

| Item | File:lines | Flash B (measured) |
|---|---|---:|
| HOME clip themes t0–t5 in `lk_blob_live` | `lock_data_live.h` segs 2–7, `LK_S_HOME_T0`..`T5` | **77,761** |
| `LK_S_HOME_INTRO` (legacy unthemed home, never entered) | same, seg 1 | **14,352** |
| HOME port layer (unused at runtime) | `lv_port_data.h`: `LV_PORT_HOME_GLOW` 115,140, `C0` 38,306, `RAIN` 24,000, `C1`/`C2` 5,618×2, `RR` 1,712, `GR` 1,548, `REG` 36 | **191,978** |
| **Old home total** | | **284,091** |

`LV_PORT_PAL` / `LUTS` are shared with TERM/SCAN, so they are not in this total.

### 4. Old CONTROLbot clip (`LV_SC_CTL`) — remapped, unrouted

Comment at `lv_core.h:829`: "CONTROLbot v6 REPLACES the old CONTROLbot screen (its code stays, unrouted)." `go ctl` now goes to the pager CONTROLbot page (`lv_core.h:2326`: `LV_SC_CONTROLBOT` is rewritten to `LV_SC_HOME` + `LV_PG_CTL`). The `#else` `lv_go(LV_SC_CTL)` is compiled out.

| Item | File:lines | Flash B (measured) |
|---|---|---:|
| CTL clip in `lk_blob_live` | `lock_data_live.h` seg 20, `LK_S_CTL` | **28,224** |
| Old CTL overlay code `lv_scene_ctl` / badges / pads | `lv_core.h:2123-2180, 2628-2640, 3164-3227` | **1,443** |
| **Old CTL total** | | **29,667** |

The live v6 panel on the pager is **not** in this total. It is reachable and stays.

### 5. MORPHEUSbot boot clip (`LV_SC_BOOT`) — only via `go boot`

Not played at power-on (`LV_CAL_EXIT` is HOME). The only entry is TTY `go boot` (`lv_core.h:834`), which also arms `lv_selftest`.

| Item | File:lines | Flash B (measured) |
|---|---|---:|
| BOOT clip in `lk_blob_live` | `lock_data_live.h` seg 0, `LK_S_BOOT` | **23,909** |
| Boot-chip overlay `LV_BM_*` | `src/live/lv_boot_morpheus.h` (included `lv_core.h:962`) | **5,995** |
| **Boot total** | | **29,904** |

`lv_selftest` itself is 31 B of text (prints to the TTY).

### 6. Unused lock-blob chunks (already not referenced by any op)

19 of 1,338 chunks, **17,297 B**, are in `lk_blob_live` but never listed in any `LK_OP` of the 21 live segments. They sit in gaps between used clips and at the tail (last chunk ends at 315,100). They are reclaimable only by rebuilding the live blob.

### 7. Already gone from this bin (0 B to reclaim)

| Item | Evidence |
|---|---|
| Typist A–G and F2 scenes (`LV_SC_TPS`..`TPSG`, `TPSF2`) | `LV_TPS_G2_ONLY=1`. Only `lv_tps_g2_scene` (3,985 B) is in the ELF. Comment at `lv_term_ps.h:1813`: "every other variant is unreferenced and dropped by the linker." |
| CONTROLbot "Grid Plant" (`LV_SC_CT`) and TERMINALbot "Relay Ring" (`LV_SC_TR`) | `LV_CT_INSIDE=0`, `LV_TR_INSIDE=0` (`lv_build_3locks.h:28-32`). Those enum values are not compiled. |
| QEMU timing tour | `#ifdef LV_QEMU_TOUR` only (`lv_ui.cpp:859-896`). Not in this release bin. |
| A DIAG screen | **None** in this firmware. There is no `LV_SC_DIAG`. `lv_selftest` is a TTY print, not a screen. |
| A separate "old sound panel" screen | **None.** CHIME / TIME / TONE *buttons* were replaced by RECAL / ROTATE / EXIT (`lv_controlbot_panel.h:32-33, 134`). The chime still sounds on alerts from the saved NVS value. The locked v6 still under the live panel still *paints* the old labels, then the live panel covers them. That still data is part of the reachable CONTROLbot art, not a second screen. |
| Old Dojo tatami / shoji as a second screen | Current Dojo (`LV_SC_MO`, `LV_MO_BG=1`) **is** reachable from BOTpheus. It is not dead. |
| CALbot | Reachable (every boot, and RECAL). Do not drop. |

### 8. Small, not a screen (optional, same as the v1.2.26 memory survey)

| Item | Flash B (measured) | Note |
|---|---:|---|
| Arduino `chip-debug-report.cpp.o` (`printBeforeSetupInfo`) | **4,050** (2,058 text + 1,992 rodata) | Always printed at Arduino startup. Not a BOTCORPS screen. |
| mbedTLS Camellia | **~4,127** | Pulled by `cipher_wrap`, not by any BOTCORPS call I can see. Not proven unused at runtime. |

---

## Reclaimable totals (measured)

Two totals, depending on whether the G2 pill and TTY command path are treated as "still in use."

### A. Dead even if the G2 pill and TTY stay

Items 2–6, plus glossary only if you also accept dropping `go glossary`:

| Group | Flash B |
|---|---:|
| Glossary art + code (item 1) | 59,490 |
| HOT COLD HUNT, never opened (item 2) | 9,593 |
| Old HOME clips + HOME_INTRO + HOME port (item 3) | 284,091 |
| Old CTL clip + overlay (item 4) | 29,667 |
| BOOT clip + overlay (item 5; only `go boot`) | 29,904 |
| Unreferenced blob chunks (item 6) | 17,297 |
| **A, without glossary** | **370,552** |
| **A, including glossary** | **430,042** |

Plus 3,409 B DRAM from the HCH working state. HOME/CTL/BOOT numbers are unique chunks inside the 315,100 B live blob (they do not overlap). Dropping them means rebuilding `lock_blob_live`, not deleting a C array.

### B. Also drop the hidden G2-pill stack (old TERM, TTY, SCAN)

Only if the 30×11 pill and the typed-TERM / OSK path are retired too:

| Group | Flash B |
|---|---:|
| Old TERM clips | 101,477 |
| TERM port layer | 58,436 |
| TNR pack | 3,238 |
| Old SCAN clips | 52,080 |
| SCAN port layer | 124,144 |
| SCAN box + TTY/OSK/minterm/cmd parser (approx., may share a little with G2) | ~6,800 |
| **B only** | **~346,000** |
| **A (with glossary) + B** | **~776,000** |

Shared `LV_PORT_PAL` + `LUTS` (~29.6 KB) would go away only if every port screen is gone (HOME already unused, TERM/SCAN dropped in B).

For scale: the app-only bin is 2,631,248 B. Total A including glossary is about **16%** of that. A+B would be about **29%**, **estimated** from the measured parts (blob rebuild and leftover glue are not included).

---

## Route graph (compact)

```
power-on → CAL ──► pager HOME
                     ├─ LOGbot ──► LOGbot subscreen ──► back to pager
                     ├─ BOTpheus ──► Dojo (MO) ──► home  (footer ──► G2)
                     ├─ GIBSONbot ──► Radar ──► home
                     ├─ CONTROLbot (pager page) ──► RECAL → CAL; EXIT → Launcher
                     ├─ TERMINALbot ──► G2 typist ──► long-press home
                     │                     └─ [hidden 30×11 pill] → old TERM
                     │                            ├─ face/prompt → TTY/OSK
                     │                            │                  ├─ go glossary → GLOSS → 12 desc pages
                     │                            │                  ├─ go boot → BOOT clip
                     │                            │                  └─ ticker / go scan → old SCAN
                     │                            └─ banner back → G2
                     └─ HACKbot ──► DOWNLOAD game ──► home

NEVER entered: HOME_INTRO, old CTL, HCH (HOT COLD), CT, TR, typist A–G/F2
NOT entered at power-on: BOOT (TTY "go boot" only)
```

---

## Method

- Entry points: every `lv_go` / `lv_go_soon` / `lv_open_tty` in `src/live`, classified as a pager/sub-screen tap, a TTY command, or compile-flagged out.
- Flags actually on in `env:cyd_livescan`: `LV_CB`, `LV_TPS_G2_ONLY`, `LV_CYD22_G2`, `LV_CYD19_LOGBOT`, `LV_CYD27_LOGSUB[_B]`, `LV_MO_INSIDE=1`, `LV_DL_GAME=1`, `LV_HC_GAME=1`, `LV_CT_INSIDE=0`, `LV_TR_INSIDE=0`.
- Flash: `nm` symbol sizes; live-blob unique chunks per `LK_CLIP` / `LK_SEG`. DRAM is called out only for HCH.
- This audit did not change source, did not rebuild, and did not flash.

*End of audit.*
