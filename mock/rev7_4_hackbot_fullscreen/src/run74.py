#!/usr/bin/env python3
"""rev7.4 HACKbot (LV_SC_DL) driver: v1.2.37 sim tour HACKbot page (5) -> face tap -> slot picker, then the game inputs the firmware defines."""
import subprocess, sys, os, json
RM = sys.argv[1]; OUT = sys.argv[2]; slots = [int(x) for x in sys.argv[3].split(',')] if len(sys.argv) > 3 else [0, 27, 38]
os.makedirs(OUT, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 1\ntick 60\ntap 120 145\ntick 120\ntap 215 292\ntick 90\ntap 215 292\ntick 100\ntap 170 292\ntick 20\ntap 170 292\ntick 40\npage 5\ntick 60\ntap 120 145\ntick 60\n"
def FT(i, nf): return "tap 160 %d\n" % ((69 + 66 * i) if nf <= 3 else (42 + i * ((186 + 4) // nf) + ((186 + 4) // nf) // 2 - 2))
def LEVEL(n): return "dllevel %d\n" % n
READY = "tick 320\n"                          # intro typed out (12 ms a char)
START = "tick 320\ntap 120 145\ntick 4\n"      # intro -> PLAY (tap = the firmware's start)
B_ = "tap 170 292\n"                          # deck B: close the open tower / open pause
S = [  # name, body
 ("01_slots_1", ""),
 ("02_slots_2", "dlslot 2\ntick 3\n"),
 ("03_slots_3", "dlslot 3\ntick 3\n"),
 ("04_slot1_continue", "dlslot 1\ndlapply\ntick 6\n"),
 ("05_intro_L1_typing", "dlslot 2\ndlapply\ntick 25\n"),
 ("06_intro_L1_ready", "dlslot 2\ndlapply\n" + READY),
 ("07_intro_L3_ready", LEVEL(3) + READY),
 ("08_intro_L5_ready", LEVEL(5) + READY),
 ("09_field_L1_idle", LEVEL(1) + START + "tick 6\n"),
 ("10_tower_cursor", LEVEL(1) + START + "tap 72 292\ntick 6\n"),
 ("11_camera_to_tower", LEVEL(1) + START + "dlopen 5\ntick 6\n"),
 ("12_folders_dropping", LEVEL(1) + START + "dlopen 5\ntick 17\n"),
 ("13_folders_landed", LEVEL(1) + START + "dlopen 5\ntick 40\n"),
 ("14_downloading", LEVEL(1) + START + "dlopen 5\ntick 40\n" + FT(2, 3) + "tick 20\n"),
 ("15_denied_wrong_name", LEVEL(1) + START + "dlopen 1\ntick 40\n" + FT(0, 3) + "tick 45\n"),
 ("16_denied_wrong_size", LEVEL(1) + START + "dlopen 2\ntick 40\n" + FT(2, 3) + "tick 45\n"),
 ("17_download_complete", LEVEL(1) + START + "dlopen 5\ntick 40\n" + FT(2, 3) + "tick 42\n"),
 ("18_level_clear_card", LEVEL(1) + START + "dlopen 5\ntick 40\n" + FT(2, 3) + "tick 100\n"),
 ("19_file_found_L3", LEVEL(3) + START + "dlopen 3\ntick 40\n" + FT(1, 4) + "tick 44\n"),
 ("20_checked_towers", LEVEL(3) + START + "dlopen 3\ntick 40\n" + FT(1, 4) + "tick 44\n" + B_ + "tick 30\n"),
 ("21_fuse_running", LEVEL(1) + START + "dlopen 1\ntick 150\n"),
 ("22_fuse_urgent_flash", LEVEL(1) + START + "dlopen 1\ntick 305\n"),
 ("23_fuse_close_call", LEVEL(1) + START + "dlopen 1\ntick 320\n" + B_ + "tick 8\n"),
 ("24_tower_blew", LEVEL(1) + START + "dlopen 1\ntick 410\n"),
 ("25_self_destruct_banner", LEVEL(1) + START + "dlopen 5\ntick 410\n"),
 ("26_blown_up_card", LEVEL(1) + START + "dlopen 5\ntick 470\n"),
 ("27_trace_hot_80pct", LEVEL(1) + START + "tick 2410\n"),
 ("28_trace_complete_banner", LEVEL(1) + START + "tick 3005\n"),
 ("29_traced_card", LEVEL(1) + START + "tick 3060\n"),
 ("30_pause_menu", LEVEL(1) + START + B_ + "tick 5\n"),
 ("31_pause_save_selected", LEVEL(1) + START + B_ + "tap 120 180\ntick 5\n"),
 ("32_slot_saved", LEVEL(1) + START + "tick 6\ndlsave\ntick 5\n"),
 ("33_L3_four_folders", LEVEL(3) + START + "dlopen 3\ntick 45\n"),
 ("34_L5_five_folders", LEVEL(5) + START + "dlopen 4\ntick 45\n"),
 ("35_L7_six_folders", LEVEL(7) + START + "dlopen 1\ntick 45\n"),
 ("36_L5_field", LEVEL(5) + START + "tick 6\n"),
]
only = os.environ.get("ONLY")
log = {}
for slot in slots:
    for name, body in S:
        if only and only not in name: continue
        tag = "s%02d_%s" % (slot, name); tour = os.path.join(OUT, tag + ".txt"); open(tour, "w").write(BASE.format(slot=slot) + body)
        r = subprocess.run([RM, tour, OUT, tag], capture_output=True, text=True)
        L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK") or l.startswith("TOWERS")]
        taps = [l for l in r.stdout.splitlines() if ' tap ' in l and '->' in l]
        log[tag] = {"rc": r.returncode, "lines": L, "taps": taps}
        fid = [l for l in L if 'fidelity' in l]; st = [l[8:110] for l in L if 'rc=' in l]
        print(tag, r.returncode, fid[0].split('diff=')[1] if fid else '-', st, [t.split('->')[1][:28] for t in taps][-2:], flush=True)
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
