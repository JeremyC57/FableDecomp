// Leaf: ?SetMinDist@CSoundPlayParameters@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: matching LHA::CResourceOptions input at 00C16310 and packed field in CSoundPlayParameters.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"
extern long __stdcall EncodeFixed16(float);

void CSoundPlayParameters::SetMinDist(float distance)
{
    MinDistCode = (unsigned short)EncodeFixed16(distance);
}
