"""leafneq.py KDIR [OBJDIR] : (env3, wt3 with the new pk_all.py) NEQ copies of the kit's trial objects whose home is known only by its Leaf line, new and at HEAD.
OBJDIR holds n/ADDR.obj and h/ADDR.obj, or (out/_work/obj) ADDR.new.obj and ADDR.head.obj. Reads only."""
import sys, os, glob, re
ROOT=os.environ['W']; sys.path[:0]=[ROOT+'/tools/decomp_pipeline', ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all']; sys.dont_write_bytecode=True
import pk_all as P
K=os.path.abspath(sys.argv[1]); O=os.path.abspath(sys.argv[2]) if len(sys.argv)>2 else K+'/l'; idx=dict(l.rstrip('\n').split('\t') for l in open(os.environ['PK_LEAF_INDEX'],encoding='utf-8'))
flat=not os.path.isdir(O+'/n'); rows=sorted({os.path.basename(f)[:8] for f in glob.glob(O+('/*.new.obj' if flat else '/n/*.obj'))}); T=P.tables(); n=neu=0
def leaf(p):
    m=re.search(r'^//\s*Leaf:\s*(\S+)',open(p,encoding='utf-8',errors='replace').read(),re.M); return m[1] if m else None
for a in rows:
    r={}
    for d in 'nh':
        o=f'{O}/{a}.{"new" if d=="n" else "head"}.obj' if flat else f'{O}/{d}/{a}.obj'
        if not os.path.exists(o): r[d]=None; continue
        hs=glob.glob(f'{ROOT}/rebuild/src/compiled/*/*/*_{a}.cpp'); s=(f'{K}/thin/{a}.cpp' if d=='n' and os.path.exists(f'{K}/thin/{a}.cpp') else hs[0])
        try: q=P.check(o,a,leaf=leaf(s),row_length=T[2].get(a),reach_vtables=True)
        except Exception as e: print(a,d,'error',e); r[d]=None; continue
        r[d]={l['symbol']:l for l in q['lines'] if l['status'].startswith('NEQ') and l['symbol'] in idx}
    n+=1
    for s,l in (r['n'] or {}).items():
        at='HEAD' if r['h'] and s in r['h'] else 'NEW'; neu+=at=='NEW'
        print(a,at,'used' if 'y' in (str(l['leafref'])+str(l['reach'])) else 'unused',l['kind'],l['size'],'home',idx[s],s)
    for s in (r['h'] or {}):
        if s not in (r['n'] or {}): print(a,'gone',idx[s],s)
print('leafneq',os.path.basename(K),n,'rows',neu,'new NEQ')
