"""E4_CALLS_2, part 3"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
from g1 import sub
R='00b31d10 00b32660 01224900 00bafa00'.split(); fresh(*R)
D='#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE'
sub('00bafa00',(r'^'+D+r'\b.*$',lambda m:m[0]+'\n'+D+'_PRIVATE'))
sub('01224900',(r'^'+D.replace('INTERPOLATE','INTERPOLATIONINFO')+r'.*$',lambda m:m[0]+'\n'+D+'_PRIVATE'))
t,n=rd(path('00b31d10')); e=t.index('#include "rebuild_abi.h"')
wr(path('00b31d10'),'''// CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo(const CEngineInterpolationInfo& info) -- copy the frame's interpolation info (112 bytes) into the class static
// Leaf: ?SetCurrentInterpolateInfo@CEngineInternalPrimitiveBase@@SIXABVCEngineInterpolationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31D10, length 19 bytes. Callees: (none). No caller is left in retail; CEnginePrimitiveRenderer::FrameStart 0x00B32660 has it expanded.
// Name: FableWin.pdb ?SetCurrentInterpolateInfo@CEngineInternalPrimitiveBase@@SIXABVCEngineInterpolationInfo@@@Z (kit E4_CALLS_2; was CBlock112::StoreToGlobal_0143b8e0 on a made-up
//   112-byte struct). The static is ?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A, 0x0143B8E0, defined by its initializer row 0x01224900.
// The catalog label C3DMeshFileBoneChunk::SetLocalizationMatrix was a propagated name.
#define FABLE_RETAIL_RENDERER_FRAME_INTERPOLATION_PASS32
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngineInternalPrimitiveBase.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; the form of 0x008C3510)
typedef void (FABLE_FASTCALL *SetCurrentInterpolateInfoPtr)(const CEngineInterpolationInfo&);
SetCurrentInterpolateInfoPtr AddressOfSetCurrentInterpolateInfo() { return &CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo; }
}
''',n)
sub('00b32660',(r'^(#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTRENDERFRAME)$',r'\1\n#define FABLE_RETAIL_RENDERER_FRAME_INTERPOLATION_PASS32\n#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCURRENTINTERPOLATEINFO_INLINE\n#include "engine/CEngineInterpolationInfo.h"'),
 (r'^class CEngineInterpolationInfo \{ public: long _body\[0x70 / 4\]; \};\nextern CEngineInterpolationInfo g_EngineInterpolationInfo;.*\n',''),
 (r'g_EngineInterpolationInfo = params\.InterpolationInfo;','CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo(params.InterpolationInfo);'))
