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
    CSoundSystem* SoundSystem;                                           // +0x40 (descriptive)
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
FABLE_STATIC_ASSERT_AT(21, offsetof(CSoundManagerLH, SoundSystem) == 0x40);
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
FABLE_STATIC_ASSERT(offsetof(CSoundManagerLH, AtmosChannels) == 0x54);
FABLE_STATIC_ASSERT(offsetof(CSoundManagerLH, Atmoses) == 0x64);
#ifdef FABLE_RETAIL_CSOUNDMANAGERLH_HEADPOSITION
FABLE_STATIC_ASSERT(offsetof(CSoundManagerLH, HeadPosition) == 0x74);
#endif
#endif
#endif
