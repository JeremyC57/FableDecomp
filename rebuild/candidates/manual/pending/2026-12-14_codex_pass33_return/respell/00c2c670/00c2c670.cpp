// Leaf: ?ApplyTo@PKCFlagPatch@@QBEAAUCPKVoiceParams@@AAU2@@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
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

CPKVoiceParams& PKCFlagPatch::ApplyTo(CPKVoiceParams& params) const
{
    params.Overrides.MergeGainSendFaders(GainMask,GainValue);
    params.Overrides.MergePitchSendFaders(PitchMask,PitchValue);
    return params;
}
