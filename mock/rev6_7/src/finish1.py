import sys, numpy as np, json
sys.path.insert(0, '/tmp/r67/src')
from sheets import *
chrome = np.ones((240, 320), bool); chrome[1:24, 1:319] = False; chrome[46:194, 86:234] = False
bad = {}
for k in range(33):
    if k == 3: continue
    T = np.load(f'{OUT}/tpl_{k:02d}_888.npy')
    for bot in ('CONTROLbot', 'GIBSONbot'):
        p = f'{OUT}/s{k:02d}_{bot}_EXT320x240.png'
        if not os.path.exists(p): continue
        f = np.array(Image.open(p).convert('RGB'))
        # frame chrome == template outside banner interior / face window / pin-label text? count diffs
        d = ((f != T).any(2) & chrome).sum(); bad[f'{k}:{bot}'] = int(d)
print('frame vs template chrome-region diffs (pin labels/chip live text expected):', sorted(set(bad.values()))[:6], max(bad.values()))
G = [1, 5, 18, 27]
t = []
for k in G:
    t.append((Image.open(f'{OUT}/s{k:02d}_GIBSONbot_EXT320x240.png'), f'GIBSONbot EXT {k:02d} {NAMES[k]}'))
for k in G:
    t.append((Image.open(f'{OUT}/s{k:02d}_GIBSONbot_INT240x135.png'), f'GIBSONbot INT {k:02d} {NAMES[k]}'))
S = sheet(t[:4], 4, '/tmp/r67/sheet_C.png', 'rev6.7 GIBSONbot home EXT (top) - 4 representative themes')
# add INT row manually
im = Image.open(S); W, H = im.size; out = Image.new('RGB', (W, H + 135 + 26), (24, 24, 28)); out.paste(im, (0, 0)); d = ImageDraw.Draw(out)
for i, (a, lab) in enumerate(t[4:]):
    x = 6 + i * 326; out.paste(a, (x, H + 20)); d.text((x, H + 2), lab, font=F, fill=(255, 255, 255))
out.save('/tmp/r67/sheet_C.png')
