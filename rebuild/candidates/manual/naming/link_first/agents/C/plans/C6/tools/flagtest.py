"""flagtest.py: a copy differs only through optimisation settings when the HOME's own source, compiled with the holder's settings at the
definition (catalog flags + pragma in force there), gives the copy byte for byte with the same names. -> tmp/flagtest.tsv"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
import collections
L=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/cause.tsv')][1:]
def strip_opt(t): return re.sub(r'^[ \t]*#[ \t]*pragma[ \t]+optimize[^\n]*','',t,flags=re.M)
need=collections.defaultdict(list)
for r in L:
    k,n,h,a,v,nh,nc,ho,co,hd,cd,hf,cf=r
    if v!='BYTES': continue
    f=tuple(x for x in flags(a) if x not in('/Os','/Ot','/O1','/Oy-'))
    need[h,f,co].append(r)
print(len(need)); T=open(ME+'/tmp/flagtest.tsv','w'); N=0;t0=time=__import__('time').time()
cache={}
for (h,f,co),R in sorted(need.items()):
    v='ft_'+hashlib.md5(repr((f,co)).encode()).hexdigest()[:8]; o=opath(h,v)
    if not os.path.exists(o):
        src=strip_opt(source(h)); pr=''
        if co[0]=='s': pr+='#pragma optimize("s",on)\n'
        if co[0]=='d': pr+='#pragma optimize("",off)\n'
        if co[1]=='-': pr+='#pragma optimize("y",off)\n'
        x=list(f); old=CAT[h][1]; CAT[h][1]=' '.join(['/O2','/Oy','/W3']+x)
        # shared headers may reset the pragma: overlay not needed for the test
        try: e=build(h,v,src=pr+src)
        finally: CAT[h][1]=old
        try: os.unlink(o[:-3]+'cpp')
        except OSError: pass
    F=funcs(o) if os.path.exists(o) else {}
    for r in R:
        n,a=r[1],r[3]; c=funcs(opath(a))[n]
        ok=n in F and F[n].masked==c.masked; nm=ok and F[n].rel==c.rel
        N+=ok; T.write('\t'.join([n,h,a,'FLAGS' if nm else 'FLAGS_NAMES' if ok else 'no' if n in F else 'absent'])+'\n')
print(N,'copies reproduced by the home source under the holder settings',time and round(__import__('time').time()-t0))
