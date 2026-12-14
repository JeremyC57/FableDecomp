// CPersistTraits<long>::SetPitchVar  @ 0x00c20400
// __fastcall void(this, arg)  -- retail cleans ret 4 (one stack arg used)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   sub-object living at this+8; its Write is a real out-of-line __fastcall helper
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c20400 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitchVar@CSoundPlayParameterOverride@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetPitchVar(float value)
{
    Params.SetPitchVar(value);
    WhichParams |= 0x100;
}
