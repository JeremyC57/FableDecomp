"""classify.py: per copy (function, home, holder) of COPIES.tsv part engine: verdict from the objects (EQ/BYTES/NAMES/ABSENT/...), flags, and where home and copy take the definition from (pp.py).
-> tmp/copies.tsv"""
from rig import *
import subprocess,collections,pickle
sys.path.insert(0,ME+'/tools')
import pp
@functools.lru_cache(400)
def fu(a):
    p=opath(a); return funcs(p) if os.path.exists(p) else None
@functools.lru_cache(300)
def de(a): return pp.get(a)
def undname(L):
    o=subprocess.run(['llvm-undname'],input='\n'.join(L)+'\n',capture_output=True,text=True).stdout.split('\n'); r={}
    q=[x for x in o if x!='']
    for k in range(0,len(q)-1,2): r[q[k]]=q[k+1]
    return r
def split(s):
    """class (without template args), member, nparams"""
    d=s
    m=re.match(r"^(?:\[thunk\]: )?(?:public: |protected: |private: )?(?:static |virtual )?(.*)$",d); d=m[1]
    # cut params: last top-level '('
    def strip_t(x):
        out='';dep=0;i=0
        while i<len(x):
            if x.startswith('operator<<',i) or x.startswith('operator>>',i): out+=x[i:i+10];i+=10;continue
            if x.startswith('operator<=',i) or x.startswith('operator>=',i) or x.startswith('operator->',i): out+=x[i:i+10];i+=10;continue
            if (x.startswith('operator<',i) or x.startswith('operator>',i)): out+=x[i:i+9];i+=9;continue
            if x[i]=='<':dep+=1
            elif x[i]=='>' : dep-=1
            elif dep==0: out+=x[i]
            i+=1
        return out
    t=strip_t(d)
    m=re.search(r"([\w:~`' ]*?(?:operator\s*(?:\(\)|\[\]|[^\w\s(]+|new|delete|[\w: *]+)|[\w~`' ]+))\s*\((.*)\)[^)]*$",t)
    return t
if __name__=='__main__':
    R=rows(); HM={l.split('\t')[0]:l.split('\t')[2] for l in open(ME+'/tmp/homes.tsv')}; U=undname([r[1] for r in R]); g=open(ME+'/tmp/copies.tsv','w'); K=collections.Counter()
    g.write('function\thome\tholder\tverdict\tnh\tnc\tsel\thflags\tcflags\n')
    for r in R:
        n,h=r[1],HM[r[1]] or r[2]; H=fu(h)
        for a in r[5].split()+([r[2]] if h!=r[2] else []):
            if a==h: continue
            c=fu(a)
            if a not in CAT: v='NOCAT'
            elif c is None: v='NOBUILD'
            elif n not in c: v='ABSENT'
            elif H is None or n not in H: v='HOME_ABSENT'
            else: v=verdict(c[n],H[n])
            K[v]+=1; ok=c and n in c; ho=H and n in H
            g.write('\t'.join(map(str,[n,h,a,v,H[n].n if ho else '',c[n].n if ok else '',c[n].sel if ok else '',CAT[h][1] if h in CAT else '',CAT[a][1] if a in CAT else '']))+'\n')
    print(K)
    open(ME+'/tmp/und.txt','w').write('\n'.join(k+'\t'+v for k,v in U.items()))
