// CPKVoiceParams::Load applies the public event options and each selected resource override.
// Leaf: ?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z
#define FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST
#include "libpk/CPKVoiceParams.h"
#include "engine/LHA_CEventPlayOptions.h"

void CPKVoiceParams::Load(const LHA::CEventPlayOptions& options)
{
    m_emitterId = options.EmitterId;
    m_userData = options.UserData;
    m_volume = options.Gain;
    m_pitch = options.Pitch;
    m_is3D = options.Is3D;
    Position.Position.X = options.Pos.X;
    Position.Position.Y = options.Pos.Y;
    Position.Position.Z = options.Pos.Z;
    Position.Relative = options.HeadRelative;
    m_pan = options.Pan;
    m_callbacks = options.WhichCallbacks;
    if (options.WhichParams & 1) SetGain(options.Params.Gain);
    if (options.WhichParams & 2) SetPitch(options.Params.Pitch);
    if (options.WhichParams & 4) SetMinDistance(options.Params.MinDist);
    if (options.WhichParams & 8) SetMaxDistance(options.Params.MaxDist);
    if (options.WhichParams & 0x10) SetPriority(options.Params.Priority);
    if (options.WhichParams & 0x20) SetLoopCount(options.Params.LoopCount);
    if (options.WhichParams & 0x40) SetGroup(options.Params.Group);
    if (options.WhichParams & 0x80) SetInterruptable(options.Params.Interruptable);
    if (options.WhichParams & 0x100) SetPitchVariation(options.Params.PitchVar);
    if (options.WhichParams & 0x200) SetProbability(options.Params.Probability);
    SetGainFaderSends(options.WhichGainSendFaders, options.Params.GainSendFaders);
    SetPitchFaderSends(options.WhichPitchSendFaders, options.Params.PitchSendFaders);
}
