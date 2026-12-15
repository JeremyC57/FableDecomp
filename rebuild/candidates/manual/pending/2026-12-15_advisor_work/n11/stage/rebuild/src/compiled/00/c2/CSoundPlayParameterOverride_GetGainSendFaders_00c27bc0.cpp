// CSoundPlayParameterOverride::GetGainSendFaders(unsigned short base) -- the word field as seen through this record: the base value's bits outside the mask, or-ed with the record's word field and the mask itself
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27BC0, 38 bytes (`ret 4`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "InputState_GetPressedBitwise" is propagated. Only caller: 0x00C44B0C.
// Callee: CSoundPlayParameters::GetGainSendFaders @ 0x00C1BAA0 (landed as "CManager::GetKeyPressed").
// Shape: compound assignments on the argument: `base &= ~mask` is formed before the call (in edi; the complement a
//   16-bit `not ax` on the zero-extended mask), then `base |= GetGainSendFaders() | mask` or-s the getter's eax with edi and
//   the re-read mask as a 16-bit memory operand (`or ax,[esi+4]`). The one-expression
//   `(base & ~mask) | GetGainSendFaders() | mask` loads the mask once before the call and does everything after it.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27bc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetGainSendFaders@CSoundPlayParameterOverride@@QBEGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

unsigned short CSoundPlayParameterOverride::GetGainSendFaders(unsigned short base) const
{
    base &= ~WhichGainSendFaders;
    base |= Params.GetGainSendFaders() | WhichGainSendFaders;
    return base;
}
