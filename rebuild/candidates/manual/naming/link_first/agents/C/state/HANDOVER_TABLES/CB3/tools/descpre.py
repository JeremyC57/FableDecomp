# descpre.py KIT...: before the build: lines of descriptive_names.tsv whose symbol the kit's own functions call or define under the new text (objects of vtpre in nv/vtp/KIT/n) but not at HEAD (…/h). The tracker then reads agree_descriptive where agree_std is predicted: candidates for DESCRIPTIVE.tsv (template members only)
import os,sys
L=os.environ['L'];sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator'];import decl_check as DC
D={}
for l in open(L+'/ht/rebuild/oracles/descriptive_names.tsv'):
    q=l.split('\t')
    if len(q)>2: D[q[1]]=(q[0],q[2])
def syms(p):
    try: sc,sy=DC.read(p)
    except Exception: return set()
    return {y['name'] for y in sy.values()}
for K in sys.argv[1:]:
    b=f'{L}/nv/vtp/{K}/'; seen={}
    if not os.path.isdir(b+'n'): print(K,'no objects'); continue
    have=open(f'{L}/in/{K}/DESCRIPTIVE.tsv').read() if os.path.exists(f'{L}/in/{K}/DESCRIPTIVE.tsv') else ''
    for f in sorted(os.listdir(b+'n')):
        if f.endswith('.obj'):
            for s in syms(b+'n/'+f)-syms(b+'h/'+f):
                if s in D: seen.setdefault(s,[]).append(f[:8])
    print(K,len(seen))
    for s,r in seen.items(): print('  ',D[s][0],'HAVE' if D[s][0] in have else 'NEW ',D[s][1],s[:110],r[:4])
