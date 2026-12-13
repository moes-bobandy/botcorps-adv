#!/usr/bin/env python3
"""rev7.2 GIBSON scan tower (LV_SC_RADAR) mock driver: real sim tour -> radmock (real lv_radar.h / lv_radar_pad.h + lv_land66.h compositor)."""
import subprocess, sys, os, json
RM = sys.argv[1]; OUT = sys.argv[2]; os.makedirs(OUT, exist_ok=True)
SLOTS = [0, 27, 38]
BASE = "tick 80\nmotion 0\ncontrolbot {slot}\npage 2\ntick 60\ntap 120 145\ntick 260\n"
S = [
 ("01_idle",   ""),
 ("02_picked", "tap 72 292\ntick 40\n"),
 ("03_locked", "tap 72 292\ntick 40\ntap 215 292\ntick 120\n"),
 ("04_hunting","tap 72 292\ntick 40\ntap 215 292\ntick 120\ntap 160 75\ntick 150\n"),
]
# (state, tour body, window x, window y, extra env, slots)
P1 = (91, 42); P2 = (91, 125); HW = (65, 88)
ALT = [("03_locked", HW, {}, "A1_locked_homewin"), ("03_locked", P2, {}, "A2_locked_P2"), ("04_hunting", HW, {}, "A3_hunting_homewin"),
       ("04_hunting", P2, {}, "A4_hunting_P2"), ("04_hunting", P1, {"RM_HUNTBAR": "1"}, "A5_hunting_bannerbar")]
log = {}
for slot in SLOTS:
    for name, body in S:
        tag = "s%02d_%s" % (slot, name); tour = os.path.join(OUT, tag + ".txt")
        open(tour, "w").write(BASE.format(slot=slot) + body)
        w = P1 if name[:2] in ("03", "04") else HW
        env = dict(os.environ, RM_WX=str(w[0]), RM_WY=str(w[1]))
        r = subprocess.run([RM, tour, OUT, tag], capture_output=True, text=True, env=env)
        L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK") or " tap " in l]
        log[tag] = {"rc": r.returncode, "lines": L}
        print(tag, r.returncode, [l for l in L if 'deck re-render' in l or 'tower' in l])
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
for name, w, extra, an in ALT:
    tag = "s00_" + an; src = os.path.join(OUT, "s00_" + name + ".txt")
    env = dict(os.environ, RM_WX=str(w[0]), RM_WY=str(w[1]), **extra)
    r = subprocess.run([RM, src, OUT, tag], capture_output=True, text=True, env=env)
    L = [l for l in r.stdout.splitlines() if l.startswith("RADMOCK")]
    log[tag] = {"rc": r.returncode, "lines": L}; print(tag, r.returncode)
json.dump(log, open(os.path.join(OUT, "render_log.json"), "w"), indent=1)
