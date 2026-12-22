// Leaf: ?GetMinDist@CSoundPlayParameters@@QBEMXZ
// Flags: /O2 /Oy
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

float __stdcall DecodeFixed16(unsigned short value);

float CSoundPlayParameters::GetMinDist() const
{
    return DecodeFixed16(MinDistCode);
}
