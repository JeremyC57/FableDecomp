#ifndef FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#define FABLE_LIBPK_CSOUNDPLAYPARAMETERS_H
#if defined(FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31) || defined(FABLE_RETAIL_CPKVOICEPARAMS_STREAM_REQUEST) || defined(FABLE_RETAIL_CSOUNDPLAYPARAMETER_OVERRIDE) || defined(FABLE_RETAIL_DRIVER_START_EVENT)
#include "rebuild_abi.h"

// Descriptive: the 20-byte playback record receives the public LHA::CResourceOptions
// fields. The original private class and setter spellings have not been recovered.
struct CSoundPlayParameters {
    CSoundPlayParameters();
#ifdef FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
    void SetPitch(float pitch);
    void SetPitchVar(float pitchVar);
#endif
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
