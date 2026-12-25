# handauto.py ROW...: tree $W (git HEAD against the working text): own function of each row, reloc by reloc; prints HAND lines old<TAB>new<TAB>target for every name that changed, and the self line. Object files in L/v12/ha
from lib import *
import struct
from neqx import read
HF={}
FL=dict(x.split('=',1) for x in sys.argv[1:] if '=' in x)
def own(p,o,fl,a,hint):
    r=cc(p,o,fl)
    if r[0]: return None
    S,Y=read(o); c=[y for y in Y if y[2]>0 and S[y[2]][0].startswith('.text') and y[3] in(2,3) and not y[0].startswith(('.text','$L'))]
    e=[y for y in c if y[0]==hint] or [y for y in c if y[0].startswith(hint)]
    if not e and '?A0x' in hint: h=re.sub(r'\?A0x[0-9a-f]+','?A',hint); e=[y for y in c if re.sub(r'\?A0x[0-9a-f]+','?A',y[0])==h]
    if not e: return None
    y=e[0]; return y[0],{k-y[1]:(n,ty) for k,n,ty in S[y[2]][2] if k>=y[1]}
SS={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); SS.setdefault(q[0],q[1])
os.makedirs(L+'/v12/ha',exist_ok=True); an=lambda s: re.sub(r'\?A0x[0-9a-f]+','?A',s)
for a in [x for x in sys.argv[1:] if '=' not in x]:
    p=src(a); t0=subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True,errors='replace').stdout; q=os.path.dirname(p)+'/_h_%s.cpp'%a; open(q,'w').write(t0); lf=lambda t: (re.search(r'^// Leaf:\s*(\S+)',t,re.M) or [0,''])[1]
    x=(SS.get(a) and own(q,L+'/v12/ha/%s.h.obj'%a,HF.get(a,flags(a)),a,SS[a])) or own(q,L+'/v12/ha/%s.h.obj'%a,HF.get(a,flags(a)),a,lf(t0)); os.remove(q); y=own(p,L+'/v12/ha/%s.n.obj'%a,FL.get(a,flags(a)),a,lf(open(p,errors='replace').read()))
    if not x or not y: print('#',a,'HEAD' if not x else 'NEW','not read'); continue
    print('\t'.join((a,x[0],y[0],a))); seen=set()
    for k in sorted(y[1]):
        n,ty=y[1][k]; m=x[1].get(k,('?none',0))[0]
        if an(m)==an(n) or n.startswith('$L') or (m,n) in seen: continue
        seen.add((m,n)); v=dw(int(a,16)+k); v=(v+int(a,16)+k+4)&0xffffffff if ty==20 else v; print('\t'.join((a,m,n,'%08x'%v)))
