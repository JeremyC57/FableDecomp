// CSalBaseVoice::SetPlayBuffer(const CSalBuffer& rBuffer, bool bResume) -- remember the buffer the voice now plays (m_pcBuffer, +0x0C)
// Leaf: ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C59880, 10 bytes, thiscall `ret 8`: mov eax,[esp+4] ; mov [ecx+0Ch],eax ; ret 8.
//   Vftable slot 18 of the voice vftables 0x012B5C10 / 0x012B8D10 / 0x012B8D90 / 0x012BEE88; one code reference, the direct base call at
//   0x00C5A3B1 in 0x00C5A2E0 (the software voice's override of slot 18).
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalBaseVoice.obj defines this protected virtual; its 10-byte body is byte-identical to
//   retail). One source: descriptive_names basis one-source:gamecoda-sdk. No PDB set names it. Was the propagated tiny-body stand-in
//   ?AddExclusiveObserver@CObservable@@QAEXJJ@Z (in no PDB set; the PDB's NUISystem::CObservable::AddExclusiveObserver is 0x0055C930, other
//   bytes; R-NFB4-3) (NFB19 setplay, PRIORITY nfb6).
// Model: engine/CSalBaseVoice.h (shared header, existing opt-ins only); m_pcBuffer is +0x0C.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"

void CSalBaseVoice::SetPlayBuffer(const CSalBuffer& rBuffer, bool)
{
    m_pcBuffer = &rBuffer;
}
