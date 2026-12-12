#!/usr/bin/env python3
"""rev7.1 MOGOTCHIbot awake-screen mock driver: real sim tour -> gate66 compose (real lv_land66.h + real firmware drawers)."""
import subprocess, sys, os, json
G = sys.argv[1]; OUT = sys.argv[2]
os.makedirs(OUT, exist_ok=True)
SLOTS = [0, 27, 38]
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 6\ntick 60\n"
WAKE = "tap 120 145\ntick 60\n"
SCAN, STATS, HATCH, FEED = (83, 239), (158, 239), (158, 271), (83, 271)
def tp(c): return "tap %d %d\n" % c
S = [
 ("01_awake",      WAKE),
 ("02_stats",      WAKE + tp(STATS) + "tick 40\n"),
 ("03_scanning",   WAKE + tp(SCAN) + "tick 10\n"),
 ("04_scanned",    WAKE + tp(SCAN) + "tick 120\n"),
 ("05_fed",        WAKE + tp(SCAN) + "tick 120\n" + tp(FEED) + "tick 40\n"),
 ("06_hungry",     WAKE + "skip 190000\ntick 3\n"),
 ("07_dead",       WAKE + "skip 400000\ntick 3\n"),
 ("08_dead_stats", WAKE + "skip 400000\ntick 3\n" + tp(STATS) + "tick 40\n"),
 ("09_rehatched",  WAKE + "skip 400000\ntick 3\n" + tp(HATCH) + "tick 60\n"),
]
only = sys.argv[3].split(',') if len(sys.argv) > 3 else None
log = {}
for slot in SLOTS:
    for name, body in S:
        if only and name not in only: continue
        tag = "s%02d_%s" % (slot, name)
        tour = os.path.join(OUT, tag + ".txt")
        open(tour, "w").write(BASE.format(slot=slot) + body)
        r = subprocess.run([G, "banner", tour, OUT, tag], capture_output=True, text=True)
        r2 = subprocess.run([G, "compose", tour, OUT, tag, os.path.join(OUT, tag + "_banner.bin")], capture_output=True, text=True)
        bmsg = [l for l in r.stdout.splitlines() if l.startswith('GATE66')]
        mgb = [l for l in r2.stdout.splitlines() if l.startswith('MGBANNER')]
        taps = [l for l in (r2.stdout).splitlines() if " tap " in l]
        gl = [l for l in r2.stdout.splitlines() if l.startswith("GATE66 page")]
        log[tag] = {"taps": taps, "gate": gl, "banner": bmsg, "pet_banner": mgb, "rc": (r.returncode, r2.returncode)}
        print(tag, r2.returncode, gl[:1], [t.split('->')[1].strip() for t in taps])
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
