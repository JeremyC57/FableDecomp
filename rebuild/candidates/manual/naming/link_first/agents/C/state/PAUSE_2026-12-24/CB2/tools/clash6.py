"""clash6.py CMPDIR ROWFILE RENFILE : gate step 6b ahead: every new pick-any (or strong) code copy in <row>.new.obj whose home row (landed self, or a name the kit gives) defines the symbol
strongly (NODUPLICATES), rows of one unit (thin rows, EH includes) not compared. Homes outside the kit are compiled at HEAD, homes of the kit are read from CMPDIR. Last line: clashes N"""
import sys,os,re,glob
D,rf,nf=sys.argv[1:4]; rows=open(rf).read().split(); ren=dict(l.split('=',1) for l in open(nf).read().split() if '=' in l)
HD=os.environ['L']+'/homes'; os.makedirs(HD,exist_ok=True); sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
from concurrent.futures import ThreadPoolExecutor
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent); home={}
for k,v in P_.items():
    if k.endswith('#self') and v and k[:8] not in ren: home.setdefault(C.N(v),set()).add(k[:8])
for a,n in ren.items(): home.setdefault(C.N(n),set()).add(a)
src={v['Source']:a for a,v in C.ent.items()}
def unit(a,new):
    for _ in range(4):
        p='rebuild/src/compiled/'+C.ent[a]['Source']
        if new: t=open(p,errors='replace').read()
        else: t=C.subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True,errors='replace').stdout
        c=[l for l in t.split('\n') if l.strip() and not l.strip().startswith('//')]
        m=len(c)==1 and re.match(r'\s*#\s*include\s*"\.\./src/compiled/([^"]+)"',c[0])
        if not m or m[1] not in src: return a
        a=src[m[1]]
    return a
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
def T(o): return {lead(k):v for k,v in o.items() if k[1].startswith('.text')}
R=set(rows); new={a:T(C.sect('%s/%s.new.obj'%(D,a))) for a in rows}; hd={}
for a in rows:
    try: hd[a]=T(C.sect('%s/%s.head.obj'%(D,a)))
    except FileNotFoundError: hd[a]={}
U={a:unit(a,1) for a in rows}; Q={}; _uh={}
def UH(u):      # a thin row takes over what its parent's HEAD object had already
    if u in hd: return hd[u]
    if u not in _uh:
        o=C.O; C.O=HD
        try: _uh[u]=T(C.sect(C.cc(u,'head')))
        except Exception as e: _uh[u]={}
        C.O=o
    return _uh[u]
for a in rows:
    for s,v in new[a].items():
        if s in hd[a]: continue      # (evening) the parent's HEAD copy does not excuse a thin row: the gate counts it as new
        for h in home.get(s,()):
            if h==a or (U[h] if h in U else unit(h,1))==U[a]: continue
            Q.setdefault((h,s),[]).append(a)
need=sorted({h for h,s in Q if h not in R}); O0=C.O; C.O=HD
def hc(h):
    try: p=C.cc(h,'head'); return h,T(C.sect(p)) if p else None
    except Exception as e: return h,None
with ThreadPoolExecutor(2) as ex: HO=dict(ex.map(hc,need))
n=0
for (h,s),A in sorted(Q.items()):
    o=new[h] if h in R else HO.get(h)
    if o is None: print('NOT READ home',h,s[:100]); continue
    v=o.get(s)
    if v is None: continue                       # the home defines no such symbol
    if v[2] in (1,0,None): n+=1; print('CLASH home',h,'(kit)' if h in R else '','sel',v[2],s[:140],'<-',' '.join(A))
print('clashes',n,'homes compiled',len(need))
