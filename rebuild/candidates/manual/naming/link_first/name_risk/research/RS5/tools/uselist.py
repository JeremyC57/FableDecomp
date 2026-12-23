"""uses.py: every other spelling at an address that gets a new name -> USES.tsv; and the check that no new name stands at two addresses"""
import sys; sys.argv=sys.argv[:1]
from db import *
import pickle,copies
E,fb,CD,SC,VS,RN=pickle.load(open(ME+'/work/edits.pkl','rb'))
norm=lambda n: bl(n)
def conflicts(RN):
    r=[]; by=collections.defaultdict(list)
    for a,n in RN.items():
        if n.startswith('_$E') or n=='@ilog@4': continue
        by[norm(n)].append(a)
    for n,l in by.items():
        old=[x for x in rowsof.get(n,[]) if x not in RN or norm(RN[x])==n]
        s=sorted(set(l)|set(old))
        if len(s)>1: r.append((n,s))
    return r
def objs(r):
    for t in('dtor','lists','visit','shared','simple','iptr'):
        p=ME+'/work/cc/%s/%s.obj'%(t,r)
        if os.path.exists(p):
            try: yield L.Obj(open(p,'rb').read())
            except Exception: pass
if __name__=='__main__':
    c=conflicts(RN); print('new names at two addresses:',len(c)); [print('  ',*x) for x in c[:40]]
    # deliberate mistake
    bad=dict(RN); k=list(bad)[:2]; bad[k[0]]=bad[k[1]]; assert len(conflicts(bad))>len(c); print('mistake found: ok')
    U=[]; cen=[l.split('\t') for l in open(ME+'/work/CENSUS.tsv').read().split('\n') if l]
    pc={}
    for q in cen:
        n,o,ins,kind,t,use=q[:6]
        if t not in RN or o==t or norm(n)==norm(RN[t]): continue
        U.append((t,RN[t],n,o,use,ins))
    S_=sorted({(t,nn,n,o,use) for t,nn,n,o,use,_ in U}); out=[]
    for t,nn,n,o,use in S_:
        if o not in pc: pc[o]=[{s[0] for s in ob.syms.values()} for ob in objs(o)]
        cov=any(n not in s for s in pc[o])
        out.append((t,nn,n,o,os.path.relpath(src[o],W) if o in src else o,{'U':'call or use','pick':'pick-any copy in the row (class model must take the name)','static':'static copy'}.get(use,use),who(o),'yes' if cov else 'no'))
    open(ME+'/USES.tsv','w').write('retail_address\tnew_name\tspelling_now\tusing_row\tfile\tkind\tclaim\talready_in_a_patch\n'+''.join('\t'.join(r)+'\n' for r in out))
    print(len(out),collections.Counter((r[5][:8],r[7]) for r in out),len({r[3] for r in out}))
