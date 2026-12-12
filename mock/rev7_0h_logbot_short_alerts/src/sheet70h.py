import numpy as np
from PIL import Image, ImageDraw, ImageFont
L=lambda f: Image.fromarray(np.fromfile(f,np.uint8).reshape(240,320,3))
F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',22); Fs=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',18)
S=4; W=320*S; H=240*S; LH=90; PAD=16
G='/tmp/r67/ls70g/frames/'
rows=[[('rev7.0g FLOCK alert (hunt-match line), offset 160 px', 'LOGbot / log subscreen / EXT 320x240 / rev7.0g / VAPOR / FLOCK alert', '/tmp/r67/ls70g/frames/a00_flock_o160_extA.rgb', '"!! WIFI: Flock-A7F21C  CH11  -61dBm  WPA2  BSSID 3C:84:6A:12:0E:02  TYPE CCTV  FLOCK MATCH 1/1  20 SEEN !!"'), ('rev7.0h FLOCK alert (short line, NEW), offset 160 px', 'LOGbot / log subscreen / EXT 320x240 / rev7.0h / VAPOR / FLOCK alert', 'frames/a00_flock_o160_extA.rgb', '"FLOCK CAMERA? Flock-A7F21C -61dBm CH11"')], [('rev7.0g DRONE alert (hunt-match line), offset 160 px', 'LOGbot / log subscreen / EXT 320x240 / rev7.0g / VAPOR / DRONE alert', '/tmp/r67/ls70g/frames/a00_drone_o160_extA.rgb', '"!! WIFI: TELLO-5A21B3  CH1  -66dBm  OPEN  BSSID 3C:84:6A:12:15:03  TYPE DRONE  DRONE MATCH 1/1  20 SEEN !!"'), ('rev7.0h DRONE alert (short line, NEW), offset 160 px', 'LOGbot / log subscreen / EXT 320x240 / rev7.0h / VAPOR / DRONE alert', 'frames/a00_drone_o160_extA.rgb', '"DRONE NEARBY? TELLO-5A21B3 -66dBm CH1"')], [('rev7.0g HACK alert (hunt-match line), offset 330 px - REMOVED in rev7.0h', 'LOGbot / log subscreen / EXT 320x240 / rev7.0g / VAPOR / HACK alert', '/tmp/r67/ls70g/frames/a00_hack_o330_extA.rgb', '"!! WIFI: TELLO-5A21B3  CH1  -66dBm  OPEN  BSSID 3C:84:6A:12:15:03  TYPE DRONE  HACK MATCH 1/3  20 SEEN !!"'), ('rev7.0h former-HACK case: no alert, clear marquee, offset 330 px', 'LOGbot / log subscreen / EXT 320x240 / rev7.0h / VAPOR / HACK case = clear', 'frames/a00_hack_o330_extA.rgb', '"NO THREATS - TAP SCAN   SD OK 14.5G FREE   HEAP -- FREE"')]]
cw=W+PAD; ch=H+LH+PAD
sheet=Image.new('RGB',(PAD+2*cw, 50+3*ch),(20,20,20)); d=ImageDraw.Draw(sheet)
d.text((PAD,12),'LOGbot rev7.0h MOCK - short FLOCK / DRONE alert lines, HACK alert removed (4x, VAPOR): left = rev7.0g, right = rev7.0h for FLOCK and DRONE; bottom = former-HACK case',fill=(255,255,255),font=F)
for r,row in enumerate(rows):
  for c,(a,b,f,tx) in enumerate(row):
    x=PAD+c*cw; y=50+r*ch
    d.text((x,y+4),a,fill=(255,230,120),font=F); d.text((x,y+34),b,fill=(200,200,200),font=Fs)
    d.text((x,y+60),'banner text: '+tx,fill=(160,200,255),font=Fs)
    sheet.paste(L(f).resize((W,H),Image.NEAREST),(x,y+LH))
sheet.save('sheets/alerts_4x_VAPOR_rev7.0g_vs_rev7.0h.png'); print(sheet.size)
