#ifndef FABLE_LIBPK_LHA_CCHANNEL_H
#define FABLE_LIBPK_LHA_CCHANNEL_H
// LHA::CChannel -- interface of the sound library (class table 0x012B53A0, no RTTI). Name and slots: the LHA::CChannel type records
// of Ego_r.pdb and FableWin.pdb.
namespace LHA {
class CChannel {
public:
    virtual void  DeleteMe() = 0;
    virtual void  SetGain(float gain, float time) = 0;
    virtual void* GetMixerConfiguration() = 0;
    virtual ~CChannel() { }                        // 0x00C383A0
};
}
#endif
