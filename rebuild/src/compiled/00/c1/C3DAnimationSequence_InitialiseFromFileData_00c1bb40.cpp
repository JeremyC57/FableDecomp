// C3DAnimationSequence::SetPitch (retail 0x00c1bb40)
// Tiny setter: stores (short)(f * scale) into a member at +8.
// Codegen: fld [esp+4]; fmul [scale]; call __ftol; mov [esi+8], ax; ret 4
// No mov eax,1 is emitted, so this is effectively void-returning.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bb40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitch@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: matching LHA::CResourceOptions input at 00C16310 and packed field in CSoundPlayParameters.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetPitch(float pitch)
{
    PitchCode = (unsigned short)(long)(pitch * 100.0f);
}
