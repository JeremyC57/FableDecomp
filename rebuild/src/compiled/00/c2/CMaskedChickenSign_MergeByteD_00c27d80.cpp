// CSoundPlayParameterOverride::MergePitchSendFaders(unsigned short mask, unsigned short value) -- widen the byte field's override mask by the given bits and store the record's own masked bits merged with the masked new value
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C1BAB0 ?GetGroup@CSoundPlayParameters@@QBEGXZ (was ?GetByteD@CChickenSign@@QBEGXZ)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27D80, 53 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "Navigator_UpdateState" is propagated. Callers: 0x00C2C69D and a code reference at
//   0x00CCA1E9.
// C32X s2ci respell (2026-12-12): GetGroup -> GetPitchSendFaders. Ego_r PDB: LHA::CEventPlayOptions has WhichParams, WhichGainSendFaders,
//   WhichPitchSendFaders, then Params (LHA::CResourceOptions: ... GainSendFaders, PitchSendFaders (ushort), Group (uint) ...). The
//   override record's second 16-bit mask (+6) pairs with this accessor (CSoundPlayParameterOverride::MergePitchSendFaders 0x00C27D80 here, Codex pass 32
//   CSoundPlayParameterOverride::ApplyTo 0x00C20580), so it is the PitchSendFaders read; Group is the 32-bit field read at 0x00C1BAC0.
// Callees: CSoundPlayParameters::GetPitchSendFaders @ 0x00C1BAB0, CSoundPlayParameterOverride::SetPitchSendFaders @ 0x00C27BF0. The word twin is 0x00C27D40.
// Shape: as the word twin: the in-place `mask |= m_byteDMask`, then a named `own` word with `own |= mask & value`
//   (16-bit `and ax,[esi+6]`, `or eax,edx`); a byte-typed merge expression gives byte ops (`and al,cl`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27d80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MergePitchSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::MergePitchSendFaders(unsigned short mask,unsigned short value)
{
    mask |= WhichPitchSendFaders;
    unsigned short own=Params.GetPitchSendFaders() & WhichPitchSendFaders;
    own |= mask & value;
    SetPitchSendFaders(mask,own);
}
