"""vp.py STAGE OUT : verify_and_land.library_proof on the staged text of every row of the kit (the // Vendor-proof: line)"""
import sys,os,glob; A=sys.argv[1:]; W=os.environ['W'].rstrip('/')+'/'; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); sys.argv=sys.argv[:1]; import verify_and_land as V
O=[]
for a in open(os.path.dirname(os.path.abspath(__file__))+'/rows').read().split():
    p=glob.glob(A[0]+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(p)==1; O.append('%s\t%s\t%s'%((a,)+tuple(str(x)[:160] for x in V.library_proof(a,open(p[0],encoding='utf-8').read()))))
open(A[1],'w').write('\n'.join(O)+'\n'); print('\n'.join(O))
