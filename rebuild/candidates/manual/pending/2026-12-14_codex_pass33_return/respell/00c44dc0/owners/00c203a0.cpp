// Leaf: ??0CSoundPlayParameterOverride@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

CSoundPlayParameterOverride::CSoundPlayParameterOverride()
    : WhichParams(0), WhichGainSendFaders(0), WhichPitchSendFaders(0) {}
