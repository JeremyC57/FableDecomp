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
