"""mkthin.py : the nine thin rows of C_CLEAN_1 from the landed comment heads, without the paragraphs about the text that goes away"""
import os,re; exec(open(os.environ['L']+'/kit_CLEAN/probe.py').read().split("for l in open(os.environ['KEEP']")[0]); import mkt
H=dict([(a,v[0]) for a,v in mkt.G.items()]+[('007dfaf0','007df610'),('007e24d0','007e2450'),('01229390','006b42f0')]); DROP=('Naming wave','Plan phase','Shape','TU','Scaffolding','Virtual functions','Header','Flags','Layout')
for a,h in H.items():
    P=[]
    for l in show(FS[a]).splitlines():
        if not l.startswith('//'): 
            if l.startswith('#pragma'): continue
            if P and not l.startswith('#pragma'): break
            continue
        if l.startswith('//   ') and P: P[-1].append(l)
        else: P.append([l])
    P=[p for p in P if not any(p[0][3:].startswith(d) for d in DROP)]
    for q in P: q[:]=[l for l in q if not (l.startswith('//   Scope 5') or l.startswith('//   (`if (!PassedFirstUpdate)'))]   # said about the old short owner
    what={'00':'the constructor','01':'CEnvironment::RenderUpdate'}[a[:2]]
    P.append(['// Option S thin row: VC7.1 writes the function in the object of %s 0x%s, included below; no code of its own.'%(what,h.upper())])
    o=K+'st/'+FS[a]; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write('\n'.join('\n'.join(p) for p in P)+'\n#include "../src/compiled/%s"\n'%FS[h][len('rebuild/src/compiled/'):]); print('####',a); print(open(o).read())
