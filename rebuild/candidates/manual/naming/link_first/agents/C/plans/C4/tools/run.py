#!/usr/bin/env python3
"""run.py [SECONDS] [ROW...]: prove.py over the rows of tmp/plan.tsv that have a scripted edit and no result for their present text; stops after SECONDS.
Results: tmp/result.json {row: {verdict, note, sha, ...}}. One cl at a time."""
import sys,time,hashlib; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from prove import *
RP=T+'/tmp/result.json'
def newtext(a,plan):
    t=PL.text(ent,a); mv=[]
    for r in plan:
        RS.reset(); RS.MOVES+=mv
        try: t=RS.edit(t,r['X'],r['N'],r['side']=='self',PL.D,PL.isns)[0]; mv=list(RS.MOVES)
        except Exception: pass
    return hashlib.sha1((t+repr([(r['X'],r['N']) for r in plan])).encode('latin1','replace')).hexdigest()
if __name__=='__main__':
    lim=float(sys.argv[1]) if len(sys.argv)>1 else 50; cl=claims(); bp=bplan(); P={a:v for a,v in rows().items() if not held(cl,a) and a not in bp}; want=sys.argv[2:] or sorted(P); t0=time.time()
    R=json.load(open(RP)) if os.path.exists(RP) else {}
    R={a:r for a,r in R.items() if a in P}; n=0
    for a in want:
        if time.time()-t0>lim: break
        h=newtext(a,P[a])
        if a in R and R[a].get('sha')==h and not sys.argv[2:]: continue
        try: r=prove(a,P[a])
        except Exception as e: r=dict(row=a,verdict='tool error',note=repr(e))
        r['sha']=h; R[a]=r; n+=1; json.dump(R,open(RP,'w'),indent=0)
    json.dump(R,open(RP,'w'),indent=0)
    print('done now',n,'of',len(P),'have',len(R),C.Counter(r['verdict'] for r in R.values()))
