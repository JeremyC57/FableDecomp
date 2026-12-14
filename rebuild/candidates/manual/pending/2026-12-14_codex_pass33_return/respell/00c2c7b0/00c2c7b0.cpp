// Leaf: ?ApplyTo@CAmbientBankLayer@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z
// Flags: /O2 /Oy /W3
// Descriptive: Parent +4, inherited patch at +38. Both options are forwarded unchanged.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

CPKVoiceParams& CAmbientBankLayer::ApplyTo(CPKVoiceParams& params,bool alternate,bool withRange)
{
    Parent->ApplyTo(params,alternate,withRange);
    Patch.ApplyTo(params);
    return params;
}
