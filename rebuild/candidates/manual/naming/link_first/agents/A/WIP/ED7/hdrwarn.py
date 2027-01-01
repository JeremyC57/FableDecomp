"""hdrwarn.py KITDIR : shared-header warnings of every staged source and test, and the HDR_AS_HEAD rows that need their line"""
import sys,os,glob
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); K=sys.argv[1]; sys.argv=['x']
import hdr_gate as G
hah=set(open(K+'/HDR_AS_HEAD.txt').read().split()); need=set()
for f in sorted(glob.glob(K+'/stage/rebuild/src/compiled/*/*/*.cpp')+glob.glob(K+'/stage/rebuild/tests/*/*/*.cpp')):
    p=f.split('/stage/')[1]; w=G.warnings(open(f,encoding='latin1').read(),p,'')
    if w: print(p,sorted(w))
    if w and '/src/' in f: need|={a for a in hah if a in f}
print('HDR_AS_HEAD',len(hah),'rows with a warning in the kit',sorted(need))
