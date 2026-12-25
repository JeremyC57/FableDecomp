"""q.py KIT ROW...: compiles in/KIT/src/ROW.cpp, compares the own function with HEAD's object (r/K2/cmp/ROW.head.obj or fresh), prints the new own name, NEW copies, callee changes; warnings of hdr_gate"""
import re,sys,os,glob,subprocess,pickle
L=os.environ['L']; LT=os.environ['LT']; W=os.environ['HT']; os.chdir(W); K=sys.argv[1]; rows=sys.argv[2:]
sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/coordinator/kit',W+'/tools/decomp_pipeline']; sys.dont_write_bytecode=True
import decl_check as DC, hdr_gate as H
from objeq_rename import N
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
T=L+'/qk/'+K+'/c'; os.makedirs(T+'/engine',exist_ok=True)
import shutil
for f in glob.glob(T+'/engine/*'): os.remove(f)
for f in glob.glob(f'{L}/in/{K}/hdr/*.h'): shutil.copy(f,T+'/engine/')
shutil.rmtree(L+'/qk/'+K+'/src',ignore_errors=True)
for f in glob.glob(f'{L}/in/{K}/src/*.cpp'):      # units the kit changes, for thin rows on them
    for g in glob.glob(f'rebuild/src/compiled/*/*/*_{os.path.basename(f)}'): d=L+'/qk/'+K+g[len('rebuild'):]; os.makedirs(os.path.dirname(d),exist_ok=True); shutil.copy(f,d)
cat=H.catalog()
def secs(o):
    s,y=DC.read(o); return {(k[1],k[2] if isinstance(k[2],str) else str(k[2])):(s[i]['raw'],[(r[0],r[2],y[r[1]]['name']) for r in s[i]['rel']],s[i].get('sel')) for k,i in DC._key(s).items()}
import census_pairs as CP; ent=CP.catalog('.')
FE={}
if os.path.exists(f'{L}/in/{K}/CATALOG_EDITS.tsv'): FE={x[0]:('' if x[3]=='-' else x[3]) for x in (l.rstrip('\n').split('\t') for l in open(f'{L}/in/{K}/CATALOG_EDITS.tsv')) if len(x)>3 and x[1]=='CompilerFlags'}
def cc(s,o):
    a=os.path.basename(o)[:8]; fl=[f for f in (FE.get(a) if a in FE and o.endswith('.n.obj') else ent[a].get('CompilerFlags','')).split() if f not in('/O2','/Oy','/W3')]
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['timeout','60','python3','-I',LT+'/c32x/fx/cc.py',s,o]+fl,capture_output=True,text=True); return r.stdout+r.stderr
for r in rows:
    h=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; ho=f'{L}/q/{r}.h.obj' if os.path.exists(f'{L}/q/{r}.h.obj') else f'{T}/{r}.h.obj'
    if not os.path.exists(ho): cc(h,ho)
    n=f'{L}/in/{K}/src/{r}.cpp'; q=f'{T}/{r}.cpp'; open(q,'w').write(open(n).read()); no=f'{T}/{r}.n.obj'; out=cc(q,no)
    if not os.path.exists(no): print(r,'COMPILE FAIL',[l for l in out.split('\n') if 'error' in l][:4]); continue
    A,B=secs(ho),secs(no); old=P[r+'#self']; m=[v for k,v in A.items() if k[0].startswith('.text') and (N(k[1])==N(old) or k[1]==old)]
    if not m: print("   head names",[k[1][:200] for k in A if k[0].startswith(".text")])
    if not m: print(r,'no head self',old); continue
    m=m[0]; c=[(k,v) for k,v in B.items() if k[0].startswith('.text') and v[0]==m[0] and [x[:2] for x in v[1]]==[x[:2] for x in m[1]]]
    lf=re.findall(r'^// Leaf: (\S+)',open(n).read(),re.M); c.sort(key=lambda x: x[0][1] not in lf)   # several functions with the same bytes: the row's own first
    print(r,'SAME' if c else 'DIFF %d v %s'%(len(m[0]),[(k[1][:60],len(v[0])) for k,v in B.items() if k[0].startswith('.text')]),[k[1] for k,v in c])
    for k,v in B.items():
        if k[0].startswith('.text') and k not in {x[0] for x in c}: print('    copy',k[1][:140],len(v[0]),'sel',v[2],'' if k in A else 'NEW')
    if c:
        for x,y in zip(m[1],c[0][1][1]):
            if N(x[2])!=N(y[2]): print('    callee',x[2][:110],'->',y[2][:170])
    p=h; w=H.warnings(open(n).read(),p,H.module_of(p,cat))-H.warnings(open(h,errors='replace').read(),p,H.module_of(p,cat))
    if w: print('    GAINED',w)
