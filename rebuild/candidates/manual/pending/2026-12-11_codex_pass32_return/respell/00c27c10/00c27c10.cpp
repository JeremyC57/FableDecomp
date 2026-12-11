// CPKVoiceParams::Load(const LHA::CEventPlayOptions&) -- copies a play request's options into the libpk voice parameters: the emitter,
// user data, gain, pitch, 3D flag, position, head-relative flag, pan and callback mask field by field, then each parameter the request's
// WhichParams mask selects through its setter, then the two send-fader pairs
// Flags: /O2 /Oy
// Leaf: ?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27C10, 296 bytes. Callers: 0x00C12D50, 0x00C13310, 0x00C12E50 (PlayEvent).
// Identity (descriptive; libpk has no PDB): the source record is LHA::CEventPlayOptions (Ego_r class record, engine/LHA_CEventPlayOptions.h):
//   every offset the landed row's packed `Input` model read is that record's -- EmitterId +0, UserData +4, Gain +8, Pitch +0xc, Is3D +0x10,
//   Pos +0x14, Pan +0x20, HeadRelative +0x24, WhichParams +0x26 (two mask bytes), WhichCallbacks +0x28, Which{Gain,Pitch}SendFaders
//   +0x2a/+0x2c, Params +0x30 (Gain, Pitch, PitchVar, MinDist, MaxDist, Priority, LoopCount, Gain/PitchSendFaders +0x4c/+0x4e, Group,
//   Interruptable +0x54, Probability +0x58). The receiver is the libpk CPKVoiceParams (FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50 layout).
// Callees: the parameter setters as 0x00C27C10 binds them today (libpk/CPKVoiceParams.h, FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50).
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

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
    if (options.WhichParams & 0x004) Overrides.SetMinDist(options.Params.MinDist);
    if (options.WhichParams & 0x008) Overrides.SetMaxDist(options.Params.MaxDist);
    if (options.WhichParams & 0x010) Overrides.SetPriority(options.Params.Priority);
    if (options.WhichParams & 0x020) Overrides.SetLoopCount(options.Params.LoopCount);
    if (options.WhichParams & 0x040) Overrides.SetGroup(options.Params.Group);
    if (options.WhichParams & 0x080) Overrides.SetInterruptable(options.Params.Interruptable);
    if (options.WhichParams & 0x100) Overrides.SetPitchVar(options.Params.PitchVar);
    if (options.WhichParams & 0x200) Overrides.SetProbability(options.Params.Probability);
    Overrides.SetGainSendFaders(options.WhichGainSendFaders, options.Params.GainSendFaders);
    Overrides.SetPitchSendFaders(options.WhichPitchSendFaders, options.Params.PitchSendFaders);
}
