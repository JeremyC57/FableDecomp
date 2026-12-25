// CTCBulletTime::~CTCBulletTime() -- end the slowdown and the looping sound, remove the screen filter (and, unless a cutscene cancelled it, play the def's end sound), kill the looping particle effect, then the members and the CTCBase base
// Leaf: ??1CTCBulletTime@@UAE@XZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail 0x0079D110, 444 bytes (plain `ret`), vtable 0x0126C49C.
// Callees: CTCBase::GetWorld @ 0x00686A70, bullet-time manager RemoveBulletTimeSlowdown @ 0x004C6140 (world +0x68),
// LowerBound @ 0x0040F020 (inlined GetInterface, sound emitter 0x10), StopSample @ 0x0066ADD0, CEnvironmentSpellEffectInterpolator::ScreenFilterFadeOut @ 0x006B83F0,
// CDefStringTable::GetString(long) @ 0x009D49B0 on GDefStringTable 0x013CA828, CTCBulletTime::PlaySoundW @ 0x0079CE80
// (retail passes the CCharString's address), ~CCharString @ 0x0099EAE0, CBaseIntelligentPointer GetPItem 0x00A01B50 /
// ctor 0x00A01B10 / SetPItem 0x00A01B90 / dtor 0x00A01C10, CParticleEmitter::Kill @ 0x00AEE8C0, ~CBaseClass @ 0x0099A2E0,
// CTCBase::~CTCBase @ 0x00686830.
// Layout: engine/CTCBulletTime.h offsets (its opaque member arrays carry no destructors, so the members are re-typed here):
// DisplacementEffectPrimitive +0x18, PDef +0x20, m_tpLoopingEffect +0x30, LoopSound +0x38, PItemRemoved +0x3c,
// HitCreatureBlur +0x44, ScreenFilterKey +0x50, CutSceneCancel +0x56.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CDefStringTable { public:
    CCharString GetString(long id) const;             // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)        // 0x013CA828
struct CTCBaseInterface;
class CTCBase;

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

namespace NParticleEngine {
class CParticleEmitter { public:
    unsigned char _pad00[0x40];
    unsigned short Flags40 : 5;
    unsigned short Dead : 1;                    // +0x40 bit 5
    unsigned short Flags40High : 10;
    bool IsDead() const { return Dead; }
    void Kill();                                // 0x00AEE8C0
};
}
class CThingRef;
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        T* item = other.GetPItem();
        SetPItem(item);
        return *this;
    }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
// Fidelity: scaffolding, not retail. The constructor and the deleting destructor of this pointer class compiled for size, as their homes 0x00655318 and 0x006548A5 are.
// The functions below still expand the constructor and the destructor.
#pragma optimize("s", on)
template <> inline CIntelligentPointer<NParticleEngine::CParticleEmitter>::CIntelligentPointer(NParticleEngine::CParticleEmitter* item) : CBaseIntelligentPointer() { SetPItem(item); }
FABLE_STATIC_ASSERT(sizeof(CIntelligentPointer<NParticleEngine::CParticleEmitter>) == 8);
#pragma optimize("", on)
// NF122 (2026-11-20, q6936): 0x006B83F0 is CEnvironmentSpellEffectInterpolator::ScreenFilterFadeOut(float time, void* handle)
//   (Ego_r.pdb 0x006F4390 + FableWin.pdb 0x0246D190; CGameScriptInterface::ScreenFilterFadeOut 0x00890200 jumps there), declared by
//   engine/CEnvironmentSpellEffectInterpolator.h (FADEOUT); was the descriptive CEnvironmentSpellEffects::RemoveFilter_006b83f0(long, void*).
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_FADEOUT
#include "engine/CEnvironmentSpellEffectInterpolator.h"
class CEnvironment { public:
    unsigned char _pad00[0x1964];
    CEnvironmentSpellEffectInterpolator* SpellEffects;     // +0x1964
};
class CBulletTimeManager { public:
    // NF108 (2026-11-19, q5099): Ego_r.pdb 0x004C8B80 + FableWin.pdb 0x01D28090 ?RemoveBulletTimeSlowdownMultiplier@CBulletTimeManager@@QAEXPAX@Z
    //   (the key is the caller's `this` as void*; was RemoveBulletTimeSlowdown(unsigned long)).
    void RemoveBulletTimeSlowdownMultiplier(void* key);   // 0x004C6140
};
class CWorld { public:
    unsigned char _pad00[0x18];
    CEnvironment* PEnvironment;                 // +0x18
    unsigned char _pad1c[0x68 - 0x1c];
    CBulletTimeManager* PBulletTimeManager;     // +0x68
    void RemoveBulletTimeSlowdownMultiplier(void* key) { PBulletTimeManager->RemoveBulletTimeSlowdownMultiplier(key); }
};
struct CTCSoundEmitter {
};
class CEnginePrimitiveHandle;
class CEnginePersistentPrimitiveBase {
public:
    virtual void v000();
    virtual void Destroy();                     // slot 1
    virtual void v002();
    virtual void OnLastHandleReleased(CEnginePrimitiveHandle* handle);  // slot 3
    long RefCount;                              // +0x04
    void Release() { if (--RefCount == 0) Destroy(); }
};
class CIVCountedPointer {
public:
    CEnginePersistentPrimitiveBase* Object;
    CEnginePersistentPrimitiveBase* operator->() const { return Object; }
    bool IsUnique() const { return Object != 0 && Object->RefCount == 1; }
    FABLE_FORCEINLINE void ReleaseRef() { if (Object) { Object->Release(); Object = 0; } }
    FABLE_FORCEINLINE CIVCountedPointer& operator=(int) { ReleaseRef(); Object = 0; return *this; }
    FABLE_FORCEINLINE ~CIVCountedPointer() { ReleaseRef(); }
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CEnginePrimitiveHandle : public CBaseClass {      // vtable 0x0122F598
public:
    CIVCountedPointer Data;                     // +0x04
    FABLE_FORCEINLINE void Clear()
    {
        if (Data.IsUnique())
            Data->OnLastHandleReleased(this);
        Data = 0;
    }
    FABLE_FORCEINLINE ~CEnginePrimitiveHandle() { Clear(); }
};
class CSpecialAbilitiesBulletTimeDef { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long RefCount;                              // +0x04
    unsigned char _pad08[0xd0 - 0x08];
    long EndSoundStringID;                      // +0xd0
    unsigned char _padd4[0x188 - 0xd4];
    float ScreenFilterFadeOutSecs;              // +0x188 (Ego_r CSpecialAbilitiesBulletTimeDef member; retail offset)
    void Release() { if (--RefCount == 0) Destroy(); }
};
struct CDefPointer_BulletTimeDef {
    const CSpecialAbilitiesBulletTimeDef* Object;
    ~CDefPointer_BulletTimeDef()
    {
        if (Object) {
            const_cast<CSpecialAbilitiesBulletTimeDef*>(Object)->Release();
            Object = 0;
        }
    }
    const CSpecialAbilitiesBulletTimeDef* operator->() const { return Object; }
};
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0066ADD0 ?StopAttachedSound@CTCSoundPlayer@@QAEXK@Z (was ?StopSample@CTCSoundEmitter@@QAEXK@Z)
class CTCSoundPlayer { public: void StopAttachedSound(unsigned long); };
class CTCBulletTime : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBulletTime();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
 public:
    long BulletTimeRemainingTicks;              // +0x0c
    long BulletTimeAbilityLevel;                // +0x10
    void* DisplacementMask;                     // +0x14
    CEnginePrimitiveHandle DisplacementEffectPrimitive;     // +0x18
    CDefPointer_BulletTimeDef PDef;             // +0x20
    long m_nLevel;                              // +0x24
    long m_nTimeMultiplier;                     // +0x28
    float m_fDuration;                          // +0x2c
    CIntelligentPointer<NParticleEngine::CParticleEmitter> m_tpLoopingEffect;  // +0x30
    unsigned long LoopSound;                    // +0x38
    CIntelligentPointer<CThingRef> PItemRemoved;        // +0x3c
    CIntelligentPointer<CThingRef> HitCreatureBlur;     // +0x44
    void* RadialBlurKey;                        // +0x4c
    void* ScreenFilterKey;                      // +0x50
    bool Pausable;                              // +0x54
    bool Paused;                                // +0x55
    bool CutSceneCancel;                        // +0x56
    FABLE_FORCEINLINE void StopSound(unsigned long sound)
    {
        CTCSoundEmitter* emitter;
        if (ParentThing->GetTC(TCI_SOUND_PLAYER, &emitter))
            reinterpret_cast<CTCSoundPlayer*>(emitter)->StopAttachedSound(sound);
    }
private:
    unsigned long PlaySoundW(const CCharString& sound, bool loop);   // 0x0079CE80 (Ego_r / FableWin ?PlaySoundW@CTCBulletTime@@AAEKABVCCharString@@_N@Z, private)
public:
};

CTCBulletTime::~CTCBulletTime()
{
    GetWorld().RemoveBulletTimeSlowdownMultiplier(this);
    StopSound(LoopSound);
    if (CutSceneCancel) {
        CWorld* world = (&GetWorld());
        world->PEnvironment->SpellEffects->ScreenFilterFadeOut(0.0f, ScreenFilterKey);
    } else {
        CWorld* world = (&GetWorld());
        world->PEnvironment->SpellEffects->ScreenFilterFadeOut(PDef->ScreenFilterFadeOutSecs, ScreenFilterKey);
        CCharString sound = GDefStringTable.GetString(PDef->EndSoundStringID);
        PlaySoundW(sound, true);
    }
    CIntelligentPointer<NParticleEngine::CParticleEmitter>& effect = m_tpLoopingEffect;
    if (effect.GetPItem() && !effect.GetPItem()->IsDead()) {
        effect.GetPItem()->Kill();
        effect = CIntelligentPointer<NParticleEngine::CParticleEmitter>(0);
    }
}