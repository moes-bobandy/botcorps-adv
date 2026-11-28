# BOTcorps-CYD v1.2.27: lossless flash packs, gated per group

**Sim-only. Not tested on your CYD.** Not uploaded to SD, not flashed, not merged.

- Branch: `fw/cyd-v1.2.27-2026-11-28`, from v1.2.26 (`9a3b3b8` + docs `fa75e45`)
- Code commit: `dc723cb`. Build ID inside the app: `cyd-livescan v1.2.27 v1019z dc723cb`
- Asked for by Mobandy on 2026-11-28 at 11:20 AM ET: "If it doesn't degrade the look or negatively affect performance then yes to all."

## Bins (measured)

| File | Bytes | sha256 |
|---|---:|---|
| `BOTcorps-CYD-v1.2.27.bin` (app-only, 0x10000) | 2,631,248 | `2639ae88f9d2fed4e3e8d4b4cca1e5367fa0c9fa369401a770ab8d1995ef8e55` |
| `BOTcorps-CYD-v1.2.27-full.bin` (merged at 0x0) | 2,696,784 | `23c1c2ec08444b053f5e6cf52a7009a69f5ad11fcc9bc402900f193bebeaa54d` |

- The app-only bin is 85,088 B smaller than v1.2.26 (2,716,336 B).
- Cap is 2,741,824 B, which leaves 110,576 B spare (v1.2.26 had 25,488 B spare).
- The full bin's slice at 0x10000 is byte-identical to the app bin.
- Bytes 0x0–0xFFFF (bootloader, partitions, boot_app0) are byte-identical to v1.2.26's full bin.

## Per-group result

| Group (from memory-breakdown.md) | Result | Flash saved (measured) | Why |
|---|---|---:|---|
| Glossary layers `LV_GL_*_DAT` (100,654 B) | **COMPRESSED** | 60,668 B in source; app bin as a whole −85,088 B with TNR | Decoded only when the screen is painted (entry and tap flash), never on the rain tick. Inflates into the two 8 KB halves of the existing 16 KB clip buffer (`lv_cb_io->buf`). No clip plays on the glossary. |
| TERMINALbot no-rain colours `LV_TNR_RGB` (26,496 B) | **COMPRESSED** (palette runs, not deflate) | 24,506 B in source | It is read inside the clip-draw callback while the clip chunk is in `s_buf`, so deflate into `s_buf` is impossible there. It has 12 distinct colours, so per-row runs decode in place in the same pixel order. No buffer is needed, and the host timing is the same or faster. |
| Port rain + glow (HOME/SCAN/TERM, 266,568 B) | **SKIPPED** | 0 | Read per pixel inside the clip-draw callback (`s_buf` holds the clip chunk at that moment). The glow repaints every 30 fps phase (9,595 / 3,029 slots), so it would need a full-array decode on every frame. |
| Rest of the port layer: PAL 18,864, C0 38,306 / 36,252 / 15,288, LUTS 10,752 | **SKIPPED** | 0 | PAL and C0 are read per pixel on every clip frame, inside the clip callback, and would need a new buffer. LUTS: each 256 B LUT is incompressible on its own (42 × 261 = 10,962 B > 10,752). The only place a LUT is used is the 256 B `lv_port_lut`, so a whole-table stream would need a new 10.7 KB buffer. |
| CALbot `LVC_VAR` + `LVC_BASE` (65,144 B) | **SKIPPED** | 0 | An animated screen: every tick repaints the changed element rects (`lv_cal_tick`). Each rect needs a base chunk plus a variant chunk, and 65 KB will not fit the 16 KB buffer, so it would cost several inflates per tick. |

Where the bytes went (measured, `xtensa-esp32-elf-size -A`):
- `.flash.rodata`: 1,419,540 → 1,334,148 B (−85,392)
- `.flash.text`: 1,142,044 → 1,142,340 B (+296 of decoder code)

## Gate 1: look (pixel diff, sim_live real renderer, RGB888 frames)

| Comparison | Files | Frames | Diff px |
|---|---:|---:|---:|
| v1.2.27 vs v1.2.26 (`gate.txt`) | 89 | 395 | **0** |
| v1.2.27 packs on vs packs off (same tree, `LV_PACK_GL=0 LV_PACK_TNR=0`) | 89 | 395 | **0** |
| v1.2.27 vs v1.2.26 `pg_gate` (pager) | 12 | 735 | 0 |
| v1.2.27 vs v1.2.26 `pg_screens` | 9 | 9 | 0 |
| v1.2.27 vs v1.2.26 `v1220_tour` | 11 | 11 | 0 |
| v1.2.27 vs v1.2.26 `calbot` | 11 | 424 | 0 |
| v1.2.27 vs v1.2.26 `tps_shots_G2` | 3 | 182 | 19 px per frame, all inside (54,60)–(58,66): the version digit 6→7. Expected. |
| Negative control: TNR feature off vs v1.2.27 | 89 | 395 | 14,159 (only TERM themes 1 and 2, inside the TNR box (72,152)–(167,255)). This proves the packed TNR path is the one drawing those pixels. |

`gate.txt` covers:
- The glossary grid in all 12 themes, with 12 frames of rain each.
- All 12 description pages in themes 2 and 7, including the tap-flash frame.
- The home pager, CONTROLbot and page 0 after the glossary has used the buffer.
- TERM in themes 0, 1, 2, 3, 6 and 9, with 30 clip frames each.
- TERM after the glossary, and the glossary after TERM.

## Gate 2: performance (host measured; ESP32 is estimated)

Host: Intel Xeon. Device decode is ROM `tinfl`, so it was timed with miniz `tinfl` (the same decoder family) on the exact chunks. The ESP32 figure is **estimated** at 40× host time (range 25–80×). No device run was done.

| Screen / event | v1.2.26 | v1.2.27 | Inflates | ESP32 est. |
|---|---|---|---:|---|
| Glossary rain tick (animated, 300 ticks) | 29.1 µs avg | 24.5 µs avg | **0** | no change: frame rate unaffected |
| TERM clip frames, TNR apply (full board, theme 2) | 8.47 µs | 7.77 µs | 0 | no change |
| TERM theme 0 / theme 1 | 10.48 / 8.30 µs | 8.52 / 8.07 µs | 0 | no change |
| Glossary grid, full entry paint (sim) | 335 µs | 607 µs | 9 | +5.8 ms once on entry (tinfl 144.5 µs host; range 3.6–11.6 ms) |
| Glossary description page, full entry paint | 178 µs | 297 µs | 4 | +2.3 ms once (1.4–4.6) |
| Glossary tap-flash repaint (chip rect) | 16–29 µs | 80–151 µs | 3–4 | +~2.4 ms in that one tick (1.5–4.8); the rain step is 140 ms, so no step is lost |
| SCAN / home pager ticks | unchanged code | host noise only | 0 | no change |

For scale: the shipped CONTROLbot entry paint already inflates 20 strips (153,600 B; tinfl 181 µs host). The glossary entry adds about 0.8× of that.

Skipped-group cost if packed (host tinfl, measured; ESP32 at 40×, estimated):

| Group | Per what | Host µs | ESP32 est. |
|---|---|---:|---:|
| HOME_GLOW | every 30 fps glow frame | 85.1 | 3.4 ms |
| HOME_C0 | every clip frame | 82.9 | 3.3 ms |
| SCAN_GLOW | every glow frame | 31.7 | 1.3 ms |
| SCAN_RAIN | every 140 ms step | 37.7 | 1.5 ms |
| CALbot base + variant chunk | per changed element, several per tick | ~16 | ~0.65 ms each |

Home pages already run 44–52 ms per frame on the device (docs/perf-all), so any per-frame decode lowers frame rate. That is why these groups were skipped.

## Gate 3: heap

Measured from the ELF:
- `.dram0.data` 27,332 and `.dram0.bss` 96,992, the same as v1.2.26.
- `_heap_start` is 0x3ffdc108 in both.
- IRAM is the same (`_iram_end` 0x4009efcc).

The packs add no malloc. The glossary decodes into the existing static clip buffer, and TNR decodes in place. The new state is a 2 B key array (`int8_t lv_gl_zk[2]`), which fits in existing `.bss` padding: section sizes are unchanged. So min free heap during WiFi+BLE scan cannot drop vs v1.2.26 by construction. **This was not measured on the device**, because no device run was allowed.

## Gate 4: size

App-only bin: 2,631,248 ≤ 2,741,824. Saved **85,088 B** vs 2,716,336.

## Implementation notes

- Originals are untouched: `lv_glossary_data.h`, `lv_term_norain.h`, all port and CALbot data, and the locked clip blob.
- `tools/pack/gen_v1227_pack.py` writes `lv_glossary_data_z.h` and `lv_term_norain_z.h`. It decodes every chunk and run back and compares it byte-for-byte before writing.
- Flags `LV_PACK_GL` (default `LV_CB`) and `LV_PACK_TNR` (default 1). Setting either to 0 gives the v1.2.26 arrays back.
- After any glossary inflate, the glossary code invalidates the pager face-chunk keys and the CONTROLbot strip cache that share the clip buffer. The gate shows the pager and CONTROLbot at 0 px after a glossary visit.
- Judgment call for Mobandy: the glossary entry paint gets about +6 ms longer (estimated), once per entry, and a tap flash about +2 ms. Animation is unaffected. If he counts that as a performance hit, build with `-DLV_PACK_GL=0`: the bin keeps the TNR save (about 24.5 KB) and drops the glossary save.
