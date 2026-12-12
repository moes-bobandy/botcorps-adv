import numpy as np
from PIL import Image, ImageDraw, ImageFont
L=lambda f: Image.fromarray(np.fromfile(f,np.uint8).reshape(240,320,3))
F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',22); Fs=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',18)
S=4; W=320*S; H=240*S; LH=90; PAD=16
C='"NO THREATS - TAP SCAN   SD OK 14.5G FREE   HEAP -- FREE"'
TH={'00':'VAPOR','27':'slot 27 PINK BLUE SPLIT','38':'slot 38 NEBULA'}
def rows_for(k):
    t=TH[k]
    return [
     [(f'rev7.0g CLEAR marquee, offset 160 px','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / ALL / clear',f'frames/c{k}_all_o160_extA.rgb',C),
      (f'rev7.0g CLEAR marquee, offset 500 px','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / ALL / clear',f'frames/c{k}_all_o500_extA.rgb',C),
      (f'rev7.0g CLEAR marquee, SD ERR state (no card): "SD NONE", offset 330 px','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / SAVE SD ERR / clear',f'frames/c{k}_save_sderr_o330_extA.rgb','"NO THREATS - TAP SCAN   SD NONE   HEAP -- FREE"')],
     [(f'rev7.0g DEAUTH alert takeover, offset 160 px','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / DEAUTH alert',f'frames/a{k}_deauth_o160_extA.rgb','"DEAUTH ATTACK? 20 DEAUTH/DISASSOC FRAMES SEEN"'),
      (f'rev7.0g FLOCK alert takeover, offset 160 px (hunt-match line, NEW use)','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / FLOCK alert',f'frames/a{k}_flock_o160_extA.rgb','"!! WIFI: Flock-A7F21C  CH11  -61dBm  WPA2  BSSID 3C:84:6A:12:0E:02  TYPE CCTV  FLOCK MATCH 1/1  20 SEEN !!"'),
      (f'rev7.0g DRONE alert takeover, offset 160 px (hunt-match line, NEW use)','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / DRONE alert',f'frames/a{k}_drone_o160_extA.rgb','"!! WIFI: TELLO-5A21B3  CH1  -66dBm  OPEN  BSSID 3C:84:6A:12:15:03  TYPE DRONE  DRONE MATCH 1/1  20 SEEN !!"')],
     [(f'rev7.0g HACK alert takeover, offset 160 px (hunt-match line, NEW use)','LOGbot / log subscreen / EXT 320x240 / rev7.0g / '+t+' / HACK alert',f'frames/a{k}_hack_o160_extA.rgb','"!! WIFI: TELLO-5A21B3  CH1  -66dBm  OPEN  BSSID 3C:84:6A:12:15:03  TYPE DRONE  HACK MATCH 1/3  20 SEEN !!"'),
      (f'HOME reference: LOGbot home alert banner, DEAUTH, offset 160 px','LOGbot / home / EXT 320x240 / rev7.0g / '+t+' / DEAUTH alert (reference)',f'frames/h{k}_deauth_o160_extA.rgb','"DEAUTH ATTACK? 20 DEAUTH/DISASSOC FRAMES SEEN"'),
      (f'rev7.0g LOGbot HOME frame: normal banner (unchanged)','LOGbot / home / EXT 320x240 / rev7.0g / '+t,f'frames/c{k}_home_o000_extA.rgb','normal home banner "SCANNING WIFI..."')],
    ]
cw=W+PAD; ch=H+LH+PAD
for k in TH:
    rows=rows_for(k)
    sheet=Image.new('RGB',(PAD+3*cw, 50+3*ch),(20,20,20)); d=ImageDraw.Draw(sheet)
    d.text((PAD,12),f'LOGbot rev7.0g MOCK - banner always shows detection readout: clear = status + SD + HEAP marquee; DEAUTH/FLOCK/DRONE/HACK alert takes over ({TH[k]}, 4x)',fill=(255,255,255),font=F)
    for r,row in enumerate(rows):
        for c,(a,b,f,tx) in enumerate(row):
            x=PAD+c*cw; y=50+r*ch
            d.text((x,y+4),a,fill=(255,230,120),font=F); d.text((x,y+34),b,fill=(200,200,200),font=Fs)
            d.text((x,y+60),'banner text: '+tx,fill=(160,200,255),font=Fs)
            sheet.paste(L(f).resize((W,H),Image.NEAREST),(x,y+LH))
    sheet.save(f'sheets/alerts_4x_{k}_rev7.0g.png'); print(k, sheet.size)
