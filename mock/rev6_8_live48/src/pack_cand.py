# Split-themes mock (2026-11-29): append CONTROLbot slots 27..32 (the 6 splits, re-ink t 30..35 = EXT 19..24) to LV_CB_Z and their
# 19x19 corners to LV_PG_CORNER_Z. Slots 0..26 are copied byte-for-byte (sanity: slots 0..10, 12..26 re-ink to the stored pixels;
# slot 11 CYBER TEAL is a known v1.2.22 in-place edit the old re-ink copy cannot reproduce, and it is not touched).
import sys; sys.path.insert(0, __import__('os').path.dirname(__file__))
from reink_lib import *
NEWT = list(range(36, 51))
cbd_path = WT / 'src/live/controlbot/lv_controlbot_data.h'; cbd = cbd_path.read_text()
assert '#define LV_CB_N 33' in cbd
_, offs = grab_arr(cbd, 'LV_CB_OFF'); _, zb = grab_arr(cbd, 'LV_CB_Z'); zb = bytes(zb)
old = [[zb[offs[k*20+s]:offs[k*20+s+1]] for s in range(20)] for k in range(33)]
for k, t in [(0, 23), (24, 27), (25, 28), (26, 29), (27, 30), (32, 35)]:
    d = int((unpack(old[k]) != to565(still(t))).sum()); print('sanity slot', k, 't', t, d, 'px'); assert d == 0
frames = {}
for i, t in enumerate(NEWT):
    im = still(t); frames[33 + i] = to565(im); Image.fromarray(im).save(B / f'slot{33+i}_t{t}.png')
slots = old + [strips(frames[k]) for k in range(33, 48)]
blob = bytearray(); no = [0]
for sl in slots:
    for z in sl: blob += z; no.append(len(blob))
assert bytes(blob[:len(zb)]) == zb
lines = []
for ln in cbd.splitlines():
    if ln.startswith('static const uint32_t LV_CB_OFF'): break
    lines.append('#define LV_CB_N 48' if ln.startswith('#define LV_CB_N ') else ln)
lines.append(f'static const uint32_t LV_CB_OFF[{len(no)}] = {{{",".join(map(str, no))}}};')
lines.append(f'static const uint8_t LV_CB_Z[{len(blob)}] = {{')
for i in range(0, len(blob), 32): lines.append(','.join(str(b) for b in blob[i:i + 32]) + ',')
lines.append('};')
cbd_path.write_text('\n'.join(lines) + '\n')
print('LV_CB_Z', len(zb), '->', len(blob), 'B; slots 48')
pd_path = WT / 'src/live/pager/lv_pager_data.h'; pd = pd_path.read_text()
assert re.search(r'#define LV_PG_NSLOT\s+33', pd)
mo, co = grab_arr(pd, 'LV_PG_CORNER_OFF'); mz, cz = grab_arr(pd, 'LV_PG_CORNER_Z'); cz = bytes(cz)
oldc = [cz[co[k]:co[k+1]] for k in range(33)]
tmpl = np.frombuffer(zlib.decompress(oldc[11], -15), '<u2').reshape(19, 19).copy()
def corner(v):
    c = tmpl.copy(); c[0:3, 1] = v[301, 222]; c[0:15, 18] = v[300, 239]
    comp = zlib.compressobj(9, zlib.DEFLATED, -15, 9); return comp.compress(c.tobytes()) + comp.flush()
for k, t in [(0, 23), (24, 27), (26, 29), (27, 30)]:
    d = int((np.frombuffer(zlib.decompress(oldc[k], -15), '<u2') != np.frombuffer(zlib.decompress(corner(to565(still(t))), -15), '<u2')).sum())
    print('sanity corner', k, d); assert d == 0
cs = oldc + [corner(frames[k]) for k in range(33, 48)]
cb = bytearray(); cn = [0]
for z in cs: cb += z; cn.append(len(cb))
pd = re.sub(r'#define LV_PG_NSLOT(\s+)33', r'#define LV_PG_NSLOT\g<1>48', pd, count=1)
txt = f'static const uint32_t LV_PG_CORNER_OFF[{len(cn)}] = {{ {", ".join(map(str, cn))} }};\n'
txt += f'static const uint8_t LV_PG_CORNER_Z[{len(cb)}] = {{\n' + ',\n'.join(', '.join(str(b) for b in cb[k:k+16]) for k in range(0, len(cb), 16)) + '\n};'
pd = pd[:mo.start()] + txt + pd[mz.end():]
pd_path.write_text(pd); print('corners', len(cz), '->', len(cb))
