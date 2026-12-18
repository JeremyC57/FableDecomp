// Flags: 
// Leaf: ?OnDeactivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ
// NCreatureMode::CModeThunderLightningStorm::OnDeactivate, retail 0x008DF680.
// PDB identity: egor 200?? / debug address pending; assigned RTTI slot 6.
// Naming (PLAN7 Q2, 2026-12-18): the row-local mode class now sits in NCreatureMode, so the self is the PDB spelling
//   ?OnDeactivate@CModeThunderLightningStorm@NCreatureMode@@UAEXXZ (Ego_r 0x00821E90 + FableWin 0x0285D7F0; retail vftable 0x01267DF4 slot 6, which the
//   header-built ??_7 of the constructor 0x00740640 now binds). Was ?OnDeactivate@CModeThunderLightningStorm@@UAEXXZ (no namespace). Rename only.
#include "fable_compiler.h"
class CThing;
class CThingCreatureBase;
class CTCSoundPlayer;
class CBaseObject { public: virtual ~CBaseObject() {} };
enum ETCInterfaceType { };                  // CTCBase interface type (values unused here)
struct CBaseIntelligentPointer {
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;
    void SetPItem(CBaseObject*); // 0x00A01B90
    void* PData;
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) {
        SetPItem(other.GetPItem());
        return *this;
    }
    virtual ~CIntelligentPointer() {}
};
template<class T> struct CVector {
    T* _First;
    T* _Last;
    T* _End;
    T* begin() const { return _First; }
    T* end() const { return _Last; }
    unsigned long size() const { return (unsigned long)(_Last - _First); }
    static FABLE_FORCEINLINE T* CopyPtrs(T* first, T* last, T* result) {
        for (long n = (long)(last - first); n > 0; --n) {
            *result = *first;
            ++first;
            ++result;
        }
        return result;
    }
    static FABLE_FORCEINLINE void Destroy(T* first, T* last) {
        for (; first != last; ++first)
            ((CBaseIntelligentPointer*)first)->~CBaseIntelligentPointer();
    }
    FABLE_FORCEINLINE T* erase(T* first, T* last) {
        T* i = CopyPtrs(last, _Last, first);
        Destroy(i, _Last);
        _Last = i;
        return first;
    }
    FABLE_FORCEINLINE void clear() { erase(_First, _Last); }
};
struct CTCMap {
    struct Entry { long Type; void* Component; };
    Entry *First,*Last;
    Entry* LowerBound(const long*); // original 0040f020
};
class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
class CThing : public CBaseObject { public:
    virtual ~CThing() {}
    unsigned char pad00[0x20 - sizeof(CBaseObject)];
    unsigned long UsingComponents[9]; // component membership bitmap at +0x20
    CTCMap Interfaces;
    unsigned char pad4c[0x91 - 0x4c];
    unsigned char Killed : 1;
    void Kill(bool); // 0x004C9B80
    unsigned long HasTC(long type) const
    { return UsingComponents[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCSoundPlayer* GetTC(long interfaceType) {
        CTCMap::Entry* first=Interfaces.First;
        CTCMap::Entry* last=Interfaces.Last;
        long len=(long)(last-first);
        while (len > 0) {
            long half=len/2;
            CTCMap::Entry* middle=first+half;
            if (middle->Type < interfaceType) { first=middle+1; len=len-half-1; }
            else len=half;
        }
        if (first==last || interfaceType<first->Type) first=last;
        return (CTCSoundPlayer*)first->Component;
    }
    void RemoveTC(ETCInterfaceType type); // 0x004C9840 ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z (Ego_r/FableWin)
};
struct CEffect : CThing {};
class CCreatureActionBase { public: virtual ~CCreatureActionBase() {} };
class CCombatActionBase : public CCreatureActionBase { public: char body[0x110]; virtual ~CCombatActionBase(); };
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(const CCreatureActionBase&); // 0x006644F0
};
class CCharString { public:
    void* PStringData;
    CCharString(const char*, long); // 0x0099EBF0
    ~CCharString();                 // 0x0099EAE0
};
class CCreatureAction_PlayCombatAnimation : public CCombatActionBase { public:
    bool FaceTarget,UsePhysics,AlwaysUseMovementInAnim; // PDB94325/94401-3; retail114/115/116
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase&, const CCharString&, bool);
};
struct CModeStandBase {
    virtual ~CModeStandBase() {}
    CThingCreatureBase* ParentThing; // +4
    unsigned char _pad08[0x6c];
    CVector<CIntelligentPointer<CThing> > LightningBeamParticleEmitters; // +74
    CVector<CIntelligentPointer<CThing> > EndEmitters; // +80
    CIntelligentPointer<CThing> PSkyBeam; // +8c
    CIntelligentPointer<CEffect> PCreatorEffect; // +94
    CIntelligentPointer<CThing> PHandGlow; // +9c
    unsigned char _padA4[4];
    CVector<CIntelligentPointer<CThing> > HitThings; // +a8
    unsigned char _padB4[0x10];
    long LoopingSound; // +c4
    virtual void OnDeactivate(); // CModeStandBase::OnDeactivate, 0x00861D00 ?OnDeactivate@CModeStandBase@@UAEXXZ (Ego_r/FableWin; vtable 0x01276D8C slot 6)
};
namespace NCreatureMode {
struct CModeThunderLightningStorm : CModeStandBase {
    void OnDeactivate();
};
}
class CTCSoundPlayer { public:
    void StopAttachedSound(unsigned long); // 0x0066ADD0
};
extern const unsigned long INVALID_SAMPLE_ID;

template<class T> static void KillLive(CIntelligentPointer<T>& item)
{
    if (item.GetPItem() && !item.GetPItem()->Killed)
        item.GetPItem()->Kill(true);
}

void NCreatureMode::CModeThunderLightningStorm::OnDeactivate()
{
    long count = (long)LightningBeamParticleEmitters.size();
    for (long i = 0; i < count; ++i) {
        CIntelligentPointer<CThing>& item=LightningBeamParticleEmitters.begin()[i];
        if(item.GetPItem() && !item.GetPItem()->Killed)
            LightningBeamParticleEmitters.begin()[i].GetPItem()->Kill(true);
    }
    LightningBeamParticleEmitters.clear();

    count = (long)EndEmitters.size();
    for (long j = 0; j < count; ++j) {
        CIntelligentPointer<CThing>& item=EndEmitters.begin()[j];
        if(item.GetPItem() && !item.GetPItem()->Killed)
            EndEmitters.begin()[j].GetPItem()->Kill(true);
    }
    EndEmitters.clear();

    KillLive(PSkyBeam);
    KillLive(PCreatorEffect);
    KillLive(PHandGlow);

    if (ParentThing->HasTC(0xee))
        ParentThing->RemoveTC((ETCInterfaceType)0xee);

    long sound=LoopingSound;
    if (sound != INVALID_SAMPLE_ID) {
        if (ParentThing->HasTC(0x10))
            ParentThing->GetTC(0x10)->StopAttachedSound(sound);
        LoopingSound = INVALID_SAMPLE_ID;
    }

    HitThings.clear();
    {
        CThingCreatureBase* owner=ParentThing;
        ((CThingAICreature*)owner)->SuspendAI(false, 0);
        CCharString name("LIGHTNING_STORM_OUTOF", -1);
        owner->SetCurrentAction(CCreatureAction_PlayCombatAnimation(*owner, name, true));
    }
    CModeStandBase::OnDeactivate();
}