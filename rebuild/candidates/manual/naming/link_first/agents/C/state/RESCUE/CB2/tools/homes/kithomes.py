"""kithomes.py KIT : CB1's homes.py (HANDOVER_TO_B2/homes) for r/KIT/cc/new against r/KIT/cc/head (the objects of copychk.sh). Homes by ANY record of origin/FullDecomp-C: first Leaf line of each landed
source, link_order_first, self_symbols, reloc_bindings; the kit's own rows by their new Leaf. A copy that differs from every home is a STOP unless HEAD's object of the row has the same one or r/KIT/PKD.tsv names it."""
import os,re,sys,glob,json,subprocess
L=os.environ['L']; S=os.environ['S']; sys.dont_write_bytecode=True; sys.path.insert(0,L+'/tools/homes')
from lib import *
from neqx import read
import cmpx
G=S+'/wt_coord'; c=subprocess.run(['git','-C',G,'rev-parse','origin/FullDecomp-C'],capture_output=True,text=True).stdout.strip(); sh=lambda *q:subprocess.run(['git','-C',G]+list(q),capture_output=True).stdout.decode('latin-1')
P=L+'/tmp/leafidx_%s.json'%c[:10]
if not os.path.exists(P):
    [os.remove(f) for f in glob.glob(L+'/tmp/leafidx_*.json')]; I={}; seen=set()
    for l in sh('grep','-E','^// Leaf: *[^ ]',c,'--','rebuild/src/compiled').split('\n'):
        m=re.match(r'[^:]+:\S*?_([0-9a-f]{8})\.cpp:// Leaf: *(\S+)',l)
        if m and m[1] not in seen: seen.add(m[1]); I.setdefault(m[2],[]).append(m[1])
    for f,k,v in (('link_order_first',2,0),('self_symbols',1,0)):
        for l in sh('show',c+':rebuild/oracles/%s.tsv'%f).split('\n'):
            q=l.rstrip('\r').split('\t')
            if len(q)>k and re.fullmatch('[0-9a-f]{8}',q[v]) and q[v] not in I.setdefault(q[k],[]): I[q[k]].append(q[v])
    json.dump(I,open(P,'w')); print('index: %d sources with a Leaf line, %d names'%(len(seen),len(I)))
I=json.load(open(P)); K=sys.argv[1]; D=L+'/r/%s/'%K; rows=open(D+'in.txt').read().split(); t,_=bind(); g=lambda n:n.replace('??_E','??_G',1)
own={}
for a in rows:
    m=re.search(r'^// Leaf: *(\S+)',open(D+'e/%s.cpp'%a,encoding='latin-1').read(),re.M)
    if m: own[a]=m[1]
for n in list(I): I[n]=[x for x in I[n] if x not in own or own[x]==n]
for a,n in own.items(): a in I.setdefault(n,[]) or I[n].append(a)
def diffs(p):
    Z,Y=read(p); out={}; ref={x for s in Z.values() if not s[0].startswith('.debug') for _,x,_ in s[2]}; k=0
    for y in Y:
        if y[2]<=0 or y[3] not in(2,3) or not Z[y[2]][0].startswith('.text') or y[0].startswith(('.text','$')) or '?A0x' in y[0]: continue
        h=set(I.get(y[0],[]))|set(I.get(g(y[0]),[]))|{x for x in (t.get(y[0]) or ()) if x not in own or own[x]==y[0]}
        r=[(x,cmpx.cmpr(x,p,y[0])) for x in sorted(h)]; k+=bool(r)
        if r and not any(q[1][0]=='EQUAL' for q in r): out[y[0]]=(r[:3],'used' if y[0] in ref else 'unused')
    return out,k
ok={(q[0],q[1]) for q in (l.rstrip('\n').split('\t') for l in open(D+'PKD.tsv')) if len(q)>1} if os.path.exists(D+'PKD.tsv') else set(); stop=n=tot=0
for a in rows:
    p=D+'cc/new/%s.obj'%a; o=D+'cc/head/%s.obj'%a
    if not os.path.exists(p): stop+=1; print('STOP',a,'no object'); continue
    N,k=diffs(p); tot+=k; O=diffs(o)[0] if N and os.path.exists(o) else {}
    for s,(r,u) in N.items():
        n+=1; w='at HEAD too' if s in O and O[s][0]==r else 'in PKD.tsv' if (a,s) in ok else ''; stop+=not w
        print('known' if w else 'STOP',a,s[:140],r,u,w)
print('KITHOMES %s %d objects, %d copies with a home, %d differ from every home, %d to cure'%(K,len(rows),tot,n,stop)); sys.exit(stop>0)
