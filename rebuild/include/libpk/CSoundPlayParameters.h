#ifndef FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#define FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#ifdef FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#include "rebuild_abi.h"

// Descriptive: the 20-byte playback record receives the public LHA::CResourceOptions
// fields. The original private class and setter spellings have not been recovered.
class CSoundPlayParameters {
public:
#ifdef FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
    CSoundPlayParameters();
#ifdef FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
    void Initialise();
    bool GetStreamed() const;
    float GetGain() const;
    float GetPitch() const;
    float GetPitchVar() const;
    float GetMinDist() const;
    float GetMaxDist() const;
    unsigned int GetPriority() const;
    int GetLoopCount() const;
    unsigned short GetGainSendFaders() const;
    unsigned short GetPitchSendFaders() const;
    unsigned int GetGroup() const;
    bool GetInterruptable() const;
    float GetProbability() const;
#endif
    void SetGain(float);
    void SetMinDist(float);
    void SetMaxDist(float);
    void SetPriority(unsigned int);
    void SetLoopCount(int);
    void SetGainSendFaders(unsigned short);
    void SetPitchSendFaders(unsigned short);
    void SetGroup(unsigned int);
    void SetInterruptable(bool);
    void SetProbability(float);
#endif
    void SetPitch(float pitch);
    void SetPitchVar(float pitchVar);
private:
#ifdef FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
    unsigned char GainCode, PitchVarCode, PlaybackFlags, PitchSendFadersCode;
    short LoopCountCode;
    unsigned short GainSendFadersCode, PitchCode, PriorityCode, GroupCode, ProbabilityCode;
    unsigned short MinDistCode, MaxDistCode;
#else
    unsigned char GainCode;
    unsigned char PitchVarCode;
    unsigned char Unrecovered02[6];
    unsigned short PitchCode;
    unsigned char Unrecovered0a[10];
#endif
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CSoundPlayParameters)==20);
#endif
#endif
