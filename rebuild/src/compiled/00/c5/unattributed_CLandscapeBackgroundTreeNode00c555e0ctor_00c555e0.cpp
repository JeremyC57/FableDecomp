// CSalSw3DVoice::CSalSw3DVoice() -- constructor of the GameCODA software 3D voice: the CSalSwBaseVoice constructor (0x00C5B1A0, called
//   directly: the implicit CSalSwVoice constructor is expanded), the vftable 0x012B8AE0, the frame buffer m_FrameBuffer at +0x1F0
//   (??0CSalSwBuffer 0x00C5D0A0, EH state 1), the two IIR filters m_filterDirect +0x224 / m_filterEnvironment +0x230 (??0CSalIIRFilter
//   0x00C6BFF0, trivially destructible), then m_pRender (+0x220) = 0
// Leaf: ??0CSalSw3DVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C555E0, 114 bytes, thiscall, returns `this` (EH frame; unwind funclets 0x012161F0 /
//   0x012161F8).
// Callees: ??0CSalSwBaseVoice@@QAE@XZ 0x00C5B1A0, ??0CSalSwBuffer@@QAE@XZ 0x00C5D0A0, ??0CSalIIRFilter@@QAE@XZ 0x00C6BFF0 (x2).
// Retail references: the call at 0x00C3EBE4 (row 0x00C3EBB0) and the vector-constructor argument of CSalPlatform::CreateSwVoices
//   0x00C3F800, which already binds the address under this name.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The constructor that stores the CSalSw3DVoice vftable 0x012B8AE0
//   (the table ??1CSalSw3DVoice 0x00C55130 stores). GameCODA SDK 2.10 CODAApi.lib Release SalSw3DVoice.obj carries
//   ??0CSalSw3DVoice@@QAE@XZ (61 bytes) with the same callees in the same order and the same final `m_pRender = 0` store, but no C++ EH
//   frame (R-NFB26-1). No PDB set names it. Was the stand-in ??0CLandscapeBackgroundTreeNode_00c555e0@@QAE@XZ (NFB27 run u2a).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#include "engine/CSalSw3DVoice.h"

CSalSw3DVoice::CSalSw3DVoice()
{
    m_pRender = 0;
}
