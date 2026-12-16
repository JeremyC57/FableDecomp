// CTCCarriedActionUseGiveBeer::OnActionUse(CThing& user) [Ego_r.pdb; was vfunc_28(CThingAICreature*)] -- an idle creature uses carried beer: give it to a targeted drinker (type 2 target with the drinker interface 0xC3, which also gets 1.0 drunkenness), else drink it itself
// Leaf: ?OnActionUse@CTCCarriedActionUseGiveBeer@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail 0x007ED2C0, 352 bytes, `ret 4` (vtable slot 10, +0x28; catalogued as vfunc_28).
// Callees: CThingCreatureBase::IsPerformingAnyAction 0x006622A0, the base use hook 0x007EAB90, CVectorMap::LowerBound const
// 0x004365B0 (interface 8, targeting) and 0x0040F020 (interface 0xC3 on the target), CTCTargetingBase::IsTargetedThingOfType
// 0x007F5A70 and slots 38 (+0x98) / 33 (+0x84, the targeted thing), CCreatureAction_GiveItemToThing ctor 0x0062D9E0 / dtor
// 0x00628EE0, CCreatureAction_Drink ctor 0x00843510, CThingCreatureBase::SetCurrentAction 0x006644F0, ~CBaseIntelligentPointer
// 0x00A01C10, ~CCreatureActionBase 0x00693EF0; globals: the beer drunkenness unit 0x0126DEAC, 10.0f 0x01237F0C.
// Layout: the landed CTCCarriedActionUseGive::vfunc_28 0x007ED170 model (copied); the drinker component's drunkenness +0x10.
// Shape: as CTCCarriedActionUseGive: actions are temporaries passed straight to SetCurrentAction (the give action's
// destructor is out of line here, the drink action's implicit one inlines two pointer dtors and the base dtor); the drinker
// is `T* p = 0; if (HasTC) p = GetTC;` on a fresh targeted-thing call; HasTC must be `__forceinline` (else the second use is
// called out of line); the drink is a named local read before the pushes (an inline ParentThing read uses edx).
#include "fable_compiler.h"
#include "engine/ETargetingType.h"                 // PDB parameter type of IsTargetedThingOfType (NF310)
class CTCBase;
class CThing;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                         // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                             // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)
    {
        CInterfaceMap* map = &m_interfaces;
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE T* GetTCConst(long wanted) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
};
class CCreatureActionBase { public:                                // retail sizeof 0xa8
    virtual void v00();
    unsigned char _pad04[0xa8 - 0x04];
    virtual ~CCreatureActionBase();                                 // 0x00693EF0
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
class CCreatureAction_GiveItemToThing : public CCreatureActionBase { public:   // 0xb8 bytes
    CBaseIntelligentPointer PItem;                          // +0xa8
    CBaseIntelligentPointer PReceiver;                      // +0xb0
    CCreatureAction_GiveItemToThing(CThingCreatureBase& giver, CThing& receiver, CThing& item);   // 0x0062D9E0
    ~CCreatureAction_GiveItemToThing();                     // 0x00628EE0 (out of line in this TU)
};
class CCreatureAction_Drink : public CCreatureActionBase { public:        // 0xb8 bytes, implicit destructor
    CBaseIntelligentPointer PItem;                          // +0xa8
    CBaseIntelligentPointer PDrink;                         // +0xb0
    CCreatureAction_Drink(CThingCreatureBase& drinker, CThing& drink);   // 0x00843510 (Ego_r + FableWin: references)
};
// Name fix (naming agent NF21, 2026-11-11): both callees are CThingCreatureBase members (Ego_r.pdb / FableWin.pdb):
//   ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z and ?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ.
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
    bool IsPerformingAnyAction() const;                     // 0x006622A0
};
class CTCTargetingBase { public:                                   // interface 8
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32();
    virtual CThing* GetTargetedThing();                     // slot 33 (+0x84)
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual bool CanInteractWithTarget(long type);          // slot 38 (+0x98)
    bool IsTargetedThingOfType(ETargetingType type) const;  // 0x007F5A70
};
extern float g_BeerDrunkennessUnit;                         // 0x0126DEAC
struct CTCDrinker {                                         // interface 0xc3
    unsigned char _pad00[0x10];
    float         Drunkenness;                              // +0x10
};
class CThing;
class CTCActionUseBase { public:                 // Ego_r.pdb base of CTCCarriedActionUseBase (row-local view: the one member called)
    virtual void OnActionUse(CThing& user);   // 0x007EAB90 Ego_r.pdb ?OnActionUse@CTCActionUseBase@@UAEXAAVCThing@@@Z (empty `ret 4`, RTTI slot 28; was OnUseBase(CThingAICreature*))
};
class CTCCarriedActionUseBase : public CTCActionUseBase { public:
    virtual void v00();
    CThing* ParentThing;                                    // +0x04 (CTCBase)
};
struct CTCCarriedActionUseGiveBeer : CTCCarriedActionUseBase {
    virtual void OnActionUse(CThing& user);   // Ego_r.pdb (UAE; RTTI slot 28, was vfunc_28(CThingAICreature*))
};

void CTCCarriedActionUseGiveBeer::OnActionUse(CThing& thing)
{
    CThingCreatureBase* user = (CThingCreatureBase*)&thing;
    if (user->IsPerformingAnyAction())
        return;
    CTCCarriedActionUseBase::OnActionUse(thing);
    if (user->HasTC(8)) {
        CTCTargetingBase* targeting = user->GetTCConst<CTCTargetingBase>(8);
        if (targeting->IsTargetedThingOfType(TARGETING_TALKABLE) && targeting->CanInteractWithTarget(2)) {
            if (!targeting->GetTargetedThing()->HasTC(0xc3))
                return;
            CThing* item = ParentThing;
            user->SetCurrentAction(CCreatureAction_GiveItemToThing(*user,
                                                                    *targeting->GetTargetedThing(), *item));
            CTCDrinker* drinker = 0;
            CThing* target = targeting->GetTargetedThing();
            if (target->HasTC(0xc3))
                drinker = target->GetTC<CTCDrinker>(0xc3);
            drinker->Drunkenness += g_BeerDrunkennessUnit * 10.0f;
            return;
        }
    }
    CThing* drink = ParentThing;
    user->SetCurrentAction(CCreatureAction_Drink(*user, *drink));
}