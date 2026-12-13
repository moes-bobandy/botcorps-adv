#!/usr/bin/env python3
"""rev7.3 Dojo driver: v1.2.37 sim tour BOTpheus page -> face tap -> LV_SC_MO, then the deck / folder taps the firmware defines (A 215,292 open / start; B 170,292 stop / back; R 72,292 next; folder j at (160, 95+62j))."""
import subprocess, sys, os, json
RM = sys.argv[1]; OUT = sys.argv[2]; slots = [int(x) for x in sys.argv[3].split(',')] if len(sys.argv) > 3 else [0, 27, 38]
os.makedirs(OUT, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 1\ntick 60\ntap 120 145\ntick 120\n"
A = "tap 215 292\n"; B = "tap 170 292\n"; R = "tap 72 292\n"; FJ = lambda j: "tap 160 %d\n" % (95 + 62 * j)
OPEN = A + "tick 90\n"
S = [
 ("01_hall_idle", ""),
 ("02_push_in", A + "tick 5\n"),
 ("03_search_typing", A + "tick 14\n"),
 ("04_folders_dropping", A + "tick 33\n"),
 ("05_pillar_open", OPEN),
 ("06_scan_running", OPEN + A + "tick 25\n"),
 ("07_scan_stopped", OPEN + A + "tick 25\n" + B + "tick 10\n"),
 ("08_scan_done", OPEN + A + "tick 100\n"),
 ("09_scroll1_sheet", OPEN + FJ(0) + "tick 30\n"),
 ("10_scroll2_sheet", OPEN + FJ(1) + "tick 30\n"),
 ("11_scroll3_sheet", OPEN + FJ(2) + "tick 30\n"),
 ("12_option_highlight", OPEN + FJ(0) + "tick 20\n" + R + "tick 10\n"),
 ("13_option_selected", OPEN + FJ(0) + "tick 20\n" + A + "tick 10\n"),
 ("14_closing", OPEN + B + "tick 6\n"),
 ("15_pillar3_open_FLOCK", R + R + R + OPEN),
 ("16_pillar5_open_AIRTAG", R + R + R + R + R + OPEN),
]
only = os.environ.get("ONLY")
log = {}
for slot in slots:
    for name, body in S:
        if only and only not in name: continue
        tag = "s%02d_%s" % (slot, name); tour = os.path.join(OUT, tag + ".txt"); open(tour, "w").write(BASE.format(slot=slot) + body)
        env = dict(os.environ)
        r = subprocess.run([RM, tour, OUT, tag], capture_output=True, text=True, env=env)
        L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK")]
        taps = [l for l in r.stdout.splitlines() if ' tap ' in l and '->' in l]
        log[tag] = {"rc": r.returncode, "lines": L, "taps": taps}
        print(tag, r.returncode, [l[8:90] for l in L if 'rc=' in l or 'fidelity' in l], [t.split('->')[1][:30] for t in taps][-3:])
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
