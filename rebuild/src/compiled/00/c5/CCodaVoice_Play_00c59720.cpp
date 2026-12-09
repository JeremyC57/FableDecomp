// CSalBaseVoice::PlayBuffer(const CCodaSource* pSource) -- slot 7 of the GameCODA voice vtables: start the source's single buffer on the
//   voice: clear the buffer play time and the buffer, set the source's buffer as the play buffer with the source's looping bit, set the
//   play cursor from the source, InitPlay, and return 2
// Leaf: ?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59720, 74 bytes, thiscall `ret 4`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalBaseVoice.obj defines ?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z, public
//   virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB23 evidence/SDKCMP.txt): the SDK COMDAT has
//   the same 74 bytes and 29 instructions; 3 instructions differ, in the vtable displacement only (SetPlayBuffer +0x48 v SDK +0x68,
//   SetPlayCursor +0x38 v +0x58, InitPlay +0x44 v +0x64: the native vtable is 8 slots shorter before them). Was the stand-in
//   ?Play@CCodaVoice@@UAEJPAVCAudioObject@@@Z (NFB23 run bvleaf, SalSw wave step 05).
// Identity: slot 7 (+0x1C) of the voice base vtable 0x012B5C10 and of the derived voice vtables (eight .rdata references,
//   0x012B5C2C ... 0x012BEE5C); no code reference, no binding as a target.
// Model: `this` is engine/CSalBaseVoice.h (m_pcBuffer +0x0C, m_rtBufferPlay +0x10); the source is engine/CCodaSource.h (m_ffStatus
//   +0x10 bit 8 = looping, m_pBuffer +0x78, m_cbPlayCursor +0xF0).
// Callees (virtual): slot 18 SetPlayBuffer, slot 14 SetPlayCursor, slot 17 InitPlay.
// Shape: the looping bit is `shr ecx,8 ; and ecx,0FFFFFF01h` (the inline IsLooping feeding a bool argument).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaSource.h"

unsigned int CSalBaseVoice::PlayBuffer(const CCodaSource* pSource)
{
    m_rtBufferPlay = 0;
    m_pcBuffer = 0;
    SetPlayBuffer(*pSource->GetBuffer(), pSource->IsLooping());
    SetPlayCursor(pSource->GetSourcePlayCursor());
    InitPlay();
    return 2;
}
