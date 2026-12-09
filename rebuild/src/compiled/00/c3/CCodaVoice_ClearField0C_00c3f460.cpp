// CSalBaseVoice::SetBuffer -- retail: mov dword ptr [ecx+0Ch],0; xor eax,eax; ret 4
// Leaf: ?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F460, 12 bytes, thiscall `ret 4`. Vftable slot 3 of 0x012B5C10 / 0x012B5C60 / 0x012B5CD0 /
//   0x012B5D70 / 0x012B8AE0 (the same entry in all five voice vftables; no code reference).
// Name: best-evidence slot-position name (R-NFB18-1): slot 3 of the native voice vftables is CSalBaseVoice::SetBuffer in the GameCODA SDK 2.10
//   slot pattern (retail order, R-NFB4-1), and every other slot of those tables matches the SDK's override pattern. The body differs from
//   SDK 2.10 (the SDK returns 0; the native fork also clears m_pcBuffer at +0x0C), so the name rests on the slot position (descriptive_names
//   basis `slot-position (SDK 2.10 fork; body differs)`). No PDB set names it. Was the stand-in ?ClearField0C@CCodaVoice@@UAEJJ@Z
//   (NFB19 slot36, PRIORITY nfb6).
// Model: engine/CSalBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"

int CSalBaseVoice::SetBuffer(const CCodaSource *)
{
    m_pcBuffer = 0;
    return 0;
}
