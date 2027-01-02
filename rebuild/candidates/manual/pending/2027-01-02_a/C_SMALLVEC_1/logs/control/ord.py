"""ord.py : the object of 0x0066B370 with the destructor of CSmallVector calling Clear (as the PDB's Clear suggests): order of its functions beside the functions 0x0066BE00..0x0066C300 of Fable.exe"""
import os,sys,subprocess,glob; sys.path.insert(0,os.environ['L']+'/kit_USED4'); sys.argv=['x','x','x']; import tr; from tr import Z7,funcs,SS,W; from lib7 import rd; K=os.environ['L']+'/kit_C_SMALLVEC_1/'
f=glob.glob(W+'rebuild/src/compiled/00/66/*_0066b370.cpp')[0]; o=K+'o/0066b370.obj'
subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+'hdr'),capture_output=True); F=funcs(o)
S0=[a for a in range(0x66bd00,0x66c600,16)]
for z in F:
    b,r=F[z][1],F[z][2]; hit=[hex(a) for a in S0 if len(b)>=3 and not Z7.eq(b,r,a)]
    print(F[z][0],len(b),z[:95],hit)
