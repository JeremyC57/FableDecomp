#ifndef FABLE_ENGINE_CSOUNDEMITTERLH_H
#define FABLE_ENGINE_CSOUNDEMITTERLH_H
#if defined(FABLE_RETAIL_CSOUNDEMITTERLH_CLASS) && !defined(FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER)
#define FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER
#endif
#if defined(FABLE_RETAIL_CSOUNDEMITTERLH_CLASS) && !defined(FABLE_RETAIL_CASOUNDEMITTER_IMPLICIT_DTOR)
#define FABLE_RETAIL_CASOUNDEMITTER_IMPLICIT_DTOR
#endif
#include "engine/CASoundEmitter.h"
#include "engine/C3DVector.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CSoundManagerLH;
class CSoundAtmosLH;
class CSoundEmitterLH : public CASoundEmitter {           // vtable 0x0129E6EC
public:
    class CActiveSound : public CBaseClassNonCopyable {   // vtable 0x0129E67C, 0x24 bytes (descriptive members)
    public:
        long          State;                              // +0x04 (0 once started by PlaySample)
        long          SampleID;                           // +0x08 the libpk event handle (-1 once stopped)
        CASoundBank*  PBank;                              // +0x0C the bank PlaySample / PlaySoundEvent played from
        float         StartTime;                          // +0x10
        bool          Started;                            // +0x14
        bool          Stopping;                           // +0x15
        long          Sample;                             // +0x18 the sample index in that bank
        CCharString   Name;                               // +0x1C
        CSoundAtmosLH* PAtmos;                             // +0x20
        CActiveSound(long sampleID, CSoundAtmosLH* atmos, float startTime);   // 0x00AAB910
#ifdef FABLE_RETAIL_CSOUNDEMITTERLH_ACTIVESOUND_BANK_CTOR
        // Opt-in (row 0x00AAB850): the constructor for a sample of a bank; it stores the table 0x0129E67C. No source has its name or parameters (descriptive). Declaration only.
        CActiveSound(long sampleID, CASoundBank& bank, long sample, float startTime, bool started, bool stopping);   // 0x00AAB850
#endif
    };
#ifdef FABLE_RETAIL_CSOUNDEMITTERLH_REMOVEINACTIVESOUNDS_ONE
    // Opt-in (row 0x00AABCA0). No PDB covers the module: descriptive name. Declaration only.
    void RemoveInactiveSounds();                                                  // 0x00AABCA0
#endif
    CSoundManagerLH*                           PManager;      // +0x04
    C3DVector                                  Position;      // +0x08
    std::list<CCountedPointer<CActiveSound> >  ActiveSounds;  // +0x14
    bool                                       Positional;    // +0x18
    bool                                       Playing;       // +0x19
    bool                                       Active;        // +0x1A
    long                                       EmitterID;     // +0x1C
#ifdef FABLE_RETAIL_CSOUNDEMITTERLH_CLASS
    // Opt-in (kit C_SOUNDMGR_1): the constructors and the 25 slots of the class table 0x0129E6EC (RTTI .?AVCSoundEmitterLH@@ : CASoundEmitter),
    // read slot by slot in Fable.exe; names and parameters are those of the base (engine/CASoundEmitter.h).
    CSoundEmitterLH(CSoundManagerLH* manager);                                    // 0x00AAC530 the 2-D emitter
    CSoundEmitterLH(CSoundManagerLH* manager, const C3DVector& position);         // 0x00AAC580
    virtual ~CSoundEmitterLH();                                                   // slot  0 ??_G 0x00AACEA0, destructor 0x00AAC4F0
    virtual void Activate();                                                      // slot  1 0x00AABA00
    virtual void Deactivate();                                                    // slot  2 0x00AABA10
    virtual unsigned long PlaySample(CASoundBank& bank, long sample, bool loop, const CSoundInit& init, bool attached); // slot  3 0x00AABF60
    virtual unsigned long PlaySoundEvent(CASoundBank& bank, const CCharString& name, bool loop, const CSoundInit& init, bool attached); // slot  4 0x00AABD50
    virtual unsigned long PlayAtmos(const CCharString& name);                     // slot  5 0x00AAC1D0
    virtual void SetSpecificSamplePitch(unsigned long sampleID, float pitch);     // slot  6 0x00AABA20
    virtual void SetSpecificSampleVolume(unsigned long sampleID, float volume);   // slot  7 0x00AABA40
    virtual void StopSample(CASoundBank& bank, unsigned long sample);             // slot  8 0x00AAC340
    virtual void StopSpecificSample(unsigned long sampleID);                      // slot  9 0x00AAC400
    virtual void StopAllSamples();                                                // slot 10 0x00AAC2E0
    virtual void StopAllLoops();                                                  // slot 11 0x00AABA80
    virtual void StopAllCriteriaContainingString(const CCharString& text);        // slot 12 0x00AAC460
    virtual void ReleaseLoop(unsigned long sampleID);                             // slot 13 0x00AABB60
    virtual void Update();                                                        // slot 14 0x00AABD40
    virtual void SetPos(const C3DVector& position);                               // slot 15 0x00AABBB0
    virtual void MovePos(const C3DVector& position);                              // slot 16 0x00AAB9C0
    virtual const C3DVector GetPos() const;                                       // slot 17 0x00AABA60
    virtual bool Is3D() const;                                                    // slot 18 0x00AAB9D0
    virtual bool IsPlaying() const;                                               // slot 19 0x00AAB9E0
    virtual bool IsActive() const;                                                // slot 20 0x00AAB9F0
    virtual bool IsSpecificSampleLoadedAndPlaying(unsigned long sampleID) const;  // slot 21 0x00AABB00
    virtual bool IsSpecificSamplePlaying(unsigned long sampleID) const;           // slot 22 0x00AABAC0
    virtual bool IsSamplePlaying(const CASoundBank& bank, long sample) const;     // slot 23 0x00AABC50
    virtual void GetActiveSampleInfo(const CASoundBank& bank, long sample, std::vector<CActiveSoundInfo, std::allocator<CActiveSoundInfo> >& infos) const; // slot 24 0x00AAC5E0
#else
    virtual unsigned long PlayAtmos(const CCharString& name);
#ifdef FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS
    // Retail opt-in (MC4, 2026-12-19): the three flag getters, CASoundEmitter slots 18..20 (engine/CASoundEmitter.h names).
    virtual bool Is3D() const;                                // slot 18 0x00AAB9D0 (+0x18)
    virtual bool IsPlaying() const;                           // slot 19 0x00AAB9E0 (+0x19)
    virtual bool IsActive() const;                            // slot 20 0x00AAB9F0 (+0x1A)
#endif
#endif
};

FABLE_STATIC_ASSERT_AT(36, sizeof(CSoundEmitterLH::CActiveSound) == 0x24);
FABLE_STATIC_ASSERT_AT(37, offsetof(CSoundEmitterLH::CActiveSound, PAtmos) == 0x20);
#endif
