import sys; sys.path.insert(0,'/tmp/r67/src')
from sheets import *
CN = ["DAWN BREAK","TEST CARD","CHECKER POP","TIDE POOL","SUNBURST","NEBULA","TARTAN","CHEVRON FLASH","HALFTONE","TRI SPLIT","QUAD SPLIT","OIL SLICK","CANDY BANDS","FIRE ICE","CODE RAIN"]
O='/tmp/r67/out_cands'
try: FB = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf', 16)
except Exception: FB = F
cols, tw, th, pad, lh = 4, 322, 240+135+4, 8, 24
rows = (15+cols-1)//cols
W = cols*(tw+pad)+pad; H = 30 + rows*(th+lh+pad) + pad
S = Image.new('RGB',(W,H),(24,24,28)); d = ImageDraw.Draw(S)
d.text((pad,7),'rev6.7 theme CANDIDATES 1-15 (mock, not in live cycle) - CONTROLbot home, landscape EXT 320x240 (top) + INT 240x135 (below), rev6.7 themed chrome',font=F,fill=(235,235,235))
for i in range(15):
    k=33+i; x=pad+(i%cols)*(tw+pad); y=30+(i//cols)*(th+lh+pad)
    d.text((x,y+2),f'{i+1:>2}  {CN[i]}  (slot {k}, th{k+2})',font=FB,fill=(255,255,255))
    S.paste(Image.open(f'{O}/c{k:02d}_CONTROLbot_EXT320x240.png'),(x,y+lh)); S.paste(Image.open(f'{O}/c{k:02d}_CONTROLbot_INT240x135.png'),(x,y+lh+244))
S.save('/tmp/r67/sheet_cand.png'); print(S.size)
