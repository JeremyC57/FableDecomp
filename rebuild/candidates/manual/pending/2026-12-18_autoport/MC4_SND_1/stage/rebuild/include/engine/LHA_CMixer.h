#ifndef FABLE_ENGINE_LHA_CMIXER_H
#define FABLE_ENGINE_LHA_CMIXER_H
// LHA::CMixer: the send-fader mixer LHA::CSystem::GetMixer (slot 7) returns. FableWin TPI (class LHA::CMixer, size 4): nine pure
// slots, no destructor; the order, names and parameter lists below.
namespace LHA {
class CMixer {
public:
    virtual void SetGainSendFader(unsigned int fader, float gain, float time) = 0;         // slot 0
    virtual float GetGainSendFader(unsigned int fader) = 0;                                // slot 1 (+0x04)
    virtual float GetInstantaneousGainSendFader(unsigned int fader) = 0;                   // slot 2 (+0x08)
    virtual unsigned int GetGainSendFaderCount() = 0;                                      // slot 3 (+0x0C)
    virtual void SetGainSendFaderName(unsigned int fader, const char* name) = 0;           // slot 4 (+0x10)
    virtual void SetPitchSendFader(unsigned int fader, float pitch) = 0;                   // slot 5 (+0x14)
    virtual float GetPitchSendFader(unsigned int fader) = 0;                               // slot 6 (+0x18)
    virtual unsigned int GetPitchSendFaderCount() = 0;                                     // slot 7 (+0x1C)
    virtual void SetPitchSendFaderName(unsigned int fader, const char* name) = 0;          // slot 8 (+0x20)
};
}
#endif
