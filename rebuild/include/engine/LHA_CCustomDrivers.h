#ifndef FABLE_ENGINE_LHA_CCUSTOMDRIVERS_H
#define FABLE_ENGINE_LHA_CCUSTOMDRIVERS_H
#include "engine/LHA_CEventPlayOptions.h"

namespace LHA {
class C16BitDescriptor {
public:
    unsigned int NumChannels, ByteSize, ContainsRiffEncoding;
    unsigned int SampleRate, LoopStart, LoopLength;
};

class CDriver {
public:
    virtual int CalculateNumBytesToHold16BitData() = 0;
    virtual int SyncLoad16BitData(void*, unsigned int&, unsigned int&) = 0;
    virtual int GetNumChannels() = 0;
    virtual int GetSampleRate() = 0;
    virtual float GetApproxDurationInSecs() = 0;
};

class CCustomDrivers {
public:
    virtual CDriver* Add16BitDriver(void*, const C16BitDescriptor&, const CResourceOptions&) = 0;
    virtual int RemoveDriver(CDriver*) = 0;
};
}
#endif
