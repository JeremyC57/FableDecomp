// CBrainOutput::SetInterruptable  @ 0x00c20460
// void __fastcall(CBrainOutput* this, int arg)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   non-virtual __fastcall method taking one int arg (target 0xc1bc10)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c20460 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetInterruptable@CSoundPlayParameterOverride@@QAEX_N@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetInterruptable(bool value)
{
    Params.SetInterruptable(value);
    WhichParams |= 0x80;
}
