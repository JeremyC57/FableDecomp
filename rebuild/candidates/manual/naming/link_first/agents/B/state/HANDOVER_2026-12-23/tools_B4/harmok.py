"""harmok.py : the copies of a kit that carry a proof line in the gate's form (DIFFCOPY_REF.tsv + DIFFCOPY_OK.txt, kit/harmless_copy.py proof()). For the pre-checks only: gate step 5 checks every
condition on the objects itself and stops when one does not hold."""
import os,sys
sys.path.insert(0,'LANEROOT/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'); import harmless_copy as H
def named(K):
    return {(H.low(r),s) for h,r,s,_ in H.refs(K) if H.proof(K,H.low(r),H.low(h),s,10**6)[0]}
