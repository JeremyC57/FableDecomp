// CSalSwBaseVoice::CSalSwBaseVoice() -- constructor of the GameCODA software voice: the CSalBaseVoice base (0x00C59BA0, EH state 0), the
//   vftable 0x012B5C60, the play buffer m_PlayBuffer at +0xB4 (??0CSalSwBuffer 0x00C5D0A0, state 1), the two filters m_Filter[2] at +0xDC
//   (??0CSalSwFilter 0x00C6B9A0, an inline counted loop: trivially destructible), then the two shared static buffers are (re)created:
//   m_FormatBuffer 0x0143BF88 over m_asFormatBuffer 0x0143CBC0 (1 channel) and m_ProcessBuffer 0x0143BF68 over m_asProcessBuffer
//   0x0143C5C0 (6 channels), 0x80 objects of 2 bytes each
// Leaf: ??0CSalSwBaseVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5B1A0, 169 bytes, thiscall, returns `this` (EH frame; unwind funclets 0x012162F0 /
//   0x012162F8).
// Callees: ??0CSalBaseVoice@@QAE@XZ 0x00C59BA0, ??0CSalSwBuffer@@QAE@XZ 0x00C5D0A0, ??0CSalSwFilter@@QAE@XZ 0x00C6B9A0 (x2),
//   ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z 0x00C5CE00 (x2).
// Retail callers: ??0CSalSwVoice 0x00C3F603, ??0CSalSw2DVoice 0x00C3F77D, ??0CSalSw3DVoice 0x00C555FD.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The constructor that stores the CSalSwBaseVoice vftable 0x012B5C60
//   (the table ??1CSalSwBaseVoice 0x00C3F490 stores). GameCODA SDK 2.10 CODAApi.lib Release SalSwBaseVoice.obj carries
//   ??0CSalSwBaseVoice@@QAE@XZ (113 bytes) with the same callees in the same order and the same relocations (??0CSalBaseVoice,
//   ??_7CSalSwBaseVoice, ??0CSalSwBuffer, ??0CSalSwFilter, m_asFormatBuffer / m_FormatBuffer, m_asProcessBuffer / m_ProcessBuffer,
//   Create x2), but without the C++ EH frame of retail's 169-byte body (R-NFB26-1). No PDB set names it. Was the descriptive stand-in
//   ??0CSoftwareVoice@@QAE@XZ (NFB27 run u2a); the stand-in statics g_monoRing / g_mixRing / g_monoRingData / g_mixRingData are the
//   SDK statics m_FormatBuffer / m_ProcessBuffer / m_asFormatBuffer / m_asProcessBuffer.
// Native fork differences from the SDK body: the last Create passes 6 channels (the SDK passes 2); member offsets.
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
#define FABLE_RETAIL_CSALSWFILTER_CTOR
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#include "engine/CSalSwBaseVoice.h"

CSalSwBaseVoice::CSalSwBaseVoice()
{
    m_FormatBuffer.Create(m_asFormatBuffer, 0x80, 2, 1, 0, 0);
    m_ProcessBuffer.Create(m_asProcessBuffer, 0x80, 2, 6, 0, 0);
}
