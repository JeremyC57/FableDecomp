from sw import *; import os
O=K+'/ov/engine/CGraphicInfo.h'; os.environ['FABLE_HDR_OVERLAY']=K+'/ov'; W=os.environ['W'].rstrip('/')+'/'
H=open(W+'rebuild/include/engine/CGraphicInfo.h').read(); s=H.index('FABLE_FORCEINLINE bool CGraphicInfoFrame::GetFrame(CGraphicFrame& frame, unsigned long mipmap_level, unsigned long flags) const'); B=H[s:]
touch=B[B.index('            if (!(flags & 8)) {\n                if (Data->TouchedFrame'):B.index('#endif\n#ifdef FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME_EARLYRETURN')]
def v(name,*rep):
    x=B
    for a,b in rep: assert x.count(a)>=1,(name,a); x=x.replace(a,b,1)
    open(O,'w').write(H[:s]+x); print(name,run(ALL),flush=True)
