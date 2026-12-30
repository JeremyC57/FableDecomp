#ifndef FABLE_LIBPK_CSOUNDPLAYER_H
#define FABLE_LIBPK_CSOUNDPLAYER_H
// The audio library's music system, the object behind LHA::CMusicSystem (class table 0x012B2A74, 13 slots; the base's is 0x012B2A40). Names and order of the
// virtual functions: the type record of LHA::CMusicSystem in FableWin.pdb. The class name and the other names are descriptive (libpk has no PDB, no RTTI).
#include "engine/LHA_CMusicSystem.h"
struct CSoundSystem;
struct CInstanceManager;
namespace LHA { class CInitialiseMusicOptions; }
class CSoundPlayer : public LHA::CMusicSystem {                                             // 0x18 bytes
public:
    CSoundPlayer(CSoundSystem* system, const LHA::CInitialiseMusicOptions& options, long flags);   // 0x00C16050
    virtual ~CSoundPlayer();                                                               // slot  0; 0x00C16130, deleting 0x00C162C0
    virtual void Play(const unsigned short* fileName, const LHA::CMusicPlayOptions& options);   // slot  1; 0x00C161A0
    virtual void Stop(unsigned int fadeOutMS);                                             // slot  2; 0x00C15CD0
    virtual void SetGlobalGain(float gain);                                                // slot  3; 0x00C15E30
    virtual void SetGlobalPitch(float pitch);                                              // slot  4; 0x00C15EA0
    virtual void SetGlobalPan(float pan);                                                  // slot  5; 0x00C15F10
    virtual EStatus GetEngineStatus(float& position);                                      // slot  6; 0x00C15D50
    virtual void SetOutputPCMBufferCount(unsigned int count);                              // slot  7; 0x00C15F30
    virtual void SetOutputPCMBufferSampleSize(unsigned int size);                          // slot  8; 0x00C15F60
    virtual void SetOutputPCMPreloadBufferCount(unsigned int count);                       // slot  9; 0x00C15F90
    virtual void SetDiskByteGranularity(unsigned int granularity);                         // slot 10; 0x00C15FC0
    virtual void SetDiskFrontBufferCount(unsigned int count);                              // slot 11; 0x00C15FF0
    virtual void SetDiskBackBufferCount(unsigned int count);                               // slot 12; 0x00C16020
    void Update();                                                                         // 0x00C15C70
    float GetGain();                                                                       // 0x00C15A70
    void UpdateGain();                                                                     // 0x00C15B90
    void UpdatePitch();                                                                    // 0x00C15C00
#ifdef FABLE_RETAIL_CSOUNDPLAYER_STOP_ALL        // opt-in, declarations only: what the sound system calls when it ends
    void StopAll();                                                                        // 0x00C15AA0
    bool IsFinished();                                                                     // 0x00C15B00
#endif
    CSoundSystem*     System;                                                              // +0x04
    CInstanceManager* Instances;                                                           // +0x08
    unsigned short    GainSendFaders;                                                      // +0x0C
    unsigned short    PitchSendFaders;                                                     // +0x0E
    float             Gain;                                                                // +0x10
    float             Pitch;                                                               // +0x14
};
#endif
