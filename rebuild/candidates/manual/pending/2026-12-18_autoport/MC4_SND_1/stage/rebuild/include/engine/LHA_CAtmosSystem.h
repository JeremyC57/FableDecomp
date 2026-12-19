#ifndef FABLE_ENGINE_LHA_CATMOSSYSTEM_H
#define FABLE_ENGINE_LHA_CATMOSSYSTEM_H
// LHA::CAtmosSystem: the atmosphere interface LHA::CSystem::GetAtmosSystem (slot 3) returns. FableWin TPI (class LHA::CAtmosSystem,
// size 4): the slot order, names and parameter lists below (17 pure slots, then the virtual destructor at slot 17). The libpk
// implementation is the table 0x012B29F8 (landed PKCDeferredBank::SetMapBlendTime 0x00C14820 .. at slots 7..9).
namespace LHA {
class CMixerConfiguration;
class CAtmos;
class CAtmosSystem {
public:
    virtual void UpdateMaps() = 0;                                                         // slot  0
    virtual void MuteMaps(bool mute) = 0;                                                  // slot  1 (+0x04)
    virtual void FreezeMaps(bool freeze) = 0;                                              // slot  2 (+0x08)
    virtual void SetMapSFXRangeOverrides(bool overrides) = 0;                              // slot  3 (+0x0C)
    virtual void SetMapHandleGain(unsigned int handle, float gain) = 0;                    // slot  4 (+0x10)
    virtual bool IsMapHandleActive(unsigned int handle) = 0;                               // slot  5 (+0x14)
    virtual void RemoveMapHandle(unsigned int handle) = 0;                                 // slot  6 (+0x18)
    virtual void SetMapBlendTime(float time) = 0;                                          // slot  7 (+0x1C)
    virtual void SetSFXDampingDistance(float distance) = 0;                                // slot  8 (+0x20)
    virtual void SetSFXDampingWeight(float weight) = 0;                                    // slot  9 (+0x24)
    virtual void DeleteMe() = 0;                                                           // slot 10 (+0x28)
    virtual CMixerConfiguration* GetGeneralMixerConfiguration() = 0;                       // slot 11 (+0x2C)
    virtual CMixerConfiguration* GetAmbientMixerConfiguration() = 0;                       // slot 12 (+0x30)
    virtual CMixerConfiguration* GetSFXMixerConfiguration() = 0;                           // slot 13 (+0x34)
    virtual CAtmos* NewAtmos() = 0;                                                        // slot 14 (+0x38)
    virtual unsigned int GetAtmosCount() = 0;                                              // slot 15 (+0x3C)
    virtual CAtmos* GetAtmos(unsigned int index) = 0;                                      // slot 16 (+0x40)
    virtual ~CAtmosSystem() {}                                                             // slot 17 (+0x44)
};
// FableWin TPI (class LHA::CMixerConfiguration, size 4).
class CMixerConfiguration {
public:
    virtual void SetGainFaderSend(unsigned int fader, bool on) = 0;                        // slot  0
    virtual void SetPitchFaderSend(unsigned int fader, bool on) = 0;                       // slot  1 (+0x04)
    virtual ~CMixerConfiguration() {}                                                      // slot  2 (+0x08)
};
}
#endif
