#ifndef FABLE_ENGINE_CSOUNDMANAGERLHCLASS_H
#define FABLE_ENGINE_CSOUNDMANAGERLHCLASS_H
// CSoundManagerLH, the whole class: reached through engine/CSoundManagerLH.h with FABLE_RETAIL_CSOUNDMANAGERLH_CLASS. RTTI .?AVCSoundManagerLH@@ :
// CASoundManager; class table 0x0129D2C4, 54 slots, 0x80 bytes. The class is in no PDB of the game: slots 1 to 53 are the functions of the base in
// the base's order (names: engine/CASoundManager.h, from the public symbols of the Anniversary PDB), read slot by slot in Fable.exe.
// The library side is the public interface LHA::CSystem (FableWin.pdb, Ego_r.pdb). Member names are descriptive.
#define FABLE_RETAIL_CASOUNDMANAGER_CTOR
#ifndef FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#endif
#ifndef FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#endif
#ifndef FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33
#define FABLE_RETAIL_SOUND_METADATA_WRITE_PASS33
#endif
#ifndef FABLE_RETAIL_CASOUNDEMITTER_IMPLICIT_DTOR
#define FABLE_RETAIL_CASOUNDEMITTER_IMPLICIT_DTOR
#endif
#ifndef FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER
#define FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER
#endif
#include "engine/CASoundManager.h"
#include "engine/C3DVector.h"
#include "engine/CSoundManagerInit.h"
#include "engine/CVectorMap.h"
#include "engine/LHA_CSystem.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CSoundAtmosChannelLH;
class CSoundAtmosLH;
class CSoundReceiverLH;
class CSoundManagerLH : public CASoundManager {
public:
    CSoundManagerLH(const CSoundManagerInit& init, bool exclusive);                                 // 0x00A3EF00
    virtual ~CSoundManagerLH();                                                                     // slot  0 0x00A41A50
    virtual CASoundBank* CreateSoundBank(const CWideString& fileName);                              // slot  1 0x00A3E430
    virtual void SetEnableAtmos(bool enable);                                                       // slot  2 0x00A3E3E0
    virtual void Update();                                                                          // slot  3 0x00A3EB20
    virtual CASoundEmitter* Create3DEmitter(const C3DVector& position);                             // slot  4 0x00A3ECB0
    virtual void DestroyPEmitter(CASoundEmitter* emitter);                                          // slot  5 0x00A3EB60
    virtual bool CanAllocateEmitter();                                                              // slot  6 0x00A3EC70
    virtual void SetOutputConfigurationToHeadphones(bool headphones);                               // slot  7 0x00A3E350
    virtual bool IsOutputConfigurationSetToHeadphones();                                            // slot  8 0x00A3E380
    virtual CASoundEmitter& Get2DEmitter();                                                         // slot  9 0x00A3E3A0
    virtual unsigned long GetNoFreeEmitters() const;                                                // slot 10 0x00A3EC90
    virtual CASoundReceiver& GetReceiver();                                                         // slot 11 0x00A3E3B0
                                                                             // slot 12 is CASoundManager's (0x00993690)
                                                                             // slot 13 is CASoundManager's (0x009936A0)
    virtual void StopSound(unsigned long sampleID);                                                 // slot 14 0x00A3EBF0
    virtual bool IsSoundPlaying(unsigned long sampleID) const;                                      // slot 15 0x00A3EC30
    virtual void StopAllSounds();                                                                   // slot 16 0x00A3EBC0
    virtual void PlayMusic(const CWideString& fileName, unsigned long fadeOutMS, unsigned long fadeInMS, float gain, float offset, long loopCount); // slot 17 0x00A3E4B0
    virtual void StopMusic(unsigned long fadeOutMS);                                                // slot 18 0x00A3E520
    virtual void SetOutputPCMBufferCount(unsigned long count);                                      // slot 19 0x00A3E560
    virtual void SetOutputPCMBufferSampleSize(unsigned long size);                                  // slot 20 0x00A3E580
    virtual void SetOutputPCMPreloadBufferCount(unsigned long count);                               // slot 21 0x00A3E5A0
    virtual void SetDiskByteGranularity(unsigned long granularity);                                 // slot 22 0x00A3E5C0
    virtual void SetDiskFrontBufferCount(unsigned long count);                                      // slot 23 0x00A3E5E0
    virtual void SetDiskBackBufferCount(unsigned long count);                                       // slot 24 0x00A3E600
    virtual void SetAtmosMapBlendTime(float time);                                                  // slot 25 0x00A3E620
    virtual void SetDistanceModelRolloff(float rolloff);                                            // slot 26 0x00A3E640
    virtual void SetAtmosSFXDampingDistance(float distance);                                        // slot 27 0x00A3E660
    virtual void SetAtmosSFXDampingWeight(float weight);                                            // slot 28 0x00A3E680
    virtual void SetReverbParameters(const CReverbParameters& parameters);                          // slot 29 0x00A3E6A0
    virtual void SetReverbLevel(float level, float time);                                           // slot 30 0x00A3E760
    virtual void SetReverbTailWaitTimeMS(float time);                                               // slot 31 0x00A3E780
    virtual void SetReverbFadeUpTimeMS(float time);                                                 // slot 32 0x00A3E7A0
    virtual void SetReverbFadeDownTimeMS(float time);                                               // slot 33 0x00A3E7C0
    virtual void SetHRTFHemisphereMirroring(bool mirroring);                                        // slot 34 0x00A3E7E0
    virtual void SetMonitorAllowedPostStopTailDurationMS(unsigned long duration);                   // slot 35 0x00A3E830
    virtual void InitAtmos(CAtmosMap* map, float dampingWeight, float dampingDistance, long groupMask); // slot 36 0x00A3E850
    virtual bool NewAtmos(const CCharString& name, long groupMask);                                 // slot 37 0x00A3F140
    virtual bool AddAtmos2Map(const CCharString& name, long index, float a, float b, float c);      // slot 38 0x00A3ED90
    virtual bool NewChannel(const CCharString& atmosName, const CCharString& channelName, long sample, long a, float b); // slot 39 0x00A3F250
    virtual bool SetChannelGain(const CCharString& atmosName, const CCharString& channelName, float gain, float time); // slot 40 0x00A3EED0
    virtual void DeleteAllAtmoses();                                                                // slot 41 0x00A3F340
    virtual void StopAllAtmos();                                                                    // slot 42 0x00A3E920
    virtual void SendLibCommand(const CCharString& command);                                        // slot 43 0x00A3EAE0
    virtual void SetPlatform2DGain(float gain);                                                     // slot 44 0x00A3E540
    virtual void SetPitchFader(unsigned long groupMask, float pitch);                               // slot 45 0x00A3E980
    virtual void SetGainFader(unsigned long groupMask, float gain, float fadeTime);                 // slot 46 0x00A3E9D0
    virtual float GetGainFader(unsigned long groupMask);                                            // slot 47 0x00A3EA20
    virtual float GetInstantGainFader(unsigned long groupMask);                                     // slot 48 0x00A3EA80
    virtual bool GetMusicOffset(float& offset);                                                     // slot 49 0x00A3E480
    virtual void FreezeAtmosMaps(bool freeze);                                                      // slot 50 0x00A3E3C0
    virtual bool ExtractMetaData(const CWideString& fileName, CBinaryFileDataWriter* writer);       // slot 51 0x00A3E800
    virtual void SetHeadRelativePosition(const C3DVector& position);                                // slot 52 0x00A41800
    virtual void SetHeadroomBits(unsigned long bits);                                               // slot 53 0x00A3E330
    long AllocateSampleID();                                                                        // 0x00A3E420
private:
    LHA::CSystem* SoundSystem;                                                                      // +0x40
    CASoundEmitter* Emitter2D;                                                                      // +0x44 the 2-D CSoundEmitterLH
    CSoundReceiverLH* Receiver;                                                                     // +0x48
    std::list<CASoundEmitter*> Emitters;                                                            // +0x4C the 3-D emitters
    long NextSampleID;                                                                              // +0x50
    CVectorMap<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> AtmosChannels;           // +0x54
    CVectorMap<CCharString, CSoundAtmosLH*> Atmoses;                                                // +0x64
    C3DVector HeadPosition;                                                                         // +0x74
};
FABLE_STATIC_ASSERT(sizeof(CSoundManagerLH) == 0x80);
#endif
