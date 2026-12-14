// Reconstruction of retail 0x00c20560
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C1BC00 ?Set20@CSoundPlayParameters@@QAEXJ@Z (was ?Store@Inner@@QAEXJ@Z)
// __fastcall-style: this in ECX, one long arg on stack, ret 4.
// call helper(&this->second, a) [helper is this-in-ecx, arg on stack]; this->flags |= 0x40;
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   this in ECX; second arg on stack (dummy EDX to force stack placement) -> ret 4
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c20560 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetGroup@CSoundPlayParameterOverride@@QAEXI@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetGroup(unsigned int value)
{
    Params.SetGroup(value);
    WhichParams |= 0x40;
}
