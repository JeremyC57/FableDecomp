// Leaf: ?Add16BitDriver@CVtable012b2ab0@@UAEPAVCDriver@LHA@@PAXABVC16BitDescriptor@3@ABVCResourceOptions@3@@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CScriptHost.h"
#include "libpk/CSoundPlayParameters.h"
#include "libpk/CVtable012b2ab0.h"
#include "libpk/CAudioFormat.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

#include "libpk/CCustomDriver.h"

LHA::CDriver* CVtable012b2ab0::Add16BitDriver(void* data, const LHA::C16BitDescriptor& desc, const LHA::CResourceOptions& options)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CAudioFormat format;
    format.m_length = desc.ByteSize;
    format.m_loopStart = 0;
    format.m_loopEnd = 0;
    format.m_channels = static_cast<unsigned short>(desc.NumChannels);
    format.m_codec = 0;
    format.m_sampleRate = desc.SampleRate;
    format.m_loopStart = format.SamplesToBytes(desc.LoopStart);
    format.m_loopEnd = format.SamplesToBytes(desc.LoopStart + desc.LoopLength);
    if (!(format.m_loopStart < format.m_length && format.m_loopEnd < format.m_length && format.m_loopStart <= format.m_loopEnd))
        format.m_loopStart = format.m_loopEnd = 0;

    CSample* sample = m_pHelper->CreateMemorySample(format, data, desc.ContainsRiffEncoding);
    CSoundPlayParameters params;
    params.SetGain(options.Gain);
    params.SetPitch(options.Pitch);
    params.SetPitchVar(options.PitchVar);
    params.SetMinDist(options.MinDist);
    params.SetMaxDist(options.MaxDist);
    params.SetPriority(options.Priority);
    params.SetLoopCount(options.LoopCount);
    params.SetGainSendFaders(options.GainSendFaders);
    params.SetPitchSendFaders(options.PitchSendFaders);
    params.SetGroup(options.Group);
    params.SetInterruptable(options.Interruptable);
    params.SetProbability(options.Probability);
    return m_pHelper->CreateDriver(sample, params);
}
