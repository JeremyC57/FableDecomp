#ifndef FABLE_ENGINE_LHA_CATMOS_H
#define FABLE_ENGINE_LHA_CATMOS_H
// LHA::CAtmos -- one atmosphere of the sound library: a set of channels, each playing the drivers of one group of a sound bank. Interface only (class table 0x012B463C: slots 0 to 6 are
// _purecall, slot 7 the deleting destructor 0x00C2C710). Name, slot order, parameter lists and size 4: the LHA::CAtmos type records of FableWin.pdb and Ego_r.pdb, which agree.
// Implementation: CSoundAtmos (libpk/CSoundAtmos.h). LHA::CAtmosSystem (engine/LHA_CAtmosSystem.h) hands atmospheres out.
#include "engine/LHA_CAtmosSystem.h"                                    // CMixerConfiguration
namespace LHA {
class CBank;
class CChannel;
class CVector;
class CAtmos {
public:
    virtual void DeleteMe() = 0;                                                                              // slot 0
    virtual CChannel* NewChannel(CBank& bank, unsigned int group, float gain) = 0;                            // slot 1 (+0x04)
    virtual int Play(unsigned int, float, const CVector& position, bool, bool) = 0;                           // slot 2 (+0x08)
    virtual unsigned int GetChannelCount() = 0;                                                               // slot 3 (+0x0C)
    virtual CChannel* GetChannel(unsigned int index) = 0;                                                     // slot 4 (+0x10)
    virtual CMixerConfiguration* GetMixerConfiguration() = 0;                                                 // slot 5 (+0x14)
    virtual int AddToMapSystem(unsigned int, float, float, float, float, float) = 0;                          // slot 6 (+0x18)
    virtual ~CAtmos() { }                                                                                     // slot 7 (+0x1C): 0x00C2C700
};
}
#endif
