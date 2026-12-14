// Leaf: ?SetInterruptable@CSoundPlayParameters@@QAEX_N@Z
// Flags: /O2 /Oy /W3
// Descriptive: packed field selected by LHA::CResourceOptions at 00C16310.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

void CSoundPlayParameters::SetInterruptable(bool value)
{
    if (value) PlaybackFlags |= 1;
    else PlaybackFlags &= ~1;
}
