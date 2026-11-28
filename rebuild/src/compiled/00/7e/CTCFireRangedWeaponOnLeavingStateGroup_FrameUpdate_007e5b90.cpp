// CTCFireRangedWeaponOnLeavingStateGroup::FrameUpdate() -- once: fire a loaded projectile weapon held in the primary carry slot, else let the combat manager hand the creature its next action; then remove this component
// Leaf: FrameUpdate
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
//
// Retail 0x007E5B90, 304 bytes incl. padding (vtable 0x0123E464 slot 9, the CTCBase FrameUpdate slot; catalog "vfunc_9").
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (the creature's CTCCarrying, type 0x46 =
// bit 6 of the bitset word +0x28) and the non-const copy @ 0x0040F020 (the carried thing's CTCWeapon, type 0x48 = bit 8,
// `test ch,1`), CTCCarrying::GetThingInPrimarySlot @ 0x006A1440, CTCWeapon::IsProjectileWeapon @ 0x005DAA40,
// CTCWeapon::IsProjectileWeaponLoaded @ 0x005DA980, CTCWeapon::SetAimingTimeOverride @ 0x005DA4C0 (one store: AimingTimeOverride
// +0x18 = 1), CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410 (twice),
// CTCBase::GetWorld @ 0x00686A70 (twice), CCombatManager::GetNextActionForCreature @ 0x006EB600,
// CThingCreatureBase::IsPerformingAnyAction @ 0x006622A0, CThingCreatureBase::SetCurrentAction @ 0x006644F0,
// CCombatManager::SetCreatureAsAttemptedToPerformedAction @ 0x006EA540, CThing::RemoveTC(long) @ 0x004C9840.
// Layout: Ego_r.pdb CTCFireRangedWeaponOnLeavingStateGroup (0x10): QuitOut +0xc; CWorld combat manager +0x4c; retail CThing
// bitset +0x20, interface map +0x44, dead bit +0x91.
// Shape: QuitOut is raised before the weapon test and dropped again when the weapon fires; the out-parameter GetInterface
// template (miss path reads the never-written slot); the creature half is a SECOND `if (!QuitOut)` block after the
// first (nested inside it, VC sinks the esi push below the entry); the creature's lookup goes through a const thing, so it reaches the
// const LowerBound; the world is taken into a local before the last call so it is fetched ahead of the pushes. The lookup key and the `performed` flag share the single `push ecx` frame word.
// Name fix (agentNF6 2026-11-10): CThingCreatureBase::IsInMeleeAsAttacker 0x00662410 is ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ (Ego_r.pdb / FableWin.pdb), was IsAttackingCombatant / IsInCombatAsAttacker / IsRegisteredCombatant.
// Name fix (agentNF26, 2026-11-12): 0x005DA4C0 is Ego_r.pdb + FableWin.pdb ?SetAimingTimeOverride@CTCWeapon@@QAEXXZ (Ego_r donor order
//   IsAimedForLongEnough / SetAimingTimeOverride / SetAiming / ResetAiming = retail 0x005DA490 / 4C0 / 4D0 / 4E0); was SetFireRequested
//   (in neither PDB).
#include "fable_compiler.h"
class CTCBase;
// Name fix (naming agent NF21, 2026-11-11): CThingCreatureBase::SetCurrentAction 0x006644F0 takes a const CCreatureActionBase&
//   (?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z, Ego_r.pdb 0x006644F0 / FableWin.pdb); the combat
//   action converts to its base.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char Flags91;                      // +0x91 bit 0 Dead
    void RemoveTC(ETCInterfaceType interfaceType);          // 0x004C9840
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CThingCreatureBase : public CThing {
public:
    bool IsInMeleeAsAttacker() const;               // 0x00662410
    bool IsPerformingAnyAction() const;               // 0x006622A0
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};

class CTCCarrying { public:
    CThing* GetThingInPrimarySlot() const;            // 0x006A1440
};
class CTCWeapon { public:
    bool IsProjectileWeapon() const;                  // 0x005DAA40
    bool IsProjectileWeaponLoaded() const;   // Ego_r/FableWin ?IsProjectileWeaponLoaded@CTCWeapon@@QBE_NXZ (agentNF16)            // 0x005DA980
    void SetAimingTimeOverride();               // 0x005DA4C0 (AimingTimeOverride +0x18 = 1)
};

class CCombatManager { public:
    CCombatActionBase* GetNextActionForCreature(CThingCreatureBase& creature);           // 0x006EB600 (Ego_r + FableWin AAV)
    // NF479: Ego_r / FableWin / Ego_d ?SetCreatureAsAttemptedToPerformedAction@CCombatManager@@QAEXAAVCThingCreatureBase@@_N@Z (was PAV)
    void SetCreatureAsAttemptedToPerformedAction(CThingCreatureBase& creature, bool performed);   // 0x006EA540
};
class CWorld { public:
    unsigned char _pad00[0x4c];
    CCombatManager* PCombatManager;             // +0x4c
    CCombatManager* GetPCombatManager() { return PCombatManager; }
};

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCFireRangedWeaponOnLeavingStateGroup stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCFireRangedWeaponOnLeavingStateGroup : public CTCBase {
public:
    bool QuitOut;                               // +0x0c
    void FrameUpdate();
};

void CTCFireRangedWeaponOnLeavingStateGroup::FrameUpdate()
{
    if (!QuitOut) {
        const CThing* thing = ParentThing;
        QuitOut = true;
        CTCCarrying* carrying;
        if (thing->GetInterface(&carrying, 0x46)) {
            CThing* item = carrying->GetThingInPrimarySlot();
            CTCWeapon* weapon;
            if (item && !(item->Flags91 & 1) && item->GetInterface(&weapon, 0x48)) {
                if (weapon->IsProjectileWeapon() && weapon->IsProjectileWeaponLoaded()) {
                    weapon->SetAimingTimeOverride();
                    QuitOut = false;
                }
            }
        }
    }
    if (!QuitOut) {
        CThingCreatureBase* creature = (CThingCreatureBase*)ParentThing;
        if (creature->IsInMeleeAsAttacker()) {
            CCombatActionBase* action = GetWorld().GetPCombatManager()->GetNextActionForCreature(*creature);
            if (creature->IsInMeleeAsAttacker()) {
                bool performed = false;
                if (action && !creature->IsPerformingAnyAction() && creature->SetCurrentAction(*action))
                    performed = true;
                CWorld* world = (&GetWorld());
                world->PCombatManager->SetCreatureAsAttemptedToPerformedAction(*creature, performed);
            }
        }
    }
    ParentThing->RemoveTC((ETCInterfaceType)(0x104));
}