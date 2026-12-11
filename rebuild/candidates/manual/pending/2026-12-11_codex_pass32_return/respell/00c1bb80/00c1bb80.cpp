// Leaf: ?SetMinDist@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

long __stdcall EncodeFixed16(float value);

void CSoundPlayParameters::SetMinDist(float value)
{
    MinDistCode = static_cast<unsigned short>(EncodeFixed16(value));
}
