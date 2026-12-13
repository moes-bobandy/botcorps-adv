import subprocess, sys, os, re, json
from concurrent.futures import ThreadPoolExecutor
RM = sys.argv[1]; OUT = sys.argv[2]; os.makedirs(OUT, exist_ok=True)
BASE = "tick 80\nmotion 0\ncontrolbot 0\npage 1\ntick 60\ntap 120 145\ntick 120\ntap 215 292\ntick 90\ntap 215 292\ntick 100\ntap 170 292\ntick 20\ntap 170 292\ntick 40\npage 5\ntick 60\ntap 120 145\ntick 60\n"
START = "tick 320\ntap 120 145\ntick 4\n"; B_ = "tap 170 292\n"
jobs = []
for lv in range(1, 13):
    for T in range(0, 3000, 40): jobs.append((f"f_L{lv}_t{T}", f"dllevel {lv}\n" + START + f"tick {T}\n"))
for lv in (1, 3, 5, 7, 9):
    for k in range(1, 6):
        for m in (2, 4, 7, 10, 13, 16, 22, 32, 45):
            jobs.append((f"o_L{lv}_k{k}_m{m}", f"dllevel {lv}\n" + START + f"dlopen {k}\ntick {m}\n"))
            if m in (4, 7, 10, 13): jobs.append((f"c_L{lv}_k{k}_m{m}", f"dllevel {lv}\n" + START + f"dlopen {k}\ntick 45\n" + B_ + f"tick {m}\n"))
def run(j):
    tag, body = j; p = f"{OUT}/{tag}.txt"; open(p, "w").write(BASE + body)
    r = subprocess.run([RM, p, OUT, tag], capture_output=True, text=True)
    t = [l for l in r.stdout.splitlines() if l.startswith("TOWERS")]
    f = [l for l in r.stdout.splitlines() if 'fidelity' in l]
    for e in ('_ext.rgb', '_int.rgb', '.txt'):
        try: os.remove(f"{OUT}/{tag}{e}")
        except OSError: pass
    return tag, (t[0] if t else None), (f[0].split('diff=')[1] if f else None)
res = {}
with ThreadPoolExecutor(8) as ex:
    for tag, t, f in ex.map(run, jobs): res[tag] = {"t": t, "fid": f}
json.dump(res, open(f"{OUT}/sweep.json", "w"))
mn = 999; mx = -999; bad = []
for tag, v in res.items():
    if not v["t"]: bad.append(tag); continue
    bx = re.findall(r'x\[(-?\d+),(-?\d+)\]', v["t"])
    a = min(int(b[0]) for b in bx); b = max(int(b[1]) for b in bx)
    if a < mn: mn = a; amn = tag
    if b > mx: mx = b; amx = tag
print("runs", len(res), "no-tower-line", len(bad), "nonzero fid", [t for t, v in res.items() if v['fid'] != '0'][:5])
print("min x", mn, amn, " max x", mx, amx)
