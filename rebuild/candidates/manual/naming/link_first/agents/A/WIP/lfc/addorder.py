# addorder.py [--write] : landed game rows with a file of their own and no line in link_order.txt get a line behind the next lower address that has one.
# Left out: thin rows (their object is the included row's), body-less library stubs, sources marked Library: / Vendor-proof: (their code comes from the library).
import glob,re,sys,bisect
P='rebuild/oracles/link_order.txt'; b=open(P,'rb').read().decode(); nl='\r\n' if '\r\n' in b else '\n'; L=b.replace('\r\n','\n').rstrip('\n').split('\n'); have=set(L)
inc=re.compile(r'^\s*#include\s+"[^"]*src/compiled/[^"]*_[0-9a-f]{8}\.cpp"',re.M); lib=re.compile(r'^// (Library|Vendor-proof):|toolchain',re.M|re.I); new=[]
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=f[-12:-4]
    if a in have: continue
    t=open(f,encoding='utf-8',errors='replace').read()
    if inc.search(t) or lib.search(t): continue
    new.append((a,f.split('/')[-1]))
srt=sorted(have); at={}
for a,f in sorted(new):
    i=bisect.bisect(srt,a); at.setdefault(srt[i-1],[]).append(a); print(a,'behind',srt[i-1],f)
print('rows without a line',len(new))
if '--write' in sys.argv and new:
    out=[]
    for x in L: out.append(x); out+=at.get(x,[])
    open(P,'wb').write((nl.join(out)+nl).encode()); print('written',len(out))
