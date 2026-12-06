// CAIStateGroup_VersusEnemyBase::OnReplace() -- drop creature mode 0x19 and leave the combat manager
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00962B80, length 129 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface on the brain's creature, type 0x31 = bit 17
// of the presence word at +0x24), CTCCreatureModeManager::IsModeActive(long) @ 0x0073A8A0,
// CTCCreatureModeManager::RemoveMode(long) @ 0x0073ABA0, CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410
// (landed name), CAIStateGroupBase::GetWorld @ 0x008FCFC0, CCombatManager::DeregisterCombatant @ 0x006ED9C0.
//
// Shape: the mode manager comes from the out-parameter GetInterface whose result is not tested (a miss reads
// the unwritten frame slot into esi, `mov esi,[esp+8]`); mode 0x19 is removed when present. Then the landed
// 0x009540C0 (MazeBase::OnReplace) tail: a registered combatant is read into a named local before the world
// call and deregistered from the world's combat manager (+0x4c). The registration test runs on its own named
// creature local (`self`): with the inline chain in the condition the two brain loads swap eax/edx. `this` is the PDB header layout; PBrain lives
// in the flattened base bytes at +0x04.
// Leaf: ?OnReplace@CAIStateGroup_VersusEnemyBase@@UAEXXZ
// Respell (agent BEH10, NAME_FIXES_QUEUE PRIORITY beh8): was ?OnReplace@CAIStateGroup_VersusEnemyBase_Methods@@QAEXXZ (an alias struct over the flat
//   layout); the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128CBA4 slot 10 = 0x00962B80. The row now uses the header's retail
//   branch (FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE, the 0x0090141E macro set) plus the new add-only opt-in
//   FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONREPLACE (public virtual OnReplace); PBrain is CAIStateGroupBase::PBrain (+0x04). The unused
//   local CBaseIntelligentPointer stand-in and its IS_THING_ALIVE helper are dropped (the retail branch takes engine/CIntelligentPointer.h).
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONREPLACE

class CTCBase;

// A thing's component table: the presence bitset at +0x20 (tested inline, bit N of dword N/32) and the sorted
// {type, component} vector map at +0x44 searched with LowerBound @ 0x0040F020 -- the landed out-parameter
// GetInterface template (0x007504E0 / 0x00930DC0 shape): the component lands in eax, and a miss leaves the
// caller's out pointer unwritten (the frame slot that also holds the key).
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

class CTCCreatureModeManager { public:                 // interface type 0x31 component
public:
    bool IsModeActive(unsigned long) const;   // 0x0073A8A0
    void RemoveMode(unsigned long);   // 0x0073ABA0
};

class CThingCreatureBase : public CThing { public:
public:
    bool IsInMeleeAsAttacker() const;   // 0x00662410
};

class CCombatManager { public:
    // NF122 (2026-11-20, q4266): Ego_r.pdb 0x007173E0 / FableWin.pdb 0x02412E40 ?DeregisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z (by reference; engine/CCombatManager.h); was DeregisterCombatant(CThingCreatureBase*).
    void DeregisterCombatant(CThingCreatureBase& creature);   // 0x006ED9C0
};

class CWorld { public:
    unsigned char _pad[0x4c];
    CCombatManager* m_pCombatManager;           // +0x4c
};

struct CAIBrainCreature {
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};

// The alias struct's inline accessor, kept as an access struct over the real class (no members, no virtuals; same inline call).
struct CAIStateGroup_VersusEnemyBaseAccess : CAIStateGroup_VersusEnemyBase {
    CAIBrainCreature* GetPBrain() const { return (CAIBrainCreature*)PBrain; }   // PBrain (+0x04)
};

void CAIStateGroup_VersusEnemyBase::OnReplace()
{
    CTCCreatureModeManager* modes;
    static_cast<CAIStateGroup_VersusEnemyBaseAccess*>(this)->GetPBrain()->PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
    if (modes->IsModeActive(0x19))
        modes->RemoveMode(0x19);
    CThingCreatureBase* self = static_cast<CAIStateGroup_VersusEnemyBaseAccess*>(this)->GetPBrain()->PCreature;
    if (self->IsInMeleeAsAttacker()) {
        CThingCreatureBase* creature = static_cast<CAIStateGroup_VersusEnemyBaseAccess*>(this)->GetPBrain()->PCreature;
        CWorld* world = &GetWorld();
        world->m_pCombatManager->DeregisterCombatant(*creature);
    }
}