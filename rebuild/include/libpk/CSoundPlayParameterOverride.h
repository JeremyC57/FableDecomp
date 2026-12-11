#ifndef FABLE_LIBPK_CSOUNDPLAYPARAMETEROVERRIDE_H
#define FABLE_LIBPK_CSOUNDPLAYPARAMETEROVERRIDE_H
#include "libpk/CSoundPlayParameters.h"

class CSoundPlayParameterOverride {
public:
    CSoundPlayParameterOverride();
    void SetGain(float value);
    void SetPitch(float value);
    void SetPitchVar(float value);
    void SetProbability(float value);
    void SetLoopCount(int value);
    void SetInterruptable(bool value);
    void SetMinDist(float value);
    void SetMaxDist(float value);
    void SetPriority(unsigned int value);
    void SetGroup(unsigned int value);
    void SetGainSendFaders(unsigned short mask, unsigned short value);
    void SetPitchSendFaders(unsigned short mask, unsigned short value);
    unsigned short GetGainSendFaders(unsigned short original) const;
    void MergeGainSendFaders(unsigned short mask, unsigned short value);
    void MergePitchSendFaders(unsigned short mask, unsigned short value);
    void ApplyTo(CSoundPlayParameters& params) const;
    unsigned long WhichParams;
    unsigned short WhichGainSendFaders, WhichPitchSendFaders;
    CSoundPlayParameters Params;
};
FABLE_STATIC_ASSERT(sizeof(CSoundPlayParameterOverride)==28);
#endif
