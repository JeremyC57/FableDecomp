"""hg.py: hdr_gate.py's warnings of st that the lane tree's text lacks"""
import sys,os,glob
T='SCRATCH/lanes/CD2/tree';B=os.getcwd()+'/'
sys.path[:0]=[T+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',T+'/tools/decomp_pipeline'];os.chdir(T)
import hdr_gate as G
cat=G.catalog();n=0
for f in sorted(glob.glob(B+'src/*.cpp')):
    p=glob.glob('rebuild/src/compiled/00/*/*_'+os.path.basename(f))[0];new=open(f,errors='replace').read();old=open(p,errors='replace').read() if os.path.exists(p) else ''
    for w in sorted(set(G.warnings(new,p,G.module_of(p,cat)))-set(G.warnings(old,p,G.module_of(p,cat)))):n+=1;print(p[-12:-4],w)
print('gained',n)
