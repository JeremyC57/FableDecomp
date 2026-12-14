// Leaf: ?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: audio fields follow the existing libpk names and native widths.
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

void CPKVoiceParams::Load(const LHA::CEventPlayOptions& options)
{
    EmitterId = options.EmitterId;
    UserData = options.UserData;
    Gain = options.Gain;
    Pitch = options.Pitch;
    Is3D = options.Is3D;
    Position.Position.X = options.Pos.X;
    Position.Position.Y = options.Pos.Y;
    Position.Position.Z = options.Pos.Z;
    Position.Relative = options.HeadRelative;
    Pan = options.Pan;
    WhichCallbacks = options.WhichCallbacks;
    if (options.WhichParams & 0x001) Overrides.SetGain(options.Params.Gain);
    if (options.WhichParams & 0x002) Overrides.SetPitch(options.Params.Pitch);
    if (options.WhichParams & 0x004) SetMinDistance(options.Params.MinDist);
    if (options.WhichParams & 0x008) SetMaxDistance(options.Params.MaxDist);
    if (options.WhichParams & 0x010) Overrides.SetPriority(options.Params.Priority);
    if (options.WhichParams & 0x020) Overrides.SetLoopCount(options.Params.LoopCount);
    if (options.WhichParams & 0x040) Overrides.SetGroup(options.Params.Group);
    if (options.WhichParams & 0x080) Overrides.SetInterruptable(options.Params.Interruptable);
    if (options.WhichParams & 0x100) Overrides.SetPitchVar(options.Params.PitchVar);
    if (options.WhichParams & 0x200) SetScale(options.Params.Probability);
    Overrides.SetGainSendFaders(options.WhichGainSendFaders, options.Params.GainSendFaders);
    Overrides.SetPitchSendFaders(options.WhichPitchSendFaders, options.Params.PitchSendFaders);
}
