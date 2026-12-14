// Leaf: ?SetMinDistance@CPKVoiceParams@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: existing voice method, LHA event option and typed packed receiver.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

void CPKVoiceParams::SetMinDistance(float value)
{
    Overrides.Params.SetMinDist(value);
    Overrides.WhichParams |= 0x4;
}
