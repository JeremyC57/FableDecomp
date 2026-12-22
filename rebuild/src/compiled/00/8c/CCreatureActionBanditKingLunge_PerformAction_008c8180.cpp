// CCreatureAction_BanditKingLunge::PerformAction() -- spawn THING_EXPLOSION_TWINBLADE_POUND 1.5 units ahead of the creature (owner = creature), then create its STUCK special effect at the creature and attach it through the particle emitter
// Leaf: ?PerformAction@CCreatureAction_BanditKingLunge@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Shape: the effect index stands in a block of its own, so the GetInterface(0x4B) key shares its dead word (+0x1c).
// Layout: CThing bitset +0x20, map +0x44, PTCDriver +0x5c, physics +0x60, def +0x70, dead flag +0x91 bit 0 (as 0x8C8380/0x8F5060).
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CTCBase;
class CThing;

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

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CPhysicsBody {
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF10(6)
    virtual C3DVector GetFacing() const;              // slot 70 (+0x118)
};
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                   // +0x20
    CInterfaceMap m_interfaces;                       // +0x44
    unsigned char _pad54[0x8];
    CTCBase* PTCDriver;                               // +0x5c
    CPhysicsBody* PhysicsBody;                        // +0x60
    unsigned char _pad64[0x70 - 0x64];
    CDefClassBase* m_pDef;                            // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char m_flags91;                          // +0x91 bit 0: dead
    const C3DVector& GetPos() const;             // 0x004C73D0
    CDefClassBase* GetDef() const { return m_pDef; }
    CPhysicsBody* GetPhysics() const { return PhysicsBody; }
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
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
};

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                  // +4
    CBaseIntelligentPointer();                        // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                       // 0x00A01C10
    CBaseObject* GetPItem() const;                         // 0x00A01B50
    void SetPItem(CThing* item);                      // 0x00A01B90
};
struct CIntelligentPointerThing : CBaseIntelligentPointer {   // vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointerThing(CThing* item) { SetPItem(item); }
    CIntelligentPointerThing& operator=(const CIntelligentPointerThing& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem(item); return *this; }
};

class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:
    void AttachToThing(CThing& thing, long boneIndex, const CCharString& boneName, long a, float b);   // 0x006E0BE0
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0080CBF0 ?SetThingAsImmune@CTCDExplosion@@QAEXAAVCThing@@@Z (was ?SetOwner@CTCDriver41@@QAEXPAVCThing@@@Z)
class CTCDExplosion { public:
    static CThing* __fastcall Create(long defIndex, const C3DVector& position);   // 0x0080C460
 public: void SetThingAsImmune(CThing&); };
struct CTCDriver41 {
};
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00692910 ?PeekDefinitionManager@CCreatureActionBase@@IBEABVCGameDefinitionManager@@XZ (was ?GetPDefinitionManager@CCreatureActionBase@@QBEPAVCDefinitionManager@@XZ)
class CGameDefinitionManager;
class CCreatureAction_BanditKingLunge;
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _pad04[4];
    CBaseIntelligentPointer PCreature;                // +0x08
    CThing* GetCreature() const { return ((CThing*)PCreature.GetPItem()); }
 protected: CGameDefinitionManager const& PeekDefinitionManager() const; public: friend class ::CCreatureAction_BanditKingLunge; };
class CCreatureAction_BanditKingLunge : public CCreatureActionBase { public:
    virtual void PerformAction();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

void CCreatureAction_BanditKingLunge::PerformAction()
{
    long index = ((CDefinitionManager*)(&reinterpret_cast<const CCreatureActionBase*>(this)->PeekDefinitionManager()))->GetDefGlobalIndexFromName("THING_EXPLOSION_TWINBLADE_POUND");
    if (index > 0) {
        C3DVector offset = GetCreature()->GetPhysics()->GetFacing() * 1.5f;
        C3DVector position = GetCreature()->GetPos() + offset;
        CThing* explosion = CTCDExplosion::Create(index, position);
        if (explosion) {
            CTCDriver41* driver;
            if (explosion->HasTC(0x41))
                driver = (CTCDriver41*)explosion->PTCDriver;
            reinterpret_cast<CTCDExplosion*>(driver)->SetThingAsImmune(*(GetCreature()));
        }
    }
    CDefPointer<const CSpecialEffectsDef> effects;
    bool found;
    CThing* created;
    {
        long effect = 0;
        found = GetCreature()->GetDef()->GetSubDef(&effects) && effects->GetEffectFromString("STUCK", effect);
        if (found)
            created = CTCDParticleEmitter::Create(effect, GetCreature()->GetPos(), false);
    }
    if (found) {
        if (created && !(created->m_flags91 & 1)) {
            CTCDParticleEmitter* emitter = 0;
            created->GetInterface(&emitter, 0x4b);
            emitter->AttachToThing(*GetCreature(), 0x2a, "", 0, 0);
        }
    }
}
