// Leaf: ?PlaySoundEvent@CSoundEmitterLH@@UAEKAAVCASoundBank@@ABVCCharString@@_NABVCSoundInit@@2@Z
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundEmitter.h"
#include "engine/CASoundBank.h"
#include "engine/CSoundInit.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
double __fastcall GFGetTime();                            // 0x009E1BC0 ?GFGetTime@@YINXZ

inline int __fastcall FindFirstSetBit(unsigned long mask, unsigned long numBytes)   // 0x00A3F860
{
    for (unsigned long i = 0; i < numBytes * 8; ++i)
        if (mask & (1 << i))
            return (int)i;
    return -1;
}

class CSampleQueryLH {                        // vtable 0x012B1A54, 0x14 bytes
public:
    virtual void v00();
    long        m_group;
    long        m_sample;
    const void* m_pName;
    void*       m_pBank;
    CSampleQueryLH(void* bank, const void* name);          // 0x00C08720
    ~CSampleQueryLH();                                     // 0x00C08780
};

class CSoundEventManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long PlayEvent(const CSampleQueryLH& query, const LHA::CEventPlayOptions& options);   // slot 16 (+0x40) (descriptive)
};

class CSoundSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual CSoundEventManager* GetEventManager();        // slot 6 (+0x18) 0x00C0A590 (descriptive)
};

class CSoundBankLH : public CASoundBank {
public:
    void* m_pSystem;                                      // +0x0C
    void* m_pBank;                                        // +0x10
    void* GetEngineBank() const { return m_pBank; }      // (descriptive)
};

class CSoundManagerLH : public CASoundManager {
public:
    CSoundSystem* m_pSoundSystem;                         // +0x40
    unsigned char _pad44[0x74 - 0x44];
    C3DVector     m_vector;                               // +0x74
};

class CSoundEmitterLH : public CASoundEmitter {
public:
    class CActiveSound : public CBaseClassNonCopyable {
    public:
        unsigned char _body[0x20];
        CActiveSound(long sampleID, CASoundBank& bank, const CCharString& name, float startTime, bool is3D, bool headRelative);   // 0x00AAB8B0
    };
    CSoundManagerLH*                           PManager;      // +0x04
    C3DVector                                  Position;      // +0x08
    std::list<CCountedPointer<CActiveSound> >  ActiveSounds;  // +0x14
    bool                                       Positional;    // +0x18
    bool                                       Playing;       // +0x19
    bool                                       Active;        // +0x1A
    long                                       EmitterID;     // +0x1C
    virtual unsigned long PlaySoundEvent(CASoundBank& bank, const CCharString& name, bool loop, const CSoundInit& init, bool attached);
};

unsigned long CSoundEmitterLH::PlaySoundEvent(CASoundBank& bank, const CCharString& name, bool loop, const CSoundInit& init, bool attached)
{
    if (!PManager->m_pSoundSystem || !PManager->SoundEnabled)
        return -1;
    LHA::CEventPlayOptions options;
    options.Pitch = init.Pitch;
    if (loop)
        options.Is3D = false;
    else
        options.Is3D = Positional;
    options.HeadRelative = attached;
    unsigned long bits = init.GainFaderBits;
    while (bits) {
        int bit = FindFirstSetBit(bits, 16);
        options.OverrideGainFaderSend(bit, true);
        bits ^= 1 << bit;
    }
    unsigned long pitchBits = init.PitchFaderBits;
    while (pitchBits) {
        int bit = FindFirstSetBit(bits, 16);   // as retail: the exhausted GAIN mask, not pitchBits (VC7.1 hoists the invariant call)
        options.OverridePitchFaderSend(bit, true);
        pitchBits ^= 1 << bit;
    }
    if (options.HeadRelative) {
        const C3DVector& head = PManager->m_vector;
        options.Pos.X = head.X;
        options.Pos.Y = head.Y;
        options.Pos.Z = head.Z;
    } else if (options.Is3D) {
        options.Pos.X = Position.X;
        options.Pos.Y = Position.Y;
        options.Pos.Z = Position.Z;
    }
    options.EmitterId = (init.OverrideID == -1) ? EmitterID : init.OverrideID;
    long handle = PManager->m_pSoundSystem->GetEventManager()->PlayEvent(CSampleQueryLH(static_cast<CSoundBankLH&>(bank).GetEngineBank(), name.GetAsCharArray()), options);
    if (handle >= 0)
        ActiveSounds.push_back(CCountedPointer<CActiveSound>(new CActiveSound(handle, bank, name, (float)GFGetTime(), options.Is3D, options.HeadRelative)));
    Playing = true;
    return handle;
}
