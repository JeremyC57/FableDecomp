// CSalPlatform::CSalPlatform() -- the CSalContext base (0x00C4D000), then twelve members cleared and the own vtable (0x012B5BC0) stored
// Leaf: ??0CSalPlatform@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E520, length 89 bytes, no EH frame.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj ??0CSalPlatform@@QAE@XZ
//   (strong / nodup, 89 bytes, 0 non-relocation differences). Was ??0CTeleportState_00c3e520@@QAE@XZ on a row-local model.
// Shape: every cleared member shares the `xor eax,eax` register; the store order (+0x1A4, +0x1A8, +0x180, +0x184, +0x188, +0x1B8,
//   +0x1BC, +0x58, +0x17C, +0x1D4, +0x174, +0x178) is not the declaration order, so these are constructor-body assignments in that
//   order; the vtable store is sunk below them by the scheduler. Members from the SDK CodeView layout of engine/CSalPlatform.h
//   (m_SWOutputConfig = C_OUTPUT_NONE, the enumerator 0).
// EH flag: /EHsc (CATALOG_EDITS) changes no byte of the constructor; the unit emits the vftable ??_7CSalPlatform@@6B@ with the pick-any
//   ??_GCSalPlatform / ~CSalPlatform / ~CSalContext / slot copies, which are identical to their EH-framed homes (0x00C3F380, 0x00C3E2A0)
//   only under the homes' flags.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#include "engine/CSalPlatform.h"

CSalPlatform::CSalPlatform()
{
    m_pfnSwMixOutputCallback = 0;
    m_pfnSwMixPreLimiterCallback = 0;
    m_pOutputStream = 0;
    m_pReverbOutputStream = 0;
    m_pOutputConfig = 0;
    m_SWOutputConfig = C_OUTPUT_NONE;
    m_nSWOutputChannels = 0;
    m_pMixer = 0;
    m_pReverb = 0;
    m_pHw = 0;
    m_Sw2DVoiceMem = 0;
    m_Sw3DVoiceMem = 0;
}
