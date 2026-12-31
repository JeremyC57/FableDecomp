"""sample.py ROWS.txt STAGE OUTDIR : each row of STAGE compiled by itself with cc.py (the compiler call the gate grades with) into OUTDIR/obj, its text into OUTDIR/src, NAMES.tsv (address TAB name) from ADDR.tsv; time per row in OUTDIR/time.tsv."""
import glob,sys,time,subprocess,shutil
from base import *
import prove
rows=open(sys.argv[1]).read().split(); st=os.path.abspath(sys.argv[2]); out=os.path.abspath(sys.argv[3])+'/'
for d in('src','obj'): os.makedirs(out+d,exist_ok=True)
names=[l.split('\t')[:3] for l in open(HERE+'ADDR.tsv').read().split('\n')[1:] if l]
open(out+'NAMES.tsv','w').write(''.join('%s\t%s\n'%(a,n) for a,k,n in names if re.fullmatch('[0-9a-f]{8}',a) and k not in 'TL' and not n.startswith('(')))
F=open(out+'time.tsv','a')
for a in rows:
    p=glob.glob(st+'/rebuild/src/compiled/*/*/*_%s.cpp'%a) if '*' not in st else []
    if not p: print('no text',a); continue
    shutil.copy(p[0],out+'src/%s.cpp'%a); t=time.time()
    os.environ['C32X_TOOLSET']=prove.ent[a].get('Compiler','') if a in prove.ent else ''
    r=subprocess.run(['nice','-n','19','timeout','100','python3','-I',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p[0],out+'obj/%s.obj'%a]+list(prove.flags(a)),cwd=W[:-1],capture_output=True,text=True,env=dict(os.environ,FABLE_HDR_OVERLAY=st+'/rebuild/include',FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]))
    F.write('%s\t%d\t%.1f\n'%(a,r.returncode,time.time()-t)); F.flush()
    if r.returncode: print(a,r.returncode,(r.stdout+r.stderr)[-300:])
