// CSalBaseVoice::InitQueue(CCodaSource* pSource) -- prime the voice from the source's buffer queue: the queue's play buffer (null for an
//   uncreated queue) becomes the play buffer with the source's looping bit (virtual SetPlayBuffer), the play slot's time becomes the
//   buffer play time, and the play cursor is set from the source's (virtual SetPlayCursor)
// Leaf: ?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59BC0, 89 bytes, thiscall `ret 4`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalBaseVoice.obj defines ?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z,
//   protected non-virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB24
//   runs/initq/evidence/SDKCMP.txt): SDK COMDAT of the same length (89 bytes, 36 instructions), no structural difference; 2
//   instructions differ in a displacement only (the SetPlayBuffer slot +0x48 v SDK +0x68, the SetPlayCursor slot +0x38 v SDK +0x58).
//   Was the stand-in ?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z (NFB24 run initq, SalSw wave; F-NFB23-1).
// Identity: two call sites, CSalSwBaseVoice::PlayQueue 0x00C5B26C and the OpenAL voice's slot 8 0x00C72FF9 (both rows of this run), the
//   SDK's caller pattern (PlayQueue calls InitQueue, then the virtual InitPlay).
// Model: `this` is engine/CSalBaseVoice.h (m_rtBufferPlay +0x10); the source is engine/CCodaSource.h: m_ffStatus +0x10 (bit 0x100 =
//   IsLooping), the queue +0x54 (m_ppBuffer +0x54, m_pPlayTime +0x58, m_nBuffers +0x5C, m_nPlay +0x64), m_cbPlayCursor +0xF0.
// Callees (virtual): slot 18 SetPlayBuffer, slot 14 SetPlayCursor.
// Shape (kept from the landed row): the size-checked buffer read first (eax), then the 8-byte time copy, then the byte-narrowed
//   looping bit (as CSalBaseVoice::PlayBuffer 0x00C59720).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALBASEVOICE_QUEUE_PORT30
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaSource.h"

void CSalBaseVoice::InitQueue(CCodaSource* pSource)
{
    CSalBuffer* pBuffer = pSource->Queue().GetPlayBuffer();
    m_rtBufferPlay = pSource->Queue().GetPlayTime();
    SetPlayBuffer(*pBuffer, pSource->IsLooping());
    SetPlayCursor(pSource->GetSourcePlayCursor());
}
