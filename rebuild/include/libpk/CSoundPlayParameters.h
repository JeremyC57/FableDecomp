#ifndef FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#define FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#ifdef FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#include "rebuild_abi.h"

// Descriptive: the 20-byte playback record receives the public LHA::CResourceOptions
// fields. The original private class and setter spellings have not been recovered.
class CSoundPlayParameters {
public:
    void SetPitch(float pitch);
    void SetPitchVar(float pitchVar);
private:
    unsigned char GainCode;
    unsigned char PitchVarCode;
    unsigned char Unrecovered02[6];
    unsigned short PitchCode;
    unsigned char Unrecovered0a[10];
};
FABLE_STATIC_ASSERT(sizeof(CSoundPlayParameters)==20);
#endif
#endif
