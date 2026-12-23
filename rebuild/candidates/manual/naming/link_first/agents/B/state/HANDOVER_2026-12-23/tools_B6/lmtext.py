"""lmtext.py KDIR : README text of the rows that keep local classes with a shared header (hdr_gate warnings of the kit's texts); same / fewer than at HEAD"""
import sys,os,glob,subprocess
K=os.path.abspath(sys.argv[1]); R='LANEROOT/p9_b6/wt3'; os.chdir(R)
sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import hdr_gate as HG
cat=HG.catalog(); G={}; F=set()
for f in sorted(os.listdir(K+'/thin')):
    a=f[:8]; h=glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]; m=HG.module_of(h,cat)
    n=HG.warnings(open(K+'/thin/'+f,errors='replace').read(),h,m)
    if not n: continue
    b=HG.warnings(subprocess.run(['git','show','HEAD:'+h],capture_output=True).stdout.decode('utf-8','replace'),h,m)
    if n-b: print('GAINED',a,n-b)
    if b-n: F.add(a)
    G.setdefault(', '.join(sorted(str(x).split()[1] for x in n)),[]).append(a)
u=lambda a:'0x'+a.upper()
print('; '.join(', '.join(u(a) for a in v)+' ('+k+')' for k,v in sorted(G.items(),key=lambda x:x[1]))+'.'); print('fewer than at HEAD:',', '.join(map(u,sorted(F))))
