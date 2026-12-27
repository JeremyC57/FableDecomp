"""misshdr.py KIT: headers that the kit's files include (through R1's headers too) and that the kt tree does not have; which rows need each; also R1 headers that differ from HEAD's."""
import os,re,sys,glob
L=os.environ['L'];S=os.environ['S'];K=sys.argv[1];T=L+'/v12/kt/%s/rebuild'%K;R=S+'/r2/R1/tree/rebuild/include'
own=open(L+'/v12/%s_own.lst'%K).read().split() if os.path.exists(L+'/v12/%s_own.lst'%K) else open(L+'/v12/%s.lst'%K).read().split()
src={a:glob.glob(T+'/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0] for a in own}
inc=lambda p:re.findall(r'^\s*#include "([^"]+)"',open(p,errors='replace').read(),re.M)
need={}
def walk(h,a,seen):
    if h in seen: return
    seen.add(h); p=T+'/include/'+h
    if not os.path.exists(p):
        need.setdefault(h,set()).add(a); p=R+'/'+h
    if os.path.exists(p):
        for x in inc(p): walk(x,a,seen)
for a,p in src.items():
    seen=set()
    for h in inc(p):
        if h.startswith('..'):
            for x in inc(T+'/include/'+h) if os.path.exists(T+'/include/'+h) else []: walk(x,a,seen)
        else: walk(h,a,seen)
for h,s in sorted(need.items()): print(h,'R1' if os.path.exists(R+'/'+h) else 'NOWHERE',len(s),' '.join(sorted(s))[:200])
