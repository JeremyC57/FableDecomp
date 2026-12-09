// CSalBaseVoice::IsCreated -- retail: xor al,al; ret
// Leaf: ?IsCreated@CSalBaseVoice@@UBE_NXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F450, 3 bytes, thiscall. Vftable slot 6 of 0x012B5C10 / 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 /
//   0x012B8AE0 (the same entry in all five voice vftables; no code reference).
// Name: best-evidence slot-position name (R-NFB18-1): slot 6 of the native voice vftables is CSalBaseVoice::IsCreated in the GameCODA SDK 2.10
//   slot pattern, and every other slot of those tables matches the SDK's override pattern. The body differs from SDK 2.10 (the SDK tests a
//   status flag; the native fork returns false), so the name rests on the slot position (descriptive_names basis
//   `slot-position (SDK 2.10 fork; body differs)`). No PDB set names it. Was the stand-in ?Get@T@@QAE_NXZ (NFB19 slot36, PRIORITY nfb6).
// Model: engine/CSalBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalBaseVoice.h"

bool CSalBaseVoice::IsCreated() const
{
    return false;
}
