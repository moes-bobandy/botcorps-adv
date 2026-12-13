#!/usr/bin/env python3
"""rev7.2b scan tower full-screen mock driver: same tours as rev7.2 (run72.py) -> radmock2 RM_FULL=1."""
import subprocess, sys, os, json
RM = sys.argv[1]; OUT = sys.argv[2]; os.makedirs(OUT, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 2\ntick 60\ntap 120 145\ntick 260\n"
PICK = "tap 72 292\ntick 40\n"; LOCK = PICK + "tap 215 292\ntick 120\n"; HUNT = LOCK + "tap 160 75\ntick 150\n"
S = [("01_idle", "", {}), ("02_picked", PICK, {}), ("03_locked", LOCK, {}), ("04_hunting", HUNT, {}), ("05_track_alert", HUNT, {"RM_ALERT": "1"})]
log = {}
for slot in (0, 27, 38):
    for name, body, ex in S:
        tag = "s%02d_%s" % (slot, name); tour = os.path.join(OUT, tag + ".txt")
        open(tour, "w").write(BASE.format(slot=slot) + body)
        env = dict(os.environ, RM_FULL="1", RM_WX="65", RM_WY="88", **ex)
        r = subprocess.run([RM, tour, OUT, tag], capture_output=True, text=True, env=env)
        L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK")]
        log[tag] = {"rc": r.returncode, "lines": L}
        print(tag, r.returncode, [l[8:] for l in L if 'full fidelity' in l or 'int ' in l])
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
