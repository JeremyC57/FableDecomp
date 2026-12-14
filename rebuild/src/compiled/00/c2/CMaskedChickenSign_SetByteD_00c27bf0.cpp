// CSoundPlayParameterOverride::SetPitchSendFaders(unsigned short mask, unsigned char value) -- record the byte field's override mask and store the value in the embedded record
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27BF0, 25 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "Thiscall_NavigatorAssign" is propagated. Callers: 0x00C27D2E and MergeByteD 0x00C27DAB.
// Callee: CSoundPlayParameters::SetPitchSendFaders @ 0x00C1BBF0 (landed as "EnableNavigator"). The word twin is 0x00C27BA0.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27bf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitchSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetPitchSendFaders(unsigned short mask,unsigned short value)
{
    WhichPitchSendFaders=mask;
    Params.SetPitchSendFaders(value);
}
