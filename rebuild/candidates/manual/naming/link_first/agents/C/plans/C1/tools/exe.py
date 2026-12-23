"""exe.py: every target copy of the finished objects against Fable.exe itself: bytes at the home address (address fields masked) and, per address field, the target
in the executable against the address of the name (oracles/reloc_bindings.tsv, this list). exe.py [N seed]: also print N random cases side by side. `mistakes`: 60 deliberate mistakes."""
import sys,random,glob; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import final
EX=[p for p in glob.glob(os.environ['S']+'/dl/**/Fable.exe',recursive=True)][0]; B=open(EX,'rb').read(); pe=struct.unpack_from('<I',B,60)[0]; so=pe+24+struct.unpack_from('<H',B,pe+20)[0]
SC=[struct.unpack_from('<IIII',B,so+40*i+8) for i in range(struct.unpack_from('<H',B,pe+6)[0])]
def at(a,n):
    r=a-0x400000
    for vs,va,rs,rp in SC:
        if va<=r<va+max(vs,rs): return B[rp+r-va:rp+r-va+n]
    return b''
from collections import defaultdict,Counter
AD=defaultdict(set)
for l in open(os.environ['FABLE_ROOT']+'/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if re.fullmatch('[0-9a-f]{8}',p[1]): AD[p[0]].add(int(p[1],16))
for t in final.T: AD[t[0]].add(int(t[1],16))
def check(f,h):
    e=bytearray(at(h,f.n)); bad=[]; unk=0
    for a,ty,n,ad in f.rel:
        v=struct.unpack_from('<I',e,a)[0]; e[a:a+4]=b'\0\0\0\0'
        va=(h+a+4+v)&0xffffffff if ty==20 else (v-ad)&0xffffffff
        if n not in AD: unk+=1
        elif va not in AD[n]: bad.append((n,hex(va),[hex(x) for x in AD[n]]))
    return ('CODE' if bytes(e)!=f.masked else 'NAME' if bad else 'OK'),unk,bad
def cases():
    P=final.plan(); R={l.split('\t')[0]:l.split('\t')[1] for l in open(ME+'/tmp/final.tsv')}
    for a in sorted(P):
        if R.get(a)!='PASS': continue
        v='t_SCRIPTDTOR' if set(P[a])=={'SCRIPTDTOR'} else 'final'; g=funcs(opath(a,v))
        for c in P[a]:
            for m in P[a][c]: yield a,m,int(final.HOME[m],16),g.get(m)
if __name__=='__main__':
    L=list(cases()); K=Counter(); U=0
    for a,m,h,f in L:
        if f is None: K['gone']+=1; continue
        r,u,b=check(f,h); K[r]+=1; U+=u>0
        if r!='OK': print(a,m,r,b[:2])
    print(len(L),dict(K),'with a name of unknown address',U)
    X=[x for x in L if x[3]]
    if sys.argv[1:2]==['mistakes']:
        random.seed(5); k=0
        for i in range(60):
            a,m,h,f=random.choice(X); g=F(); g.masked=f.masked; g.rel=list(f.rel); g.n=f.n
            if i%3==0: q=random.choice([j for j in range(f.n) if not any(r[0]<=j<r[0]+4 for r in f.rel)]); b=bytearray(g.masked); b[q]^=1<<random.randrange(8); g.masked=bytes(b)
            elif i%3==1: j=random.choice([j for j,r in enumerate(g.rel) if r[1]==20 and r[2] in AD]); r=g.rel[j]; g.rel[j]=(r[0],r[1],'??1CBaseObject@@MAE@XZ',r[3])
            else: h=random.choice([y[2] for y in X if y[2]!=h and y[1]!=m])
            k+=check(g,h)[0]!='OK'
        print('deliberate mistakes found',k,'of 60')
    elif len(sys.argv)>1:
        random.seed(int(sys.argv[2])); 
        for a,m,h,f in random.sample(X,int(sys.argv[1])):
            print('==',a,m,hex(h),check(f,h)[0]); print('  copy',f.masked.hex()); e=at(h,f.n); print('  exe ',e.hex()); print('  ',[(r[2][:60],hex((h+r[0]+4+struct.unpack_from('<I',e,r[0])[0])&0xffffffff) if r[1]==20 else hex(struct.unpack_from('<I',e,r[0])[0])) for r in f.rel])
