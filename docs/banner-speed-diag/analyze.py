import sys,re,statistics as st,glob,os
ref=sys.argv[1]; skip=int(sys.argv[2]) if len(sys.argv)>2 else 12
order="home_p0 home_p1 home_p2 home_p3 home_p4 home_p5 home_p6 home_p7 logbot_sub radarbot_sub mogo_awake g2_terminal hack_intro hack_play hack_open gibson_radar gibson_sel dojo_idle dojo_open".split()
names={"home_p0":"HOME p0 LOGbot","home_p1":"HOME p1 BOTpheus","home_p2":"HOME p2 GIBSONbot","home_p3":"HOME p3 CONTROLbot","home_p4":"HOME p4 TERMINALbot","home_p5":"HOME p5 HACKbot","home_p6":"HOME p6 MOGOTCHIbot still","home_p7":"HOME p7 SONARbot","logbot_sub":"LOGbot sub","radarbot_sub":"SONARbot sub","mogo_awake":"MOGOTCHIbot awake (LCD banner)","g2_terminal":"G2 terminal","hack_intro":"HACKbot intro","hack_play":"HACKbot play","hack_open":"HACKbot tower open","gibson_radar":"GIBSON radar","gibson_sel":"GIBSON radar sel","controlbot":"CONTROLbot screen","dojo_idle":"Dojo idle","dojo_open":"Dojo pillar open"}
rows=[]
for n in order:
    L=[l for l in open(f"out/{ref}/{n}/{n}.dev.txt")][skip:]
    d=[dict(kv.split("=") for kv in l.split()) for l in L]
    ms=[float(x["ms"]) for x in d]; stp=[float(x["step"]) for x in d]
    tko=[int(x["tko"]) for x in d]; spd=int(d[0]["spd"])
    px=0;t=0
    for i in range(1,len(d)):
        dl=tko[i]-tko[i-1]
        if 0<dl<=20: px+=dl; t+=stp[i]
    pxs=px/t*1000 if t else float('nan')
    rows.append((names[n],st.mean(ms),max(ms),st.mean(stp[1:]),pxs,spd))
print("| screen | sim frame ms avg | max | frame period ms | banner px/s | px/frame |")
print("|---|---|---|---|---|---|")
for r in rows: print(f"| {r[0]} | {r[1]:.1f} | {r[2]:.1f} | {r[3]:.1f} | {r[4]:.1f} | {r[5]+1} |")
