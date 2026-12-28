import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from i1 import *
H='CScriptGameResourceObjectScriptedThingBase'
def ptr(kw): return '''class %s;
template<> %s CCountedPointer<%s>::~CCountedPointer()
{
    if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } }
    Data = 0;
    Info = 0;
}
'''%(H,kw,H)
INC='#include "engine/CCountedPointer.h"\n'
SWD='#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n'
F='FABLE_FORCEINLINE'
def hd(kwp,kwh):
    h=HEAD
    if kwp=='orch': h=h.replace(INC,'#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL\n'+INC+'#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL\n')
    elif kwp=='rel': h='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n'+h
    elif kwp: h=h.replace(INC,INC+ptr(kwp))
    e=''
    if kwh: h=SWD+h; e='%s %s::~%s() { }\n'%(kwh,H,H)
    return h,e
if __name__=='__main__':
    J=[]
    for kp in ('',F,'inline','orch','rel'):
        for kh in ('',F,'inline'):
            h,e=hd(kp,kh); J.append(('i3_%s_%s'%(kp[:6] or '-',kh[:6] or '-'),whole(main('','0','0',ret='return'),extra=e,head=h),F0))
    rep(J)
