#ifndef FABLE_LIBPK_LHA_CCHANNEL_H
#define FABLE_LIBPK_LHA_CCHANNEL_H
#ifdef FABLE_RETAIL_LHA_CCHANNEL_MIXER
#include "engine/LHA_CAtmosSystem.h"            // CMixerConfiguration
#endif
// LHA::CChannel -- interface of the sound library (class table 0x012B53A0, no RTTI). Name and slots: the LHA::CChannel type records
// of Ego_r.pdb and FableWin.pdb.
namespace LHA {
class CChannel {
public:
    virtual void  DeleteMe() = 0;
    virtual void  SetGain(float gain, float time) = 0;
#ifdef FABLE_RETAIL_LHA_CCHANNEL_MIXER
    // Opt-in (kit C_EVENT_LISTS_1): the type records of FableWin.pdb and Ego_r.pdb give the result as LHA::CMixerConfiguration*.
    virtual CMixerConfiguration* GetMixerConfiguration() = 0;
#else
    virtual void* GetMixerConfiguration() = 0;
#endif
    virtual ~CChannel() { }                        // 0x00C383A0
};
}
#endif
