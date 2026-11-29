import sys
PFX=sys.argv[1]
import re,sys,glob,statistics as st
names=["LOGbot","MORPHEUS","GIBSON","CONTROL","TERMINAL","HACKbot"]
def rd(f):
    out=[]
    for l in open(f):
        d=dict(kv.split('=') for kv in l.split())
        out.append({k:float(v) for k,v in d.items()})
    return out
tags=[]
for a in range(6):
    for d in (-1,1):
        b=a+d; tags.append((a,b,f"{a}to{b if 0<=b<6 else 'bounce'+('L' if d<0 else 'R')}"))
rows=[]
for a,b,tag in tags:
    H=[];S=[];F=[];N=[];PX=[];W=[];MX=[];F1=[];MC=[]
    for r in (1,2,3):
        log=open(f"{PFX}{r}.log").read()
        m=re.search(rf"TAPCOST {tag} .*handler_ms=([\d.]+)",log); h=float(m.group(1))
        fr=rd(f"{PFX}{r}/xit_{tag}.dev.txt")
        full=[i for i,x in enumerate(fr) if x['px']>=76800]
        last=full[-1] if full else 0
        t0=fr[0]['start']; end=fr[last]['start']+fr[last]['ms']
        settle=h+(end-t0)
        big=[x['ms'] for x in fr if x['ms']>1]
        H.append(h);S.append(settle);N.append(len(full));PX.append(sum(x['px'] for x in fr[:last+1]));W.append(sum(x['win'] for x in fr[:last+1]));MX.append(max(big)); F1.append(big[0])
    rows.append((a,b,tag,st.median(H),st.median(S),st.median(F1),st.median(MX),st.median(N),st.median(PX),st.median(W)))
print("tag | handler_ms | tap->settled_ms | 1st frame ms | worst frame ms | full-screen frames | SPI px to settle | windows")
for r in rows: print("%s | %.1f | %.0f | %.0f | %.0f | %d | %d | %d"%(r[2],*r[3:]))
