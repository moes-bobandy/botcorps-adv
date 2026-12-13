#!/usr/bin/env python3
"""rev7.2d driver: rev7.2c tours; locked states use the HUNT tour (EXT identical to rev7.2c 04_hunting), RM_INT=A|B|C picks the INT meter, RM_SIG the example state."""
import subprocess, sys, os, json
RM = sys.argv[1]; OUT = sys.argv[2]; os.makedirs(OUT, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 2\ntick 60\ntap 120 145\ntick 260\n"
PICK = "tap 72 292\ntick 40\n"; LOCK = PICK + "tap 215 292\ntick 120\n"; HUNT = LOCK + "tap 160 75\ntick 150\n"
jobs = []
for slot in (0, 27, 38):
    jobs += [("s%02d_01_idle" % slot, slot, "", {}), ("s%02d_02_picked" % slot, slot, PICK, {})]   # pre-lock INT: terminal, no RM_INT
    for v in "ABC":
        for sg in ("weak", "mid", "strong", "alert"):
            jobs.append(("s%02d_%s_%s" % (slot, v, sg), slot, HUNT, {"RM_INT": v, "RM_SIG": sg}))
log = {}
for tag, slot, body, ex in jobs:
    tour = os.path.join(OUT, tag + ".txt"); open(tour, "w").write(BASE.format(slot=slot) + body)
    env = dict(os.environ, RM_FULL="1", RM_WX="65", RM_WY="88", **ex)
    r = subprocess.run([RM, tour, OUT, tag], capture_output=True, text=True, env=env)
    L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK")]
    log[tag] = {"rc": r.returncode, "lines": L}
    print(tag, r.returncode, [l[8:] for l in L if 'int meter' in l or 'int header' in l])
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
