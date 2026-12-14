//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bbc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPriority@CSoundPlayParameters@@QAEXI@Z
// Flags: /O2 /Oy /W3
// Descriptive: packed field selected by LHA::CResourceOptions at 00C16310.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetPriority(unsigned int value)
{
    PriorityCode = (unsigned short)value;
}
