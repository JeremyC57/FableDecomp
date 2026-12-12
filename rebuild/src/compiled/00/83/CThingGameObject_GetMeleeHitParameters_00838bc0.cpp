// CThingGameObject::GetMeleeHitParameters(CHitLocation*, CThing& hitter, CThing* weapon, const C3DVector& position,
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// const C3DVector& direction, CHitParameters& params) const -- fills a melee hit: the hitter/weapon/location, a localised
// directional hit, the creature action's flourish/knock-down/blockable/decapitate flags and damage multiplier, the hitter's
// weapon-modifier, experience and definition multipliers, the hitter's charge component, then adds the damage
// Retail: Fable.exe (TLC, VC7.1) @ 0x00838BC0, `ret 0x18`.
// Layout (retail; Ego_r.pdb in brackets): CThing interface bitset +0x20, map +0x44, ThingTypeFlags +0x6c [+0x7c],
//   PBaseDef +0x70 [+0x80], Dead +0x91 bit 0; creature current action +0x100; CHitParameters Position +0x2, Direction +0xe.
#include "fable_compiler.h"
#include "engine/EDamageAttribute.h"                // NF70 (round 7, q10800): the attribute parameter is the PDB enum, as engine/CHitParameters.h declares it
#include "engine/C3DVector.h"
class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    const value_type* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
inline __declspec(noinline) const CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key) const
{
    const value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
inline __declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
#pragma auto_inline(on)
struct CCountedBase {
    virtual void v00();
    virtual void DeleteThis();                       // slot 1
    long RefCount;                                   // +0x04
    void Release()
    {
        if (--RefCount == 0)
            DeleteThis();
    }
};
template<class T> class CCountedPointer { public:
    T* Object;
    FABLE_FORCEINLINE CCountedPointer() : Object(0) { }
    FABLE_FORCEINLINE CCountedPointer(const CCountedPointer& o) : Object(o.Object) { if (Object) ++Object->RefCount; }
    FABLE_FORCEINLINE ~CCountedPointer()
    {
        if (Object)
            Object->Release();
    }
    T* operator->() const { return Object; }
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
    ~CDefPointer()
    {
        if (Object && --Object->RefCount == 0)
            Object->DeleteThis();
    }
    T* operator->() const { return Object; }
};
class CTCHeroExperience;
// NF64 (round 7, q10687): the def's +0xb0 weighting is a CHeroAbilityStatWeight (engine/CHeroAbilityStatWeight.h; Ego_r.pdb
//   ?GetParameter@CHeroAbilityStatWeight@@QBEMABVCTCHeroExperience@@@Z 0x00851BD0, the experience by reference), as NF61 moved 0x0078B410;
//   was the stand-in CExperienceCurve::GetAbilityMultiplier(const CTCHeroExperience*).
#include "engine/CHeroAbilityStatWeight.h"
class CExperienceDef : public CCountedBase { public:
    unsigned char _pad08[0xa8 - 0x08];
    float High;                                      // +0xa8
    float Low;                                       // +0xac
    CHeroAbilityStatWeight Curve;                    // +0xb0
};
class CTCHeroExperience { public:                           // interface 0x68
    unsigned char _pad00[0x58];
    CCountedPointer<CExperienceDef> Def;             // +0x58
};
// NF384: interface 0x87 is CTCMultiStrike (Ego_r + FableWin; was the made-up CTCWeaponModifier): 0x007CCA60 ?IsLastHit@CTCMultiStrike@@QBE_NXZ
//   (was CausesKnockDown), 0x007CCA80 ?GetPerHitDamageMultiplier@CTCMultiStrike@@QBEMXZ (was GetDamageMultiplier): Ego_r 0x007CAFB0 / 0x007CAFD0
//   and FableWin 0x02731DD0 / 0x02731E50 hold the pair in this order; retail 0x007CCA80 returns PDef->PerHitDamagerMultiplier[SpellLevel] (Ego_r members
//   PDef +0x0C, SpellLevel +0x10; the def's 12-byte retail vectors NumHits +0x78 / PerHitDamagerMultiplier +0x84), as IsLastHit reads NumHits[SpellLevel].
class CTCMultiStrike { public:                       // interface 0x87
    bool IsLastHit() const;                          // 0x007CCA60
    float GetPerHitDamageMultiplier() const;         // 0x007CCA80
};
struct CTCCharge {                                   // interface 0x84 (descriptive)
    float GetDamageMultiplier() const;               // 0x0078BE50
    bool IsDecapitating() const;                     // 0x0078BFC0
};
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005DA810 ?GetDamageType@CTCWeapon@@QBE?AW4EDamageAttribute@@XZ (was ?GetDamageAttribute@CTCWeapon@@QBEJXZ)
class CTCWeapon { public:                                   // interface 0x48 (descriptive)
    bool IsMeleeWeapon() const;                          // 0x005DAA00; NF296: PDB name, was HasDamage
    float GetDamage() const;                         // 0x005DAAA0
 public: EDamageAttribute GetDamageType() const; };
struct CDamageMultiplierDef : CCountedBase {
    unsigned char _pad08[0x44 - 0x08];
    float DamageMultiplier;                          // +0x44
};
class CThingBaseDef { public:
    bool GetDamageMultiplierDef(CDefPointer<CDamageMultiplierDef>* out) const;   // 0x00696130
};
class CCreatureActionBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual bool UsesDamageMultiplier();             // slot 15 (+0x3c)
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool IsKnockDown();                      // slot 19 (+0x4c)
    virtual void v20();
    virtual bool IsFlourish();                       // slot 21 (+0x54)
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28();
    virtual bool IsBlockable();                      // slot 29 (+0x74)
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual bool IsDecapitate();                     // slot 54 (+0xd8)
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual float GetDamageMultiplier();             // slot 80 (+0x140)
};
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                  // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    unsigned char _pad4c[0x6c - 0x4c];
    unsigned long ThingTypeFlags;                    // +0x6c
    const CThingBaseDef* PBaseDef;                   // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Dead : 1;                          // +0x91 bit 0
    unsigned char _pad92[0x100 - 0x92];
    CCreatureActionBase* CurrentAction;              // +0x100 (creatures only)
    float GetBaseMeleeDamage();                      // 0x00662190
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_presentBits[wanted >> 5] & (1UL << (wanted & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)wanted;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || wanted < it->first)
                it = map->_M_finish;
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetConstInterface(const T** out, long wanted) const
    {
        if (m_presentBits[wanted >> 5] & (1UL << (wanted & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)wanted;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || wanted < it->first)
                it = map->_M_finish;
            *out = (const T*)it->second;
            return true;
        }
        return false;
    }
    FABLE_FORCEINLINE bool HasTC(long wanted) const
    {
        if (m_presentBits[wanted >> 5] & (1UL << (wanted & 31)))
            return true;
        return false;
    }
};
namespace NHitLocations { class CHitLocation; }
#pragma pack(push, 1)
class CHitParameters { public:
    bool Localised;                                  // +0x00
    bool Directional;                                // +0x01
    C3DVector Position;                              // +0x02
    C3DVector Direction;                             // +0x0e
    bool KnockDown;                                  // +0x1a
    bool Decapitate;                                 // +0x1b
    bool Blockable;                                  // +0x1c
    bool Flourish;                                   // +0x1d
    bool EpicSpell;                                  // +0x1e
    bool BlockCounter;                               // +0x1f
    bool PlayHitResponse;                            // +0x20
    bool PlayHitResponseOverrideSet;                 // +0x21
    bool MoveBack;                                   // +0x22
    void SetThingHitting(CThing& thing);             // 0x008685F0
    void SetHitLocation(NHitLocations::CHitLocation* location);   // 0x00868590
    void SetWeapon(CThing& weapon);                  // 0x00868CE0 ?SetWeapon@CHitParameters@@QAEXAAVCThing@@@Z (Ego_r.pdb / FableWin.pdb; NF28: reference, was CThing*)
    void AddDamageWithAttribute(EDamageAttribute attribute, float damage);    // 0x00868CA0 (Ego_r.pdb / FableWin.pdb: the enum; NF70 q10800)
};
#pragma pack(pop)
class CThingGameObject : public CThing { public:
    void GetMeleeHitParameters(NHitLocations::CHitLocation* location, CThing& hitter, CThing* weapon,
                               const C3DVector& position, const C3DVector& direction, CHitParameters& params) const;
};
// R&D I-3 sweep: a same-TU auto_inline(off) GetDamageMultiplierDef (fills only *out) lets the 0x87/0x68 interface keys and the
// damage-multiplier def share the params argument slot, as in retail.
CDamageMultiplierDef* FindDamageMultiplierDef(const CThingBaseDef* def);
#pragma auto_inline(off)
bool CThingBaseDef::GetDamageMultiplierDef(CDefPointer<CDamageMultiplierDef>* out) const
{
    out->Object = FindDamageMultiplierDef(this);
    return out->Object != 0;
}
#pragma auto_inline(on)
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x0078C150 ?PlayHitEffectAtPos@CTCBerserk@@QBEXABVC3DVector@@@Z (was ?GetHitPosition@CTCCharge@@QBEXPAVC3DVector@@@Z)
class CTCBerserk { public: void PlayHitEffectAtPos(C3DVector const&) const; };
void CThingGameObject::GetMeleeHitParameters(NHitLocations::CHitLocation* location, CThing& hitter, CThing* weapon,
                                             const C3DVector& position, const C3DVector& direction,
                                             CHitParameters& params) const
{
    params.SetThingHitting(hitter);
    if (weapon && !weapon->Dead)
        params.SetWeapon(*weapon);
    if (location)
        params.SetHitLocation(location);
    params.Position = position;
    params.Localised = true;
    params.Direction = direction;
    params.Directional = true;
    float multiplier = 1.0f;
    if (hitter.ThingTypeFlags & 8) {
        CCreatureActionBase* action = hitter.CurrentAction;
        if (action) {
            if (action->IsFlourish())
                params.Flourish = true;
            if (action->IsKnockDown())
                params.KnockDown = true;
            if (!action->IsBlockable())
                params.Blockable = false;
            if (action->IsDecapitate())
                params.Decapitate = true;
            if (action->UsesDamageMultiplier())
                multiplier = action->GetDamageMultiplier();
        }
    }
    float weaponMultiplier = 1.0f;
    CTCMultiStrike* modifier;
    if (weapon && !weapon->Dead && weapon != &hitter && hitter.GetInterface(&modifier, 0x87)) {
        weaponMultiplier = modifier->GetPerHitDamageMultiplier();
        params.MoveBack = false;
        params.Blockable = false;
        if (modifier->IsLastHit())
            params.KnockDown = true;
    }
    const CTCHeroExperience* experience;
    if (hitter.GetConstInterface(&experience, 0x68)) {
        CCountedPointer<CExperienceDef> def = experience->Def;
        float t = def->Curve.GetParameter(*experience);
        float low = def->Low;
        multiplier *= low + (def->High - low) * t;
    }
    const CThingBaseDef* baseDef = hitter.PBaseDef;
    CDefPointer<CDamageMultiplierDef> damageDef;
    if (baseDef->GetDamageMultiplierDef(&damageDef))
        multiplier *= damageDef->DamageMultiplier;
    const CTCCharge* charge;
    if (hitter.GetConstInterface(&charge, 0x84)) {
        multiplier = charge->GetDamageMultiplier() * multiplier;
        reinterpret_cast<const CTCBerserk*>(charge)->PlayHitEffectAtPos(params.Position);
        params.KnockDown = true;
        params.Decapitate = charge->IsDecapitating();
    }
    if (HasTC(0x84)) {
        params.PlayHitResponseOverrideSet = true;
        params.PlayHitResponse = false;
    }
    EDamageAttribute attribute;
    float damage;
    const CTCWeapon* tc;
    if (weapon && !weapon->Dead && weapon->GetConstInterface(&tc, 0x48) && tc->IsMeleeWeapon()) {
        damage = tc->GetDamage();
        attribute = (EDamageAttribute)reinterpret_cast<const CTCWeapon*>(tc)->GetDamageType();
    } else {
        attribute = DAMAGE_MELEE_UNARMED;
        damage = hitter.GetBaseMeleeDamage();
    }
    params.AddDamageWithAttribute(attribute, damage * weaponMultiplier * multiplier);
}