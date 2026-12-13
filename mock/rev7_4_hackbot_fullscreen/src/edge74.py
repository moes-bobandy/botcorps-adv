import json,re,sys
L=json.load(open(sys.argv[1]+'/render_log.json'))
for k,v in L.items():
    t=[l for l in v['lines'] if l.startswith('TOWERS')]
    if not t: continue
    bx=re.findall(r'i(\d+) z[\d.]+ x\[(-?\d+),(-?\d+)\]',t[0])
    mn=min(int(b[1]) for b in bx); mx=max(int(b[2]) for b in bx)
    print(k[4:30].ljust(28),mn,mx, ' '.join(f"{b[0]}:{b[1]}..{b[2]}" for b in bx))
