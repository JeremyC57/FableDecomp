// CSoundPlayParameterOverride::Load(const LHA::CEventPlayOptions&) -- copies a play request's options into the libpk voice parameters: the emitter,
// user data, gain, pitch, 3D flag, position, head-relative flag, pan and callback mask field by field, then each parameter the request's
// WhichParams mask selects through its setter, then the two send-fader pairs
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27C10, 296 bytes. Callers: 0x00C12D50, 0x00C13310, 0x00C12E50 (PlayEvent).
// Identity (descriptive; libpk has no PDB): the source record is LHA::CEventPlayOptions (Ego_r class record, engine/LHA_CEventPlayOptions.h):
//   every offset the landed row's packed `Input` model read is that record's -- EmitterId +0, UserData +4, Gain +8, Pitch +0xc, Is3D +0x10,
//   Pos +0x14, Pan +0x20, HeadRelative +0x24, WhichParams +0x26 (two mask bytes), WhichCallbacks +0x28, Which{Gain,Pitch}SendFaders
//   +0x2a/+0x2c, Params +0x30 (Gain, Pitch, PitchVar, MinDist, MaxDist, Priority, LoopCount, Gain/PitchSendFaders +0x4c/+0x4e, Group,
//   Interruptable +0x54, Probability +0x58). The receiver is the libpk CSoundPlayParameterOverride (FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50 layout).
// Callees: the parameter setters as 0x00C27C10 binds them today (libpk/CSoundPlayParameterOverride.h, FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27c10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
