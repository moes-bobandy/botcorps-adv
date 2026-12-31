# PLASMAadv rev0.1 - virtual plasma table (MOCK ONLY: render only, no bin, not flashed, not merged)

New Cardputer Adv app UI, built from scratch (Mobandy 2026-12-30: "build from scratch because it is so different").
Single screen: the Adv built-in 240x135 only. No second/external screen. No on-screen touch buttons; the Adv keys do everything.
Wireless pendant for the 5x10 ft STV CNC plasma table running Proma MyPlasm, acting as a BLE game controller (same path as PLASMAcyd).

## Look / method
- Host sim of the real BOTcorps firmware draw code: v1.2.37 = git archive of 5049370 (src + tools), tools/livescan/sim_live.cpp -> src/live/lv_core.h, lv_draw.h, lv_radar.h, lv_radar_pad.h. These files are byte-identical to 5049370 (sha256 checked).
- Every screen pixel is drawn by firmware primitives: b_fill, b_pix, b_frame, b_line, b_blend, b_text (LV_GLCD 5x7), b_text35 (LV_F35 3x5), pad_via corner vias, lv_theme_ink.
- Rain = the firmware code-streak generator (lv_radar.h:1153-1157, lv_rd_rain_col), drawn the same way the locked scan tower INT rev7.2d does it.
- Theme: VAPOR GRID (theme 22, boot default; render log shows theme=22). Palette: theme ink LV_ACC / LV_ACCD plus firmware colours 0xff2ad4, 0x75d7e9, 0xffb000, 0xff8020, 0x20ff60, 0xff2020.
- No scaling of screen content. The 4x sheet is nearest-neighbour; its labels are drawn at 4x size outside the frames.

## Layout (240x135)
- Header rows 0-10: PLASMAadv | BLE NO LINK / BLE LINKED | mode (BOOT / JOG / START / CUT / STOP / KEYS). Rule at row 11.
- Table rows 21-118: top-down 5x10 ft bed, 192x96 px (2:1), 10 ft axis horizontal, 1 ft slat lines, frame + vias. Gantry bar spans the short axis (vertical) and moves along X; torch carriage rides on it along Y. Origin marker at the bed's bottom-left corner.
- Position readout top-left inside the bed (EXAMPLE DATA, inches).
- Status strip rows 121-134: SPD % + MAX/FINE, Z state with up/down arrow, PLASMA ON/OFF, and a STOP box that is always drawn.

## Frames
1 boot/no link, 2 linked idle at origin, 3 jog +X 100%, 4 jog diagonal 10% fine, 5 Z up, 6 XY zero set (origin marker lit + "XY ZERO SET"),
7 Z=0 set, 8 plasma on (amber torch), 9 START hold 50% (fill bar), 10 cutting (red torch, big STOP top-right of bed), 11 STOP pressed/stopped, 12 key legend.
All positions, link and state values are EXAMPLE DATA.

## Key map chosen (MyPlasm game-controller map, PLAN.md section 2)
| MyPlasm | Action | Adv key |
|---|---|---|
| Left stick X | X- / X+ jog | , / / |
| Left stick Y | Y- / Y+ jog | . / ; |
| Right stick | Z up / Z down | [ / ] |
| SELECT | XY zero | O |
| L2 | Z=0 | P |
| L1 | plasma on/off | L |
| R1 | max hand speed 100% | M |
| R2 | 10% hand speed | N |
| START held 2 s | start auto | ENTER held 2 s |
| short START | STOP | ENTER short tap |
| (keyboard Esc) | STOP | ESC or SPACE |
| - | key map screen | K |

## Placeholders / known limits
- Torch position is an estimate from the jog keys; MyPlasm sends no position back over the game-controller link.
- Cut path is not drawn (no trail behind the torch while cutting).
- Z up/down is shown only in the status strip; the torch does not change size with Z.
- BLE link is drawn as a state only; no BLE code exists yet.
- Key map is a proposal, not yet picked by Mobandy.

## Build
    g++ -O1 -std=c++17 $(cat mock/tour/sim_flags.txt) -w tools/adv_plasma/plasmamock.cpp -o plasmamock -lz   # inside the 5049370 src/tools tree, with src/plasmamock.cpp placed at tools/adv_plasma/
    ./plasmamock src/tour.txt OUTDIR      # writes f01.rgb .. f12.rgb (240x135 RGB888)
    python3 src/sheet.py FRAMEDIR OUTDIR
