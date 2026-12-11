import re, json, hashlib, numpy as np
from PIL import Image, ImageDraw, ImageFont
O = '/tmp/r67/g2/out'; S = '/tmp/r67/g2/sheets'; import os; os.makedirs(S, exist_ok=True)
src = open('/tmp/r67/fw68wt/src/live/controlbot/lv_controlbot_screen.h').read()
NAMES = re.findall(r'"([^"]*)"', re.search(r'LV_CB_NAME\[[^\]]*\]\s*=\s*\{(.*?)\};', src, re.S).group(1))
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf', 13); FB = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 18)
rep = json.load(open(f'{O}/g2_report.json'))
BG = (24, 24, 28); P = 10
def th(k): return f'slot {k} {NAMES[k]}'
def tile(im, title, sc=1):
    im = im.resize((im.width * sc, im.height * sc), Image.NEAREST); ls = title.split('\n'); hh = 4 + 16 * len(ls)
    t = Image.new('RGB', (im.width, im.height + hh), BG); d = ImageDraw.Draw(t)
    for i, l in enumerate(ls): d.text((0, 2 + 16 * i), l, fill=(220, 220, 255), font=F)
    t.paste(im, (0, hh)); return t
def grid(rows, head, out):
    W = max(sum(t.width for t in r) + P * (len(r) + 1) for r in rows); H = 40 + sum(max(t.height for t in r) + P for r in rows) + P
    im = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(im); d.text((P, 10), head, fill=(255, 255, 255), font=FB); y = 40
    for r in rows:
        x = P
        for t in r: im.paste(t, (x, y)); x += t.width + P
        y += max(t.height for t in r) + P
    im.save(out); return hashlib.sha256(open(out, 'rb').read()).hexdigest(), im.size
L = lambda p: Image.open(p).convert('RGB')
res = {}
# sheet A: home vs G2 subscreen per theme, 2x
rows = []
for k in [0, 27, 38, 1]:
    rows.append([tile(L(f'{O}/home_s{k:02d}_EXT320x240.png'), f'TERMINALbot / home / EXT / {th(k)}', 2),
                 tile(L(f'{O}/A_s{k:02d}_EXT320x240.png'), f'TERMINALbot / G2 typist / EXT / {th(k)}', 2),
                 tile(L(f'{O}/home_s{k:02d}_INT240x135.png'), f'TERMINALbot / home / INT', 2),
                 tile(L(f'{O}/A_s{k:02d}_INT240x135.png'), f'TERMINALbot / G2 typist / INT / {th(k)}', 2)])
res['A'] = grid(rows, 'MOCK A rev6.9: TERMINALbot G2 typist subscreen, landscape Adv (EXT 320x240 + INT 240x135, 2x). Face box + INT change only. MOCK ONLY', f'{S}/A_terminal_g2_subscreen_2x.png')
# side-by-side vs CYD original (VAPOR)
rows = [[tile(L(f'{O}/cyd_s00_24000_240x320.png'), 'TERMINALbot / G2 typist / CYD 240x320 (v1.2.37 original) / slot 0 VAPOR GRID', 2),
         tile(L(f'{O}/A_s00_EXT320x240.png'), 'TERMINALbot / G2 typist / Adv EXT (mock A) / slot 0', 2),
         tile(L(f'{O}/A_s00_INT240x135.png'), 'TERMINALbot / G2 typist / Adv INT (mock A) / slot 0', 2)],
        [tile(L(f'{O}/B_s00_plain_24000_EXT320x240.png'), 'TERMINALbot / G2 typist / landscape 320x240 plain (mock B base) / slot 0', 2),
         tile(L(f'{O}/B_s00_art_24000_EXT320x240.png'), 'TERMINALbot / G2 typist / landscape 320x240 + text-art bot (mock B) / slot 0', 2)]]
res['SXS'] = grid(rows, 'TERMINALbot G2 typist: CYD original vs landscape Adv mocks (same renderer, same instant rel 24.0 s), 2x. MOCK ONLY', f'{S}/SXS_g2_cyd_vs_adv_2x.png')
# sheet B: frame strip per theme + 4x zoom of final art
art = [" ___________ ", "|           |", "| ___   ___ |", "||   | |   ||", "||___| |___||", "|           |", "|           |", "|           |", "|           |", "|___________|"]
t0 = 18095; st = []; t = t0
for r, s in enumerate(art):
    acc = sum(10 + ((r * 7 + c * 11) % 3) * 3 for c in range(len(s))); st.append((t, t + acc)); t += acc + (120 if r == 9 else 32)
def state(rel):
    done = sum(1 for a, b in st if rel >= b); typ = next((i for i, (a, b) in enumerate(st) if a <= rel < b), None)
    return f'{done}/10 lines' + (f', typing line {typ + 1}' if typ is not None else '')
for k in [0, 27, 38]:
    fr = rep['B'][str(k)]['frames']; rows = []; row = []
    for i, f in enumerate(fr):
        row.append(tile(L(f'{O}/B_s{k:02d}_art_{f["t"]}_EXT320x240.png'), f'TERMINALbot / G2 typist+art / EXT\n{th(k)}\nt={f["rel_ms"]/1000:.2f}s {state(f["rel_ms"])}'))
        if len(row) == 5: rows.append(row); row = []
    if row: rows.append(row)
    a = L(f'{O}/B_s{k:02d}_art_24000_EXT320x240.png').crop((233, 77, 320, 171))
    rows.append([tile(a, f'TERMINALbot / G2 typist / EXT / final art 4x\n(crop x233-319 y77-170) / {th(k)}', 4)])
    res[f'B{k}'] = grid(rows, f'MOCK B rev6.9: text-art TERMINALbot types line by line after the readout (G2 landscape 320x240, {th(k)}). MOCK ONLY', f'{S}/B_g2_textart_strip_s{k:02d}.png')
for n, (h, sz) in res.items(): print(n, sz, h)
json.dump({n: [h, sz] for n, (h, sz) in res.items()}, open(f'{S}/sheets.json', 'w'))
