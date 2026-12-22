// CTCKrakenTentacle::DoDieFX() -- end the ripple effect, look up the "ON_DIE" special effect of the tentacle's def, create that particle emitter at the tentacle as the new ripple effect and, if it lives, attach it to the tentacle's "EFFECT_WATER" bone
// Leaf: ?DoDieFX@CTCKrakenTentacle@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F0B10, 340 bytes, plain `ret`. Speed TU (esp frame, no pragma).
//   Ego_r.pdb: `?DoDieFX@CTCKrakenTentacle@@QAEXXZ`.
// Label correction: the catalog row "CTCKraken::CreateHeadEffect" (`AAEXABVCCharString@@@Z`) is wrong: that is
//   0x007FBB00 (`ret 4`, the landed 0x007FBC30 calls it); this body takes no argument, sits among the CTCKrakenTentacle
//   functions (0x007F0770 .. 0x007F15D0) and uses PRippleEffect (+0x20) -> CTCKrakenTentacle::DoDieFX ("ON_DIE").
// Callees: CTCKrakenTentacle::KillRippleFX @ 0x007F07A0 (label "CTCKraken::EndHeadEffects" is propagated),
//   CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580 (label names the CAICreatureWillPowerIndicatorDef
//   instantiation: byte-identical COMDAT), CSpecialEffectsDef::GetEffectFromString(const CCharString&, long*)
//   @ 0x00669D30, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CThing::GetPos
//   @ 0x004C73D0, CTCDParticleEmitter::Create(long, const C3DVector&, bool) @ 0x006E0880 (static `__fastcall`),
//   CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10
//   (CIntelligentPointer<CThing> vtable 0x01238C6C), CVectorMap LowerBound @ 0x0040F020 (inlined GetInterface, the
//   bitset test inline: 0x4B -> word +0x28 bit 11), CTCDParticleEmitter::AttachToThing(CThing&, long, const
//   CCharString&, long, float) @ 0x006E0BE0, the def's virtual slot 1 (destroy at the last release).
// Shape: the effect index stands in a block of its own; the tentacle's
//   def is read into a named local before the GetSubDef call (VC7.1 then stages ParentThing in eax and rotates the later
//   scratch registers as retail).
// Data: 0x01271D14 "ON_DIE", 0x01271CF0 "EFFECT_WATER".
// Layout: Ego_r.pdb CTCKrakenTentacle (0x50): PRippleEffect +0x20 (CIntelligentPointer<CThing>); CThing interface
//   bitset +0x20, interface map +0x44, def +0x70, dead flag bit 0 of +0x91.
#include "fable_compiler.h"
#include "engine/CTCBase.h"

// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its
// shared body visible and out of line, so VC7.1 knows that the effect index's address does not escape the call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/C3DVector.h"

class CTCBaseComponent;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CInterfaceBits {                                     // bitset<> at CThing+0x20
    unsigned long _M_w[9];
    bool test(unsigned long pos) const { return (_M_w[pos / 32] & (1ul << (pos % 32))) != 0; }
};
class CThing { public:
    unsigned char _pad00[0x20];
    CInterfaceBits present;                                 // +0x20
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned char _pad54[0x1c];
    CDefClassBase* PDef;                                    // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Flags91;                                  // +0x91 (bit 0: dead)
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (present.test(interfaceType)) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    const C3DVector& GetPos() const;                   // 0x004C73D0
};

class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long effect, const C3DVector& position, bool attached);   // 0x006E0880
    void AttachToThing(CThing& thing, long mode, const CCharString& bone, long flags, float offset);   // 0x006E0BE0
};

#pragma pack(push, 1)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01238C6C
    CIntelligentPointer(T* item) { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        CThing* item = other.GetPItem();
        SetPItem(item);
        return *this;
    }
    bool IsAlive() const { return GetPItem() && !(GetPItem()->Flags91 & 1); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
#pragma pack(pop)

class CTCKrakenTentacle : public CTCBase { public:
    unsigned char _pad0c[0x20 - 0x0c];
    CIntelligentPointer<CThing> PRippleEffect;              // +0x20
    void DoDieFX();
private:
    void KillRippleFX();                                    // 0x007F07A0 ?KillRippleFX@CTCKrakenTentacle@@AAEXXZ (Ego_r / FableWin: private)
};

void CTCKrakenTentacle::DoDieFX()
{
    KillRippleFX();
    CDefPointer<const CSpecialEffectsDef> effects;
    {   // the block ends the life of the effect index: retail uses its slot again for the interface key (landed 0x008B8D30, 0x008C87A0)
        long effect = 0;
        const CDefClassBase* thingDef = ParentThing->PDef;
        thingDef->GetSubDef(&effects) && effects->GetEffectFromString("ON_DIE", effect);
        PRippleEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, ParentThing->GetPos(), false));
    }
    if (PRippleEffect.IsAlive()) {
        CTCDParticleEmitter* emitter = 0;
        PRippleEffect.GetPItem()->GetInterface(&emitter, 0x4b);
        emitter->AttachToThing(*ParentThing, 0x4a, "EFFECT_WATER", 0, 0.0f);
    }
}
