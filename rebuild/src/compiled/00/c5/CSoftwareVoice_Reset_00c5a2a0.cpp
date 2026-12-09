// CSalSwBaseVoice::InitPlay() -- slot 17 of the GameCODA software voice vtables: the base InitPlay, then clear the sample-rate converter
//   count, the history count and the run-out frames, and invalidate the class's two static scratch buffers
// Leaf: ?InitPlay@CSalSwBaseVoice@@MAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A2A0, 49 bytes, thiscall, plain `ret` (tail `jmp` into the second Invalidate).
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?InitPlay@CSalSwBaseVoice@@MAEXXZ, which calls
//   ?InitPlay@CSalBaseVoice@@MAEXXZ and references both static buffers; protected virtual). One source: descriptive_names basis
//   one-source:gamecoda-sdk. Was the stand-in ?Reset@CSoftwareVoice@@UAEXXZ. The flip is forced (R-NFB2-2): the function reads the private
//   static CSalSwBaseVoice::m_ProcessBuffer (0x0143BF68), so it is a member of that class.
// Identity: slot 17 (+0x44) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B8AE0 (the three data references); the stream
//   voice's slot 17 0x00C5C290 calls it first (a qualified base call).
// Model: `this` is engine/CSalSwBaseVoice.h (FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history): m_nRunOutFrames
//   +0xD4, m_nHistorySamples +0x1E4, m_uiSrcCount +0x1EC.
// Callees: CSalBaseVoice::InitPlay 0x00C59860, CSalSwBuffer::Invalidate 0x00C5CEA0 on m_FormatBuffer (0x0143BF88) then m_ProcessBuffer.
// Shape: one zero register for the three stores; the format buffer first, the process buffer as the tail call.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::InitPlay()
{
    CSalBaseVoice::InitPlay();
    m_uiSrcCount = 0;
    m_nHistorySamples = 0;
    m_nRunOutFrames = 0;
    m_FormatBuffer.Invalidate();
    m_ProcessBuffer.Invalidate();
}
