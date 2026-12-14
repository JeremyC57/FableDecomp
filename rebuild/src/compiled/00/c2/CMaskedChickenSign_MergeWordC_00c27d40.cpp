// CSoundPlayParameterOverride::MergeGainSendFaders(unsigned short mask, unsigned short value) -- widen the word field's override mask by the given bits and store the record's own masked bits merged with the masked new value
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27D40, 53 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "EWeaponClass_InsertWithMask" is propagated. Only caller: 0x00C2C688.
// Callees: CSoundPlayParameters::GetGainSendFaders @ 0x00C1BAA0, CSoundPlayParameterOverride::SetGainSendFaders @ 0x00C27BA0.
// Shape: `mask |= m_wordCMask` is done in place on the argument slot (`or word ptr [esp+8], ax`) before the getter
//   call; the getter result is masked with the member re-read after the call (`and ax,[esi+4]`). The merge is a
//   named `own` word with `own |= mask & value` (`or eax,edx`, pushed from eax): the one-expression argument
//   zero-extends the getter result into ecx first, and `own | (mask & value)` ors into edx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27d40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MergeGainSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::MergeGainSendFaders(unsigned short mask,unsigned short value)
{
    mask |= WhichGainSendFaders;
    unsigned short own=Params.GetGainSendFaders() & WhichGainSendFaders;
    own |= mask & value;
    SetGainSendFaders(mask,own);
}
