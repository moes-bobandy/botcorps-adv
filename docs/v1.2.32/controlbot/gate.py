import numpy as np, json
from PIL import Image
M='/workspace/out/'
def mock(p): return np.array(Image.open(M+p).convert('RGB'))[::3,::3]
def rgb(p): return np.fromfile(p,np.uint8).reshape(320,240,3)
CO={'off':mock('cyd-controlbot-contrast/controlbot_contrast_off@3x.png'),'on':mock('cyd-controlbot-contrast/controlbot_contrast_on@3x.png')}
EX={'off':mock('cyd-controlbot-exit-wide/controlbot_exit_off@3x.png'),'lnchr':mock('cyd-controlbot-exit-wide/controlbot_exit_lnchr@3x.png')}
CF=mock('cyd-controlbot-exit-confirm/controlbot_exit_confirm@3x.png')
PAN=(slice(220,291),slice(45,197)); CHIP=(slice(221,243),slice(46,114)); EXR=(slice(256,290),slice(116,196)); DLG=(slice(110,176),slice(28,212))
def bb(d):
    ys,xs=np.nonzero(d); return None if not len(xs) else [int(xs.min()),int(ys.min()),int(xs.max()),int(ys.max())]
def cnt(a,b,r=None):
    d=(a!=b).any(-1)
    if r: m=np.zeros_like(d); m[r]=1; d=d&m
    return int(d.sum()), bb(d)
res={}
for st,c,e,dl in [('off','off','off',0),('on','on','off',0),('off2','off','off',0),('lnchr','off','lnchr',0),('confirm','off','off',1),('cancel','off','off',0),('afteroff','off','off',0)]:
    n=rgb('n/%s.rgb'%st); b=rgb('b/%s.rgb'%st)
    exp=b.copy(); exp[PAN]=EX[e][PAN]; exp[CHIP]=CO[c][CHIP]
    if dl: exp[DLG]=CF[DLG]
    r={'vs_expected_full_frame':cnt(n,exp),
       'chip_vs_contrast_mock':cnt(n,CO[c],CHIP),'exit_vs_wide_mock':cnt(n,EX[e],EXR),
       'panel_rest_vs_wide_mock':None,'outside_panel_dialog_vs_3d7d548':None,
       'full_vs_mock_still_raw':cnt(n,CF if dl else EX[e])}
    m=np.zeros((320,240),bool); m[PAN]=1; m[CHIP]=0
    d=(n!=EX[e]).any(-1)&m; r['panel_rest_vs_wide_mock']=[int(d.sum()),bb(d)]
    m=np.ones((320,240),bool); m[PAN]=0
    if dl: m[DLG]=0
    d=(n!=b).any(-1)&m; r['outside_panel_dialog_vs_3d7d548']=[int(d.sum()),bb(d)]
    if dl: r['dialog_vs_confirm_mock']=cnt(n,CF,DLG)
    res[st]=r
print(json.dumps(res,indent=1))
json.dump(res,open('gate_ctl.json','w'),indent=1)
