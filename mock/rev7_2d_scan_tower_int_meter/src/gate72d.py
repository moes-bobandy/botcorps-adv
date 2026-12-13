#!/usr/bin/env python3
"""rev7.2d gate: EXT == rev7.2c in every frame (hunting tour EXT for the locked states), pre-lock INT+EXT == rev7.2c (idle, picked)."""
import numpy as np, json, sys
N = sys.argv[1]; R = sys.argv[2]
def rd(p): return np.fromfile(p, np.uint8)
res = {}; bad = 0
for slot in (0, 27, 38):
    for k in ("01_idle", "02_picked"):
        for part in ("ext", "int"):
            a = rd(f"{N}/s{slot:02d}_{k}_{part}.rgb"); b = rd(f"{R}/s{slot:02d}_{k}_{part}.rgb")
            d = int((a != b).reshape(-1, 3).any(1).sum()) if a.shape == b.shape else -1
            res[f"s{slot:02d}_{k}_{part}"] = d; bad += d != 0
    for v in "ABC":
        for sg in ("weak", "mid", "strong", "alert"):
            ref = "05_track_alert" if sg == "alert" else "04_hunting"
            a = rd(f"{N}/s{slot:02d}_{v}_{sg}_ext.rgb"); b = rd(f"{R}/s{slot:02d}_{ref}_ext.rgb")
            d = int((a != b).reshape(-1, 3).any(1).sum()) if a.shape == b.shape else -1
            res[f"s{slot:02d}_{v}_{sg}_ext"] = d; bad += d != 0
print("frames compared:", len(res), "nonzero:", bad); json.dump(res, open(sys.argv[3], "w"), indent=1)
sys.exit(1 if bad else 0)
