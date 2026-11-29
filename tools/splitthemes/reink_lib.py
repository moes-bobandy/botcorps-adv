# Split-themes mock (2026-11-29): CONTROLbot v6 still re-ink pipeline, ported from tools/livescan/pack_v1222_themes.py
# (same base / role / samp construction, same controlbot_colorui_reink.cpp), pointed at THIS tree's headers.
import sys, importlib.util, subprocess, re, zlib, os
sys.dont_write_bytecode = True
from pathlib import Path
import numpy as np
from PIL import Image
import scipy.ndimage as ndi
WT = Path(__file__).resolve().parents[2]
V4_SIM = Path('/tmp/split/v4/sim')   # = backup-repo loose/out/controlbot-colorui-1115/v4-24themes/sim with /workspace/cyd-portrait-wt -> /workspace/cyd-scan-diag-wt (same 049ff59)
ZIG = '/home/box/.local/lib/python3.13/site-packages/ziglang/zig'
B = Path('/tmp/split/cb_build'); B.mkdir(parents=True, exist_ok=True)
sp = importlib.util.spec_from_file_location('v2', V4_SIM / 'render_security_color_themes_v2.py')
v2 = importlib.util.module_from_spec(sp); sp.loader.exec_module(v2)
v2.ROOT = Path('/workspace/securitybot'); v2.B = B; v2.ZIG = ZIG
v2.SPEC = WT / 'src/live/controlbot/themes_spec_v2.h'; v2.OUT = WT / 'src/live/controlbot'; v2.LIVE = str(WT / 'src/live')
v2.TOPBAR = v2.ROOT / 'mocks/topbar-v1-matrix-security'
v2.v9c.V5PNG = v2.ROOT / 'mocks/controlbot-bigchip-v5-reference/01_bigchip@1x.png'
(B/'reink.cpp').write_text((V4_SIM / 'controlbot_colorui_reink.cpp').read_text())
subprocess.check_call([ZIG,'c++','-target','x86_64-linux-gnu.2.36','-O2','-std=gnu++17','-w','-I'+str(WT/'src/live'),'-I'+str(WT/'src/live/controlbot'),'-I'+str(V4_SIM),'-o',str(B/'reink_v2'),str(B/'reink.cpp')])
def run_reink(base, role, samp, t):
    (B/'b.rgb').write_bytes(base.tobytes()); (B/'r.u8').write_bytes(role.tobytes()); (B/'s.i16').write_bytes(samp.tobytes())
    subprocess.check_call([str(B/'reink_v2'), str(t), str(B/'b.rgb'), str(B/'r.u8'), str(B/f'o{t}.rgb'), str(B/'s.i16')])
    return np.frombuffer((B/f'o{t}.rgb').read_bytes(), np.uint8).reshape(320, 240, 3).copy()
def coil_rect():
    m = np.zeros((320, 240), bool); m[28:64, 30:210] = True; return m
def coil_pin_mask(base):
    a = base.astype(int); R, G, Bl = a[..., 0], a[..., 1], a[..., 2]
    gold = (R > G) & (G > Bl) & (R - Bl >= 40) & (R >= 90)
    m = np.zeros((320, 240), bool); m[28:62, 30:210] |= gold[28:62, 30:210]
    side = np.zeros_like(m); side[25:316, 0:31] = True; side[25:316, 209:240] = True
    bottom = np.zeros_like(m); bottom[292:316, 31:209] = True
    m |= gold & (side | bottom)
    lab = (abs(R - G) < 20) & (abs(G - Bl) < 16) & (Bl > R) & (R >= 120) & (R < 250)
    m |= lab & side
    return m
base, role, samp0, _, _ = v2.base_and_roles()
gold_lab = coil_pin_mask(base)
a = base.astype(int); R, G, Bl = a[..., 0], a[..., 1], a[..., 2]
gold = (R > G) & (G > Bl) & (R - Bl >= 40) & (R >= 90)
role8 = gold_lab & gold & (role == 0); role9 = gold_lab & ~gold & (role == 0)
lab8, n8 = ndi.label(role8, structure=np.ones((3, 3)))
for k in range(1, n8 + 1):
    ys, xs = np.nonzero(lab8 == k)
    if xs.mean() < 20 and ys.mean() > 305: role8[lab8 == k] = False
role9 &= ~((np.arange(240)[None, :] < 20) & (np.arange(320)[:, None] > 305))
samp = samp0.copy(); lab8, n8 = ndi.label(role8 & ~coil_rect(), structure=np.ones((3, 3))); cents = []
for k in range(1, n8 + 1):
    ys, xs = np.nonzero(lab8 == k); cx, cy = int(round(xs.mean())), int(round(ys.mean())); samp[ys, xs] = (cx, cy); cents.append((cx, cy, xs.size))
ys, xs = np.nonzero(role8 & coil_rect())
seg = (xs - 30) * 12 // 180; samp[ys, xs] = np.stack([30 + (seg * 15 + 7), np.full_like(xs, 45)], 1)
pads = [c for c in cents if c[2] >= 16]
for y, x in zip(*np.nonzero(role9)):
    side = [c for c in pads if (c[0] < 120) == (x < 120) and c[1] < 292]
    c = min(side, key=lambda c: abs(c[1] - y)); samp[y, x] = (c[0], c[1])
role_cp = role.copy(); role_cp[role8] = 8; role_cp[role9] = 9
def still(t): return run_reink(base, role_cp, samp, t)
def to565(im):
    a = im.astype(np.uint32)
    v = (((a[..., 0] >> 3) << 11) | ((a[..., 1] >> 2) << 5) | (a[..., 2] >> 3)).astype('<u2')
    v[1:24, 1:239] = 0
    return v
def strips(v):
    out = []
    for y in range(0, 320, 16):
        co = zlib.compressobj(9, zlib.DEFLATED, -15); out.append(co.compress(v[y:y + 16].tobytes()) + co.flush())
    return out
def grab_arr(txt, nm):
    m = re.search(rf'static const \w+ {nm}\[\d+\]\s*=\s*\{{([^}}]*)\}};', txt, re.S)
    return m, [int(x, 0) for x in m.group(1).replace('\n', ' ').split(',') if x.strip()]
def unpack(sl): return np.concatenate([np.frombuffer(zlib.decompress(z, -15), '<u2').reshape(16, 240) for z in sl])
