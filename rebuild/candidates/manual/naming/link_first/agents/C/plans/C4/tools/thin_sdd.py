#!/usr/bin/env python3
"""thin_sdd.py [home ...] : for a row whose PDB name is ??_G<class>: find the emitting unit (a landed row whose object holds the ??_G copy that
equals retail, with the calls bound to retail's targets), and write the thin row and its test (tmp/thin/<home>.cpp). No argument: list the homes."""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
from coffu import *
R=tsv(T+'/tmp/decide.tsv'); E=entries(); ent=CP.catalog(W); cl=claims(); bp=bplan(); X=Exe()
TX={}      # units with a proven text of their own: that text is what will land
if os.path.exists(T+'/tmp/finals.json'): TX={a:(r['text'],1) for a,r in json.load(open(T+'/tmp/finals.json')).items() if r['verdict']=='PROVEN' and not r['gate']}
def homes(): return {r['home']:(r['N'],E[int(r['i'])]['callers'],r['P']) for r in R if r['dir']=='row' and r['N'].startswith('??_G') and r['P']!=r['N']}
def bound():
    """{address: name that stands} for homes in the list, else the landed self"""
    d={r['address']:r['symbol'] for r in tsv(W+'/rebuild/oracles/self_symbols.tsv') if r['symbol']}
    for r in R: d[r['home']]=r['N']
    return d
def order(n,callers):
    c=re.match(r'\?\?_G(\w+)@',n); w=c[1] if c else '~'
    def k(a):
        s=os.path.basename(ent[a]['Source']); return (bool(held(cl,a)) , 0 if s.startswith(w+'_'+w) or s.startswith(w+'_d') or 'dtor' in s.lower() else 1,a)
    return sorted(callers,key=k)
def find(h,maxtry=3):
    n,cs,P=H[h]; B=bound(); log=[]
    D=['%08x'%t for t in X.calls(int(h,16),40).values()]; D=[d for d in D if d in ent and d!='00bfe9bc' and d not in cs]   # the destructor's own row
    for a in (order(n,cs)[:1]+D[:1]+order(n,cs)[1:])[:maxtry]:
        if held(cl,a) or a in bp: log.append(a+': row of account B'); continue
        o=T+'/tmp/obj/%s.obj'%a; ed=TX.get(a); q=T+'/tmp/thinobj/%s'%os.path.basename(src(ent,a))
        if ed:
            os.makedirs(T+'/tmp/thinobj',exist_ok=True); o=T+'/tmp/thinobj/%s.obj'%a; q=T+'/final/src/'+os.path.basename(src(ent,a))
        if not os.path.exists(o) or ed:
            ok,m=cc(q if ed else src(ent,a),o,flags_of(ent[a]),toolset=ent[a].get('Compiler',''))
            if not ok: log.append(a+': does not compile'); continue
        f=funcs(o).get(n)
        if not f: log.append(a+': no copy'); continue
        d,tg=vs_retail(f,int(h,16),X)
        if d: log.append(a+': copy differs at '+d); continue
        bad=[]
        for s,t in tg.items():
            t0='%08x'%min(t)
            if len(t)>1 or (B.get(t0) and B[t0]!=s): bad.append('%s is %s=%s'%(s[:60],t0,B.get(t0,'?')[:60]))
        log.append(a+': EQUAL'+(' names: '+'; '.join(bad) if bad else ''))
        if not bad: return a,log
    return '',log
def thin(h,a,n,P):
    b=os.path.basename(src(ent,h)); u=ent[a]['Source'].replace('\\','/'); u=u[u.index('src/compiled/'):] if 'src/compiled/' in u else u
    return """// Retail: Fable.exe @ 0x%s
// Leaf: %s
// The compiler's scalar deleting destructor, emitted by the unit of 0x%s (its class with the virtual destructor); that unit's copy is this
// function byte for byte, relocations bound to retail's targets. The row was a stand-in named %s before.
#include "../%s"
"""%(h.upper(),n,a.upper(),P,u)
if __name__=='__main__':
    H=homes(); OUT=json.load(open(T+'/tmp/thin.json')) if os.path.exists(T+'/tmp/thin.json') else {}; import time; t0=time.time(); os.makedirs(T+'/tmp/thin',exist_ok=True)
    for h,(n,cs,P) in sorted(H.items()):
        if sys.argv[1:] and h not in sys.argv[1:] or h in OUT and not sys.argv[1:]: continue
        if time.time()-t0>70: break
        if held(cl,h) or h in bp: OUT[h]=['','row of account B']; continue
        a,log=find(h,5); OUT[h]=[a,'; '.join(log),n]
        if a: open(T+'/tmp/thin/'+os.path.basename(src(ent,h)),'w').write(thin(h,a,n,P))
    json.dump(OUT,open(T+'/tmp/thin.json','w'),indent=0)
    print(len(OUT),'of',len(H),'with a unit',sum(bool(v[0]) for v in OUT.values()))
    for h,v in OUT.items(): print(h,v[0] or '-',v[1][:260])
