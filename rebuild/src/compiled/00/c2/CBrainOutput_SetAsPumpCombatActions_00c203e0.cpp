// CBrainOutput::SetAsPumpCombatActions @ 00c203e0
// retail: mov eax,[esp+4]; push esi; mov esi,ecx; push eax;
//         lea ecx,[esi+8]; call 0xc1bb40; or dword[esi],2; pop esi; ret 4
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c203e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitch@CSoundPlayParameterOverride@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetPitch(float value)
{
    Params.SetPitch(value);
    WhichParams |= 0x2;
}
