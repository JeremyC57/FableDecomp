import importlib.util,sys,glob,os,collections
S=os.environ['S']; K=S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; sys.path.insert(0,K)
def load(n,p):
    s=importlib.util.spec_from_file_location(n,p); m=importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
H=load('lh',K+'/kit/lmap.py'); D=load('ld',S+'/keep/ED7/lmap_draft/lmap.py'); c=collections.Counter()
def run(m,*a):
    try: return m.lmap(*a)
    except Exception as e: return 'ERR '+repr(e)
for h in sorted(glob.glob(S+'/codex_review/kits/*/_work/obj/*.head.obj')):
    n=h.replace('.head.','.new.'); mp=h.replace('.head.obj','.map')
    if not os.path.exists(n): continue
    c['pairs']+=1
    for t in (False,True):
        for f in ([None,mp] if os.path.exists(mp) else [None]):
            a,b=run(H,h,n,f,t),run(D,h,n,f,t); c['runs']+=1; c['lines']+=len(a) if isinstance(a,list) else 0
            if a!=b:
                c['differ']+=1; print(h.split('/kits/')[1],'tables' if t else '','map' if f else '', 'gone',[x for x in a if x not in b][:5],'new',[x for x in b if x not in a][:5])
            elif isinstance(a,str): c['error both']+=1
print(dict(c))
