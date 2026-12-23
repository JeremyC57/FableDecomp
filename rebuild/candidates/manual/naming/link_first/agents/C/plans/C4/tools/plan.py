#!/usr/bin/env python3
"""plan.py: runs respell.edit over every entry (no compile) and writes tmp/plan.tsv: which entries get a scripted edit, which need a hand and why"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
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
    E=entries(); r=[]; seen=set()
    for q in tsv(T+'/tmp/decide.tsv'):
        e=E[int(q['i'])]
        if q['dir']=='use': r+=[(int(q['i']),a,q['X'],q['N'],False) for a in e['callers']]
        elif q['dir']=='both':
            r+=[(int(q['i']),a,q['X'],q['N'],False) for a in e['callers']]
            if q['home'] not in seen and q['P']!=q['N']: seen.add(q['home']); r.append((int(q['i']),q['home'],q['P'],q['N'],True))
        else: r.append((int(q['i']),q['home'],q['P'],q['N'],True)); seen.add(q['home'])
    H0={}
    for q in tsv(T+'/tmp/decide.tsv'): H0.setdefault(q['home'],int(q['i']))
    if os.path.exists(T+'/tmp/pusers.tsv'):
        for q in tsv(T+'/tmp/pusers.tsv'):
            if q['row'][0]!='?' and q['home'] in seen: r.append((H0[q['home']],q['row'],q['P'],q['N'],'follow'))
    return r
def text(ent,a): return open(src(ent,a),encoding='latin1',newline='').read().replace('\r\n','\n')
if __name__=='__main__':
    ent=CP.catalog(W); cl=claims(); out=[]; k=C.Counter(); TT={}; BY=C.defaultdict(list)
    for z in todo(): BY[z[1]].append(z)
    EE=entries(); OP={l.split('\t')[0] for l in open(T+'/tools/open_entries.tsv')}
    for i,a,X,N,s in [z for a in BY for z in sorted(BY[a],key=lambda z:z[4] is not True)]:
        if a not in TT: TT[a]=[text(ent,a),[]]
        t=TT[a][0]; RS.reset(); RS.MOVES+=TT[a][1]
        if EE[i]['home'] in OP: out.append((str(i),a,'use',held(cl,a),'hand','open entry, see OPEN.tsv',X,N)); continue
        try: t,ops=RS.edit(t,X,N,s is True,D,isns); st,why='auto',' | '.join(ops) or 'done by the edits before it'; TT[a]=[t,list(RS.MOVES)]
        except RS.Hand as e: st,why='hand',str(e)
        except Exception as e: st,why='hand','tool error: %r'%e
        out.append((str(i),a,'follow' if s=='follow' else 'self' if s else 'use',held(cl,a),st,why.replace('\n',' '),X,N)); k[('follow' if s=='follow' else 'self' if s else 'use',st)]+=1
    open(T+'/tmp/plan.tsv','w').write('i\trow\tside\theld\tstate\twhy\tX\tN\n'+''.join('\t'.join(r)+'\n' for r in out))
    print(k); h=C.Counter(re.sub(r'[\w:~<>*, ]*_00[0-9a-f]{6}\w*|\b[CS][A-Z]\w+|\b\d+\b|<.*','#',r[5])[:90] for r in out if r[4]=='hand')
    for x,v in h.most_common(45): print(v,x)
