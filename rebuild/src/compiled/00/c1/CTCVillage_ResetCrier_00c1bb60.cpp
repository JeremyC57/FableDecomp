// CTCVillage::ResetCrier  @ 0x00c1bb60  __fastcall(float)
// Faithful reconstruction: store (char) of a scaled float into field at +1.
// The (long) cast forces VC7.1 to emit the __ftol helper call (the disasm's call 0xbfea70),
// with the float argument left on the x87 stack (fld;fmul;call;mov [esi+1],al;ret 4).

// global scale constant referenced by fmul dword ptr [0x1230a08]
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bb60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitchVar@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: matching LHA::CResourceOptions input at 00C16310 and packed field in CSoundPlayParameters.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetPitchVar(float variation)
{
    PitchVarCode = (unsigned char)(long)(variation * 100.0f);
}
