"""try1.py KIT ROW... : r/KIT/e/ROW.cpp compiled in the HEAD tree wt_cb2_g; own function against r/KIT/cmp/ROW.head.obj; symbols new/gone/changed; header policy"""
import sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/'+os.environ.get('TT','wt_cb2_g'); K=sys.argv[1]; rows=sys.argv[2:]; R=f'{S}/lanes/CB2/r/{K}'
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
sys.path[:0]=[G+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',G+'/tools/decomp_pipeline']; import hdr_gate as H
P_,_=C.CP.pairs(G,os.environ['CENSUS_CACHE'],addrs=set(rows),ent=C.ent); lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G); cat=H.catalog()
_ce=f'{S}/lanes/CB2/extra/{K}/CATALOG_EDITS.tsv'; FE={q[0]:q[3].split() for q in (l.rstrip('\n').split('\t') for l in open(_ce)) if len(q)>3 and q[1]=='CompilerFlags'} if os.path.exists(_ce) else {}   # the kit's own changes of a row's flags
flags=lambda a: FE[a] if a in FE else C.fl(a)
def leaf(a):   # 2026-12-30, C_WCURE_13 01215d7a 01216410: an unwind row without a self line at HEAD ended the run with an error, and the rows after it were never tried. Its object is the parent's; HEAD's text names the parent in its Leaf line
    import re; m=re.search(r'(?m)^// Leaf:\s*(\?\S+)',open(G+'/rebuild/src/compiled/'+C.ent[a]['Source'],errors='replace').read()); return m[1] if m and 'global_Unwind' in C.ent[a]['Source'] else None
for a in rows:
    src='rebuild/src/compiled/'+C.ent[a]['Source']; e=f'{R}/e/{a}.cpp'; ob=f'{R}/e/{a}.obj'; h=C.cc(a,'head')
    if os.path.exists(ob): os.remove(ob)
    if not os.path.exists(e): print(a,'COMPILE error: no source',e); continue   # cl under Wine waits for the time limit on a missing file (main, 2026-12-28)
    r=subprocess.run(['python3','-I',C.CC,e,ob]+flags(a)+os.environ.get('XF','').split(),capture_output=True,text=True,cwd=G,env=env,timeout=200)
    if not os.path.exists(ob): print(a,'COMPILE',(' | '.join(x[-190:] for x in (r.stdout+r.stderr).split('\n') if 'error' in x)[:900]) or (r.stdout+r.stderr)[-900:]); continue
    X,Q=C.sect(h),C.sect(ob); old=P_.get(a+'#self') or leaf(a); o=[v for k,v in X.items() if k[1].startswith('.text') and lead(k)==C.N(old)][0]
    m=lambda v:(v[0],v[3],[q[0] for q in v[4]]); s,y=C.DC.read(ob); raw={C.N(q['name']):q['name'] for q in y if isinstance(q,dict)}
    c=[raw.get(lead(k),lead(k)) for k,v in Q.items() if k[1].startswith('.text') and m(v)==m(o)]
    print(a,'EQUAL '+' | '.join(c) if c else 'DIFF own size %d; text symbols: %s'%(o[0],[(lead(k)[:70],v[0]) for k,v in Q.items() if k[1].startswith('.text')]))
    for k,v in Q.items():
        if k not in X and k[1]!='.debug$S' and raw.get(lead(k),lead(k)) not in c: print('    NEW',k[1],str(lead(k))[:170],v[0],'sel',v[2])
        if k in X and k[1].startswith('.text') and X[k]!=v and lead(k)!=C.N(old): print('    CHG',lead(k)[:150])
    for l in sorted({q[2] for v in [v for k,v in Q.items() if k[1].startswith('.text') and m(v)==m(o)] for q in v[4]}): print('    ref',l[:170])
    g=H.warnings(open(e,errors='replace').read(),src,H.module_of(src,cat))-H.warnings(open(G+'/'+src,errors='replace').read(),src,H.module_of(src,cat))
    if g: print('    POLICY',sorted(g))
