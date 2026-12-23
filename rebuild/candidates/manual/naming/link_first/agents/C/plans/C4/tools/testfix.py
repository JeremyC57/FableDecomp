#!/usr/bin/env python3
"""testfix.py SECONDS: the row's test links against the row's object, so a respelt callee needs its stand-in definition in the test respelt too. For each row of finals.json: compile
the landed test; when the new row object asks for a name that nobody defines (or the test asks for a name the new row object lost), run the same edits over the test text and compare
again. Symbols only: nothing is linked or run. -> tmp/tests.json, final/tests/*.cpp"""
import sys,time; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from prove import *
import finals as FI
TD=T+'/final/tests'; TO=T+'/tmp/testobj'
def syms(p):
    F,sy=coff(p); d=set();u=set()
    for s in sy.values():
        if s['cls']==2: (d if s['sec']>0 or s['sec']==0 and s['val'] else u).add(s['name'])
    return d,u-d
def gap(o,t):
    d,u=syms(o); d2,u2=syms(t); return (u|u2)-(d|d2)
def cct(p,o,a): return cc(p,o,flags_of(ent[a]),toolset=ent[a].get('Compiler',''))
def fix(a,q):
    kv=ent[a]; tp=W+'/rebuild/tests/'+kv['TestSource']; bn=os.path.basename(tp); o0=TO+'/%s_head.obj'%a; h0=T+'/tmp/obj/%s.obj'%a; h1=T+'/final/src/%s.obj'%a
    if not os.path.exists(o0):
        ok,m=cct(tp,o0,a)
        if not ok: return dict(state='open',note='landed test does not compile in this setup: '+m[-160:])
    g0=gap(h0,o0); g1=gap(h1,o0)-g0
    if not g1: return dict(state='unchanged',note='')
    P=[p for p in FI.PLN[a] if p['i'] in q['done']]; t0=open(tp,encoding='latin1').read().replace('\r\n','\n'); nm=q.get('names',{}); L=[(p['X'],p['N']) for p in P]; L+=[z for z in nm.items() if z not in L]
    t=t0; mv=[];miss=[]
    for X,N in L:
        if N not in g1 and X not in g1: continue
        er=''
        for sf in(True,False):
            RS.reset(); RS.MOVES+=mv
            try: t2,_=RS.edit(t,X,N,sf,PL.D,PL.isns)
            except Exception as e: er=er or str(e); continue
            if t2!=t: t=t2; mv=list(RS.MOVES); break
        else: miss.append('%s: %s'%(X[:60],er[:80]))
    if t==t0: return dict(state='hand',note='needs %s; %s'%('; '.join(sorted(g1))[:200],'; '.join(miss)[:160]),need=sorted(g1))
    try: t=RS.tidy(t0,t)
    except RS.Hand as e: return dict(state='hand',note=str(e),need=sorted(g1))
    p=TD+'/'+bn; open(p,'w',encoding='latin1').write(t); o1=TO+'/%s_new.obj'%a; ok,m=cct(p,o1,a)
    if not ok: os.remove(p); return dict(state='hand',note='compile '+re.sub(r'Z:\S*\\','',' '.join(l for l in m.splitlines() if 'error' in l))[:200],need=sorted(g1))
    g2=gap(h1,o1)-g0
    if g2: os.remove(p); return dict(state='hand',note='still asks for '+'; '.join(sorted(g2))[:200],need=sorted(g1))
    return dict(state='edited',text=t)
if __name__=='__main__':
    os.makedirs(TD,exist_ok=True); os.makedirs(TO,exist_ok=True); FI.load(); FR=json.load(open(T+'/tmp/finals.json')); p=T+'/tmp/tests.json'; R=json.load(open(p)) if os.path.exists(p) else {}; t0=time.time(); lim=float(sys.argv[1])
    for a,q in sorted(FR.items()):
        if a in sys.argv[2:]: R.pop(a,None)
        if a in R and R[a].get('sha')==q['sha'] or q['verdict']!='PROVEN': continue
        if time.time()-t0>lim: break
        try: r=fix(a,q)
        except Exception as e: r=dict(state='hand',note=repr(e)[:200])
        r['sha']=q['sha']; R[a]=r; json.dump(R,open(p,'w'),indent=0)
    print(len(R),C.Counter(r['state'] for r in R.values()))
