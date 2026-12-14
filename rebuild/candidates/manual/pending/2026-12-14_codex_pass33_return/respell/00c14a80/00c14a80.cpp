// Leaf: ?ApplyTo@PKCDeferredBank@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z
// Flags: /O2 /Oy /W3
// Descriptive: Base and alternate patch selection, then optional range stores at +48/+4c in the 80-byte voice record.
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

CPKVoiceParams& PKCDeferredBank::ApplyTo(CPKVoiceParams& params,bool alternate,bool withRange)
{
    BasePatch.ApplyTo(params);
    if (alternate)
        AlternatePatch.ApplyTo(params);
    else
        NormalPatch.ApplyTo(params);
    if (withRange) {
        params.Unrecovered48=RangeStart;
        params.Unrecovered4c=RangeEnd;
    }
    return params;
}
