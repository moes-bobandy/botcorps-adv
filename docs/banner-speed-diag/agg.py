import re,statistics as st
def load(p):
    r={}
    for l in open(p).read().splitlines()[2:]:
        c=[x.strip() for x in l.strip('|').split('|')]
        r[c[0]]=[float(x) for x in c[1:]]
    return r
B=[load(f"out/tab_b_r{k}.md") for k in (1,2,3)]; L=[load(f"out/tab_l_r{k}.md") for k in (1,2,3)]
print("| screen | v1.2.34 frame ms (med of 3) | banner px/s | lag-tip 1db487f frame ms | px/s |")
print("|---|---|---|---|---|")
for n in B[0]:
    def med(R,i): 
        v=[r[n][i] for r in R]; return st.median(v)
    f=lambda x:"n/a" if x!=x else f"{x:.0f}" if x>=100 else f"{x:.1f}"
    print(f"| {n} | {f(med(B,0))} (period {f(med(B,2))}) | {f(med(B,3))} | {f(med(L,0))} (period {f(med(L,2))}) | {f(med(L,3))} |")
