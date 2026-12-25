#ifndef FABLE_ENGINE_LHA_CMUSICSYSTEM_H
#define FABLE_ENGINE_LHA_CMUSICSYSTEM_H
// LHA::CMusicSystem: the music interface LHA::CSystem::GetMusicSystem (slot 5) returns. FableWin TPI (class LHA::CMusicSystem, size 4):
// the slot order, names and parameter lists below; slot 0 the virtual destructor. The libpk implementation is the table 0x012B2A74
// (landed CSoundPlayer::Stop 0x00C15CD0, ::SetOutputPCMBufferCount 0x00C15F30 .. at slots 2 and 7..12).
namespace LHA {
class CMusicPlayOptions;
#ifdef FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS
// Opt-in (off by default): the layout, member names of Ego_r.pdb. SeekType is an enumeration there; the call takes it as a word.
class CMusicPlayOptions {                                                                  // 0x18 bytes
public:
    float        SeekOffset;                                                               // +0x00
    unsigned int SeekType;                                                                 // +0x04
    float        BalanceGain;                                                              // +0x08
    int          LoopCount;                                                                // +0x0C
    unsigned int FadeIn;                                                                   // +0x10
    unsigned int FadeOut;                                                                  // +0x14
};
#endif
class CMusicSystem {
public:
    enum EStatus { E_STATUS_STOPPED, E_STATUS_PRIMING, E_STATUS_PLAYING };
    virtual ~CMusicSystem() {}                                                             // slot  0
    virtual void Play(const unsigned short* fileName, const CMusicPlayOptions& options) = 0; // slot  1 (+0x04)
    virtual void Stop(unsigned int fadeOutMS) = 0;                                         // slot  2 (+0x08)
    virtual void SetGlobalGain(float gain) = 0;                                            // slot  3 (+0x0C)
    virtual void SetGlobalPitch(float pitch) = 0;                                          // slot  4 (+0x10)
    virtual void SetGlobalPan(float pan) = 0;                                              // slot  5 (+0x14)
    virtual EStatus GetEngineStatus(float& position) = 0;                            // slot  6 (+0x18)
    virtual void SetOutputPCMBufferCount(unsigned int count) = 0;                          // slot  7 (+0x1C)
    virtual void SetOutputPCMBufferSampleSize(unsigned int size) = 0;                      // slot  8 (+0x20)
    virtual void SetOutputPCMPreloadBufferCount(unsigned int count) = 0;                   // slot  9 (+0x24)
    virtual void SetDiskByteGranularity(unsigned int granularity) = 0;                     // slot 10 (+0x28)
    virtual void SetDiskFrontBufferCount(unsigned int count) = 0;                          // slot 11 (+0x2C)
    virtual void SetDiskBackBufferCount(unsigned int count) = 0;                           // slot 12 (+0x30)
};
}
#endif
