// CFloatLongReverb::CFloatLongReverb() -- constructor of GameCODA's long reverb: three filters and two delay modules (SDK 2.10 FloatLongReverb.obj)
// Leaf: ??0CFloatLongReverb@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C75980 (127 bytes, EH-framed; this row). The same translation unit gives the CFloatLongReverbModule constructor 0x00C75530 and
//   deleting destructor 0x00C75590, and the CFloatLongReverb deleting destructor 0x00C75A00.
// Names, layout: GameCODA SDK 2.10 (CODAApi.lib symbols, CODAApiDbg.lib type records).
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#include "engine/CFloatLongReverb.h"

CFloatLongReverb::CFloatLongReverb()
    : m_pRvbConstants(0)
{
}
