import re, json, hashlib, os, numpy as np
from PIL import Image, ImageDraw, ImageFont
O = '/tmp/r67/g2c/out'; OLD = '/tmp/r67/wt/mock/rev6_9b_g2_solid_textart/frames'; S = '/tmp/r67/g2c/sheets'; os.makedirs(S, exist_ok=True)
src = open('/tmp/r67/fw68wt/src/live/controlbot/lv_controlbot_screen.h').read()
NAMES = re.findall(r'"([^"]*)"', re.search(r'LV_CB_NAME\[[^\]]*\]\s*=\s*\{(.*?)\};', src, re.S).group(1))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', 13); FB = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 18)
BG = (24, 24, 28); P = 10
L = lambda p: Image.open(p).convert('RGB')
def th(k): return f'slot {int(k)} {NAMES[int(k)]}'
def tile(im, title, sc=1):
    im = im.resize((im.width * sc, im.height * sc), Image.NEAREST); ls = title.split('\n'); hh = 4 + 16 * len(ls)
    t = Image.new('RGB', (max(im.width, 8 * len(max(ls, key=len)) + 4), im.height + hh), BG); d = ImageDraw.Draw(t)
    for i, l in enumerate(ls): d.text((0, 2 + 16 * i), l, fill=(220, 220, 255), font=F)
    t.paste(im, (0, hh)); return t
def sheet(rows, head, out):
    W = max(sum(t.width for t in r) + P * (len(r) + 1) for r in rows); H = 40 + sum(max(t.height for t in r) + P for r in rows) + P
    im = Image.new('RGB', (W, H), BG); ImageDraw.Draw(im).text((P, 10), head, fill=(255, 255, 255), font=FB); y = 40
    for r in rows:
        x = P
        for t in r: im.paste(t, (x, y)); x += t.width + P
        y += max(t.height for t in r) + P
    im.save(out); return hashlib.sha256(open(out, 'rb').read()).hexdigest(), im.size
def boxed(im, boxes):
    im = im.copy(); d = ImageDraw.Draw(im)
    for (x0, y0, x1, y1), c in boxes: d.rectangle((x0 - 1, y0 - 1, x1 + 1, y1 + 1), outline=c)
    return im
art = [" ___________ "] + ["|###########|"] * 8 + ["|___________|"]
t0 = 18095; st = []; t = t0
for r, s in enumerate(art):
    acc = sum(10 + ((r * 7 + c * 11) % 3) * 3 for c in range(len(s))); st.append((t, t + acc)); t += acc + (120 if r == 9 else 32)
def state(rel):
    done = sum(1 for a, b in st if rel >= b); typ = next((i for i, (a, b) in enumerate(st) if a <= rel < b), None)
    return f'{done}/10 lines' + (f', typing line {typ + 1}' if typ is not None else '')
REL = {18000: 18000, 18180: 18180, 18275: 18300, 18475: 18480, 18680: 18690, 18875: 18900, 19080: 19080, 19280: 19290, 19480: 19500, 19680: 19680, 19885: 19890, 20085: 20100, 24000: 24000}
T = list(REL); res = {}
CORPS = ((156, 54, 184, 58), (255, 255, 0)); TAB = ((12, 4, 232, 10), (0, 255, 255))
# old vs new
rows = []
for k in ['00', '27', '38']:
    old = L(f'{OLD}/B9b_s{k}_art_24000_EXT320x240.png'); new = L(f'{O}/B9c_s{k}_art_24000_EXT320x240.png')
    z = boxed(new, [CORPS, TAB]).crop((140, 0, 320, 100))
    rows.append([tile(old, f'TERMINALbot / G2 typist + text-art / EXT\nOLD rev6.9b / {th(k)} / final', 2),
                 tile(new, f'TERMINALbot / G2 typist + text-art / EXT\nNEW rev6.9c (top-right corner) / {th(k)} / final', 2),
                 tile(z, f'NEW rev6.9c zoom 4x, corps/art edge\n{th(k)} / crop x140-319 y0-99\nyellow = "corps" bbox, cyan = tab row', 4)])
res['oldnew'] = sheet(rows, 'MOCK B rev6.9c: OLD rev6.9b vs NEW (text-art moved up to the top-right corner). MOCK ONLY', f'{S}/B9c_old_vs_new.png')
# VAPOR strip
rows = []; row = []
for tt in T:
    row.append(tile(L(f'{O}/B9c_s00_art_{tt}_EXT320x240.png'), f'TERMINALbot / G2 typist + text-art (corner) / EXT\nrev6.9c / {th(0)}\nt={REL[tt]/1000:.2f}s {state(REL[tt])}'))
    if len(row) == 5: rows.append(row); row = []
if row: rows.append(row)
new = L(f'{O}/B9c_s00_art_24000_EXT320x240.png')
rows.append([tile(boxed(new, [CORPS, TAB]).crop((140, 0, 320, 100)), 'TERMINALbot / G2 / rev6.9c final 4x\ncorps/art edge, crop x140-319 y0-99\nslot 0 VAPOR GRID', 4),
             tile(new.crop((233, 6, 320, 100)), 'TERMINALbot / G2 / rev6.9c final art 4x\ncrop x233-319 y6-99 / slot 0 VAPOR GRID', 4)])
res['strip00'] = sheet(rows, 'MOCK B rev6.9c: text-art TERMINALbot in the top-right corner, line by line (VAPOR). MOCK ONLY', f'{S}/B9c_strip_s00.png')
for n, (h, sz) in res.items(): print(n, sz, h)
