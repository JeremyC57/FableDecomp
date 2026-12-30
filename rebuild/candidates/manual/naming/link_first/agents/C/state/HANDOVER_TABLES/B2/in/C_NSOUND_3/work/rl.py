"""rl.py: out/readers_all.txt = rows outside the kit that read a changed header (through headers and included sources too); thin_own.txt = rows outside that include a source of the kit"""
import re,os,glob
L='SCRATCH/lanes/CD2/'; I=L+'n3/t/rebuild/include/'; ch={'libpk/'+f for f in os.listdir(L+'n3/hdr/libpk')}
inc=lambda t:set(re.findall(r'^\s*#\s*include\s*"([^"]+)"',t,re.M)); H={}
for d in('libpk','engine','stlport','.'):
    for f in glob.glob(I+d+'/*.h'): k=os.path.relpath(f,I); H[k]=inc(open(f,errors='replace').read())
bad=set(ch)
while True:
    n={k for k,v in H.items() if v&bad}|bad
    if n==bad: break
    bad=n
src={f[-12:-4]:inc(open(f,errors='replace').read()) for f in glob.glob(L+'tree/rebuild/src/compiled/*/*/*.cpp')}; R={r for r,v in src.items() if v&bad}
thin=lambda v:{m[1] for x in v for m in [re.search(r'_([0-9a-f]{8})\.cpp$',x)] if m}; own=set(open(L+'n3/rows.txt').read().split()); U=set(own)
for S in (R,U):
    while True:
        n={r for r,v in src.items() if thin(v)&(S|own)}
        if n<=S: break
        S|=n
R|=U; open(L+'n3/out/readers_all.txt','w').write('\n'.join(sorted(R-own))+'\n'); u=sorted(U-own); open(L+'n3/thin_own.txt','w').write('\n'.join(u)+'\n'); open(L+'n3/unwrows.txt','w').write('\n'.join(x for x in u if x>='01200000')+'\n')
print('headers',len(bad),'readers outside',len(R-own),'rows that include a source of the kit',len(u))
