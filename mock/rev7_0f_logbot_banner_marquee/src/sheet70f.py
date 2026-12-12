import numpy as np
from PIL import Image, ImageDraw, ImageFont
L=lambda f: Image.fromarray(np.fromfile(f,np.uint8).reshape(240,320,3))
F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',22); Fs=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',18)
S=4; W=320*S; H=240*S; LH=64; PAD=16
rows=[
 [('rev7.0e (c8d7319) - REJECTED cell readout','LOGbot / log subscreen / EXT 320x240 / rev7.0e / VAPOR / ALL','../ls70e/out/s00_all_extA.rgb'),
  ('rev7.0f marquee, scroll offset 160 px (t = 2.40 s)','LOGbot / log subscreen / EXT 320x240 / rev7.0f / VAPOR / ALL','frames/f00_all_o160_extA.rgb'),
  ('rev7.0f marquee, scroll offset 330 px (t = 4.95 s)','LOGbot / log subscreen / EXT 320x240 / rev7.0f / VAPOR / ALL','frames/f00_all_o330_extA.rgb')],
 [('rev7.0f marquee, scroll offset 500 px (t = 7.50 s)','LOGbot / log subscreen / EXT 320x240 / rev7.0f / VAPOR / ALL','frames/f00_all_o500_extA.rgb'),
  ('rev7.0f marquee, SD ERR state (no card): "SD NONE", offset 330 px','LOGbot / log subscreen / EXT 320x240 / rev7.0f / VAPOR / SAVE SD ERR','frames/f00_save_sderr_o330_extA.rgb'),
  ('rev7.0f LOGbot HOME frame: normal banner (unchanged)','LOGbot / home / EXT 320x240 / rev7.0f / VAPOR','frames/f00_home_o000_extA.rgb')],
]
cw=W+PAD; ch=H+LH+PAD
sheet=Image.new('RGB',(PAD+3*cw, 50+2*ch),(20,20,20)); d=ImageDraw.Draw(sheet)
d.text((PAD,12),'LOGbot rev7.0f MOCK - EXT top banner marquee "SD OK 14.5G FREE   HEAP -- FREE" in the banner font/colour, scrolling right-to-left (4x)',fill=(255,255,255),font=F)
for r,row in enumerate(rows):
  for c,(a,b,f) in enumerate(row):
    x=PAD+c*cw; y=50+r*ch
    d.text((x,y+4),a,fill=(255,230,120),font=F); d.text((x,y+34),b,fill=(200,200,200),font=Fs)
    sheet.paste(L(f).resize((W,H),Image.NEAREST),(x,y+LH))
sheet.save('sheets/marquee_4x_VAPOR_rev7.0e_vs_rev7.0f.png'); print(sheet.size)
