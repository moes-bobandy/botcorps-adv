import sys, re, zlib, numpy as np
sys.path.insert(0, '/tmp/r67/src')
SRC = sys.argv[1] if len(sys.argv) > 1 else '/tmp/r67/tree_c'
txt = open(f'{SRC}/src/live/controlbot/lv_controlbot_data.h').read()
def arr(nm):
    m = re.search(rf'static const \w+ {nm}\[\d+\]\s*=\s*\{{([^}}]*)\}};', txt, re.S)
    return [int(x, 0) for x in m.group(1).replace('\n', ' ').split(',') if x.strip()]
off = arr('LV_CB_OFF'); z = bytes(arr('LV_CB_Z'))
n_slots = int(re.search(r'#define LV_CB_N (\d+)', txt).group(1))
CAP = 45056 - (16 * 220 + 32 + 16 * 152 * 2)   # LV_PG_SLIDE_CAP - LV_PG_SET_B (set 2 reserved first)
def rle(img):
    n = 0
    for y in range(320):
        r = img[y]; x = 0
        while x < 240:
            v = r[x]; k = 1
            while x + k < 240 and k < 255 and r[x + k] == v: k += 1
            n += 3; x += k
    return n
out = {}
for k in range(n_slots):
    img = np.concatenate([np.frombuffer(zlib.decompress(z[off[k*20+s]:off[k*20+s+1]], -15), '<u2').reshape(16, 240) for s in range(20)])
    out[k] = rle(img)
import json; json.dump(out, open('/tmp/r67/rle_budget.json', 'w'))
print('budget for board RLE (SLIDE_CAP - SET_B):', CAP, ' hard row-offset limit 65520')
for k, n in out.items(): print(k, n, 'OVER' if n > CAP else '')
live = [n for k, n in out.items() if k < 33 and k != 3]; cand = [n for k, n in out.items() if k >= 33]
print('max existing live', max(live), 'max cand', max(cand))
