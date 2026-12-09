// CSalVoice::IsCreated -- retail: xor al,al; ret
// Leaf: ?IsCreated@CSalVoice@@UBE_NXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F450, 3 bytes, thiscall. Vftable slot 6 of the CSalVoice table 0x012B8F78 and of the five native
//   voice tables 0x012B5C10 / 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 / 0x012B8AE0 (the same entry in all six; no code reference).
// Name: best-evidence slot-position name (R-NFB18-1), class corrected by NFB25: the entry is already in the base table 0x012B8F78 (the one
//   ??0CSalVoice 0x00C596A0 stores), next to ?IsSoftware@CSalVoice 0x00C3F430 and ?Is3D@CSalVoice 0x00C3F440, so it is CSalVoice's own member
//   and no derived class overrides it; a CSalBaseVoice member could not sit in its base's table. The member name is still the slot-position
//   guess (engine/CSalVoice.h order; SDK 2.10 has IsVoice / IsSoftware / Is3D in CSalVoice and IsCreated in CCodaObject, with a different
//   body), basis `slot-position (SDK 2.10 fork; body differs)`. No PDB set names it. Was ?IsCreated@CSalBaseVoice@@UBE_NXZ (NFB19 slot36).
// Model: engine/CSalVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalVoice.h"

bool CSalVoice::IsCreated() const
{
    return false;
}
