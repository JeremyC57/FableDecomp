#!/usr/bin/env python3
"""plan.py: runs respell.edit over every entry (no compile) and writes tmp/plan.tsv: which entries get a scripted edit, which need a hand and why"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C3/tools/c4')
from data import *
import respell as RS
DEM=json.load(open(T+'/tmp/dem.json'))
def D(s): return DEM.get(s)
_ns=None
def isns(p):
    """True when p is a namespace: it stands as a scope in PDB names and no PDB type or header class has its name"""
    global _ns
    if _ns is None:
        _ns=set()
        for f in('ghidra_out/struct_layouts_egor.tsv',):
            for l in open(W+'/'+f,errors='replace'): _ns.add(l.split('\t')[0].split('::')[-1])
    return p=='std' or bool(re.match(r'N[A-Z0-9]\w+$',p)) or p in('QuadricOptimiserInternals',) or (p not in _ns and not re.match(r'[CSE][A-Z0-9]',p))
def todo():
    """[(entry index, row, X, N, self)]: a use is changed in each caller, a row's own name in the row"""
    E=entries(); r=[]
    for q in tsv(T+'/tmp/decide.tsv'):
        e=E[int(q['i'])]
        if q['dir']=='use': r+=[(int(q['i']),a,q['X'],q['N'],False) for a in e['callers']]
        else: r.append((int(q['i']),q['home'],q['P'],q['N'],True))
    return r
def text(ent,a): return open(src(ent,a),encoding='latin1',newline='').read().replace('\r\n','\n')
if __name__=='__main__':
    ent=CP.catalog(W); cl=claims(); out=[]; k=C.Counter(); TT={}
    for i,a,X,N,s in todo():
        t=TT.setdefault(a,text(ent,a))
        try: _,ops=RS.edit(t,X,N,s,D,isns); st,why='auto',' | '.join(ops)
        except RS.Hand as e: st,why='hand',str(e)
        except Exception as e: st,why='hand','tool error: %r'%e
        out.append((str(i),a,'self' if s else 'use',held(cl,a),st,why.replace('\n',' '),X,N)); k[('self' if s else 'use',st)]+=1
    open(T+'/tmp/plan.tsv','w').write('i\trow\tside\theld\tstate\twhy\tX\tN\n'+''.join('\t'.join(r)+'\n' for r in out))
    print(k); h=C.Counter(re.sub(r'[\w:~<>*, ]*_00[0-9a-f]{6}\w*|\b[CS][A-Z]\w+|\b\d+\b|<.*','#',r[5])[:90] for r in out if r[4]=='hand')
    for x,v in h.most_common(45): print(v,x)
