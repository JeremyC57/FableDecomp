#ifndef FABLE_ENGINE_CSOUNDMANAGERLH_H
#define FABLE_ENGINE_CSOUNDMANAGERLH_H
// CSoundManagerLH (agentC40, rows 0x00A3E520 / 0x00A3E830): the libpk-backed sound manager (vtable 0x0129D2C4, RTTI CSoundManagerLH :
// CASoundManager, base 0x40 bytes in retail). Its first own member is the libpk sound system at +0x40 (assigned by the constructor
// 0x00A3EF00 from the factory 0x00C096E0; read by every forwarder: `mov eax,[ecx+40h]`). The member name is descriptive (the sound
// module is in no PDB as a class). Overrides: the CASoundManager slot names (engine/CASoundManager.h). Declarations only; the later
// members (+0x44 the 2-D emitter, +0x48 ..) are not modelled yet.
#ifndef FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CASoundManager.h"
#include "libpk/CSoundSystem.h"
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_HEADPOSITION
#include "engine/C3DVector.h"
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
// Retail opt-in (MC4, 2026-12-19): the sound system at +0x40 as the LHA::CSystem interface it implements (FableWin TPI: slot 3
// GetAtmosSystem, 5 GetMusicSystem, 6 GetEngine, 7 GetMixer, 12 GetDebugSystem; the libpk getters 0x00C0A570 / 0x00C0A580 are landed
// as CSoundSystem::GetMusicSystem / GetAtmosSystem), the 2-D emitter (+0x44) and receiver (+0x48) the constructor 0x00A3EF00 builds,
// and the forwarding overrides of the CASoundManager slots (engine/CASoundManager.h names). Not with the ATMOS_MAPS / HEADPOSITION views.
#if defined(FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS) || defined(FABLE_RETAIL_CSOUNDMANAGERLH_HEADPOSITION)
#error FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM models +0x44 / +0x48 itself
#endif
#ifndef FABLE_RETAIL_LHA_CENGINE_INTERFACE
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#endif
#ifndef FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR
#define FABLE_RETAIL_LHA_CINITIALISEATMOSOPTIONS_CTOR
#endif
#include "engine/LHA_CSystem.h"
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CMusicSystem.h"
#include "engine/LHA_CAtmosSystem.h"
#include "engine/LHA_CMixer.h"
#include "engine/LHA_CDebugSystem.h"
#include "engine/CReverbParameters.h"
#include "engine/LHA_CGameMap.h"
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#include "engine/CVectorMap.h"
#include "fable_string.h"
// The pair-key constructor is a separate original STLport COMDAT at 0076DD40.
#ifdef FABLE_RETAIL_ATMOS_CHANNEL_KEY_CONSTRUCTOR
namespace std {
template<> pair<CCharString,CCharString>::pair(const CCharString& a,const CCharString& b);
}
#endif
#ifdef FABLE_RETAIL_ATMOS_CHANNEL_KEY_COMPARE
namespace std {
template<> bool __cdecl operator<(const pair<CCharString,CCharString>& left,
                                   const pair<CCharString,CCharString>& right);
}
#endif
// The first map holds channels returned by an atmos object. The second map owns
// atmos objects returned by the audio factory. These interface names describe
// their measured roles in NewAtmos and NewChannel.
class C3DVector;
class CSoundAtmosChannelLH {
public:
    virtual void Release();
    virtual void SetGain(float gain,float time);
};
class CSoundAtmosChannelSet {
public:
    virtual void SetChannel(long channel, bool on);
};
class CSoundAtmosLH {
public:
    virtual void Release();
    virtual CSoundAtmosChannelLH* NewChannel(void* bank, long sample, float gain);
    virtual long Play(long emitter, float gain, const C3DVector* position, long flags, long mode);
    virtual void Slot3();
    virtual void Slot4();
    virtual CSoundAtmosChannelSet* GetChannelSet();
    virtual long AddToMap(long index, float b, float c, long zero, float fade, float a);
};
class CSoundAtmosFactory {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual CSoundAtmosLH* NewAtmos();
};
#endif
class CSoundManagerLH : public CASoundManager {
public:
    virtual void StopMusic(unsigned long fadeOutMS);                                      // slot 18 0x00A3E520
    virtual void SetMonitorAllowedPostStopTailDurationMS(unsigned long duration);         // slot 35 0x00A3E830
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
    virtual bool NewAtmos(const CCharString& name, long groupMask);
    virtual bool NewChannel(const CCharString& atmosName, const CCharString& channelName,
                            long bank, long sample, float gain);
    CSoundAtmosLH* FindByName(const CCharString& name);
    CSoundAtmosChannelLH* FindByNamePair(const CCharString& atmosName,const CCharString& channelName);
    virtual bool AddAtmos2Map(const CCharString& name,long index,float a,float b,float c);
    virtual bool SetChannelGain(const CCharString& atmosName,const CCharString& channelName,float gain,float time);
    virtual void DeleteAllAtmoses();
    typedef CVectorMap<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> AtmosChannelMap;
    typedef CVectorMap<CCharString, CSoundAtmosLH*> AtmosMapByName;
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_CREATESOUNDBANK   // opt-in (row 0x00A3E430)
    virtual CASoundBank* CreateSoundBank(const CWideString& fileName);                    // slot  1 0x00A3E430
#endif
    virtual CASoundEmitter& Get2DEmitter();                                               // slot  9 0x00A3E3A0
    virtual CASoundReceiver& GetReceiver();                                               // slot 11 0x00A3E3B0
    virtual void SetOutputPCMBufferCount(unsigned long count);                            // slot 19 0x00A3E560
    virtual void SetOutputPCMBufferSampleSize(unsigned long size);                        // slot 20 0x00A3E580
    virtual void SetOutputPCMPreloadBufferCount(unsigned long count);                     // slot 21 0x00A3E5A0
    virtual void SetDiskByteGranularity(unsigned long granularity);                       // slot 22 0x00A3E5C0
    virtual void SetDiskFrontBufferCount(unsigned long count);                            // slot 23 0x00A3E5E0
    virtual void SetDiskBackBufferCount(unsigned long count);                             // slot 24 0x00A3E600
    virtual void SetAtmosMapBlendTime(float time);                                        // slot 25 0x00A3E620
    virtual void SetDistanceModelRolloff(float rolloff);                                  // slot 26 0x00A3E640
    virtual void SetAtmosSFXDampingDistance(float distance);                              // slot 27 0x00A3E660
    virtual void SetAtmosSFXDampingWeight(float weight);                                  // slot 28 0x00A3E680
    virtual void SetReverbParameters(const CReverbParameters& parameters);                // slot 29 0x00A3E6A0
    virtual void SetReverbLevel(float level, float time);                                 // slot 30 0x00A3E760
    virtual void SetReverbTailWaitTimeMS(float time);                                     // slot 31 0x00A3E780
    virtual void SetReverbFadeUpTimeMS(float time);                                       // slot 32 0x00A3E7A0
    virtual void SetReverbFadeDownTimeMS(float time);                                     // slot 33 0x00A3E7C0
    virtual void SetHRTFHemisphereMirroring(bool mirroring);                              // slot 34 0x00A3E7E0
    virtual void InitAtmos(CAtmosMap* map, float dampingWeight, float dampingDistance, long groupMask); // slot 36 0x00A3E850
    virtual void StopAllAtmos();                                                          // slot 42 0x00A3E920
    virtual void SendLibCommand(const CCharString& command);                              // slot 43 0x00A3EAE0
    virtual void SetPlatform2DGain(float gain);                                           // slot 44 0x00A3E540
    virtual void SetPitchFader(unsigned long groupMask, float pitch);                     // slot 45 0x00A3E980
    virtual void SetGainFader(unsigned long groupMask, float gain, float fadeTime);       // slot 46 0x00A3E9D0
    virtual float GetGainFader(unsigned long groupMask);                                  // slot 47 0x00A3EA20
    virtual float GetInstantGainFader(unsigned long groupMask);                           // slot 48 0x00A3EA80
    LHA::CSystem* SoundSystem;                                           // +0x40 (descriptive)
    CASoundEmitter* Emitter2D;                                           // +0x44 the 2-D CSoundEmitterLH (descriptive)
    CASoundReceiver* Receiver;                                           // +0x48 the CSoundReceiverLH (descriptive)
#else
    CSoundSystem* SoundSystem;                                           // +0x40 (descriptive)
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
    unsigned char Unmodelled44[0x54 - 0x44];
    AtmosChannelMap AtmosChannels;
    AtmosMapByName Atmoses;
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_HEADPOSITION
    // Nested opt-in (audit of hand3c2 row 0x00AABF60 CSoundEmitterLH::PlaySample): the listener (head) position the head-relative emitters
    // play at (0x00AAC072 `mov ecx,[eax+74h]`, then +4 / +8); +0x44..+0x73 not modelled. Descriptive name.
#ifndef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
    unsigned char UnmodelledMembers44[0x74 - 0x44];
#endif                      // +0x44
    C3DVector     HeadPosition;                                          // +0x74 (descriptive)
#endif
};
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
// The game's LHA::CGameMap (RTTI .?AVCGameMapInterface@@, vtable 0x0129D288, 8 bytes): InitAtmos / StopAllAtmos build one with an
// inline constructor around the caller's CASoundManager::CAtmosMap (or none). Slots: 0x00A3F8B0 / 0x00A3F900 (landed rows).
class CGameMapInterface : public LHA::CGameMap {
public:
    CGameMapInterface(CASoundManager::CAtmosMap* map) : Map(map) {}
    virtual float GetHeightAt(float x, float y);                         // slot 0 0x00A3F8B0
    virtual unsigned int GetAtmosphereIndexAt(float x, float y);         // slot 1 0x00A3F900
    CASoundManager::CAtmosMap* Map;                                      // +0x04 (descriptive)
};
#endif
FABLE_STATIC_ASSERT_AT(21, offsetof(CSoundManagerLH, SoundSystem) == 0x40);
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_LHA_SYSTEM
FABLE_STATIC_ASSERT_AT(164, offsetof(CSoundManagerLH, Receiver) == 0x48);
#endif
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
FABLE_STATIC_ASSERT_AT(98, offsetof(CSoundManagerLH, AtmosChannels) == 0x54);
FABLE_STATIC_ASSERT_AT(99, offsetof(CSoundManagerLH, Atmoses) == 0x64);
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_HEADPOSITION
FABLE_STATIC_ASSERT_AT(101, offsetof(CSoundManagerLH, HeadPosition) == 0x74);
#endif
#endif
#endif
