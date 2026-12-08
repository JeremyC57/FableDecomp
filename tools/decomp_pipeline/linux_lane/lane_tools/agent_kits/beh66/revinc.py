# revinc.py <header rel e.g. engine/CThing.h>: landed row sources (and tests) that include it directly or through other rebuild/include headers.
import os,re,sys
W=os.environ['W']; inc=W+'/rebuild/include'; tgt=sys.argv[1]
rx=re.compile(r'^\s*#\s*include\s+"([^"]+)"',re.M)
g={}
for d,_,fs in os.walk(inc):
    for f in fs:
        p=os.path.relpath(os.path.join(d,f),inc)
        try: g[p]=set(rx.findall(open(os.path.join(d,f),errors='ignore').read()))
        except: pass
hit={tgt}; ch=True
while ch:
    ch=False
    for h,s in g.items():
        if h not in hit and s & hit: hit.add(h); ch=True
out=[]
for d,_,fs in os.walk(W+'/rebuild/src/compiled'):
    for f in fs:
        if f.endswith('.cpp'):
            p=os.path.join(d,f)
            if set(rx.findall(open(p,errors='ignore').read())) & hit: out.append(p)
print(len(hit),'headers',len(out),'sources',file=sys.stderr)
print('\n'.join(sorted(out)))
