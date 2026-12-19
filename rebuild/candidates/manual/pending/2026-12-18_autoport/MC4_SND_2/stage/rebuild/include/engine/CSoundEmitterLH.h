#ifndef FABLE_ENGINE_CSOUNDEMITTERLH_H
#define FABLE_ENGINE_CSOUNDEMITTERLH_H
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
    };
    CSoundManagerLH*                           PManager;      // +0x04
    C3DVector                                  Position;      // +0x08
    std::list<CCountedPointer<CActiveSound> >  ActiveSounds;  // +0x14
    bool                                       Positional;    // +0x18
    bool                                       Playing;       // +0x19
    bool                                       Active;        // +0x1A
    long                                       EmitterID;     // +0x1C
    virtual unsigned long PlayAtmos(const CCharString& name);
#ifdef FABLE_RETAIL_CSOUNDEMITTERLH_FLAG_GETTERS
    // Retail opt-in (MC4, 2026-12-19): the three flag getters, CASoundEmitter slots 18..20 (engine/CASoundEmitter.h names).
    virtual bool Is3D() const;                                // slot 18 0x00AAB9D0 (+0x18)
    virtual bool IsPlaying() const;                           // slot 19 0x00AAB9E0 (+0x19)
    virtual bool IsActive() const;                            // slot 20 0x00AAB9F0 (+0x1A)
#endif
};

FABLE_STATIC_ASSERT_AT(36, sizeof(CSoundEmitterLH::CActiveSound) == 0x24);
FABLE_STATIC_ASSERT_AT(37, offsetof(CSoundEmitterLH::CActiveSound, PAtmos) == 0x20);
#endif
