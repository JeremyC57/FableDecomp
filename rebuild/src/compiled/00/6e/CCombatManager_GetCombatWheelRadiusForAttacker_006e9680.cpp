// CCombatManager::GetCombatWheelRadiusForAttacker(const CThingCreatureBase& attacker) const -- the full radius (all rings) of the combat wheel around the creature this attacker is attacking
// Leaf: ?GetCombatWheelRadiusForAttacker@CCombatManager@@QBEMABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E9680, 113 bytes (128 with int3 padding), thiscall, `ret 4`, float in st0.
// Identity: Ego_r.pdb name set `?GetCombatWheelRadiusForAttacker@CCombatManager@@QBEMABVCThingCreatureBase@@@Z`; the callee
//   0x006E8850 is CCombatWheel::GetRingRadius(long) const (landed as "SumPrefixWeights": the sum of RingThickness +0xC over
//   the rings up to the index), called on the victim's wheel with size() - 1 = the inline GetWheelRadius(). Single
//   caller 0x0093DBA1. The catalog's "Combat_ProximityCalculation" is descriptive.
// Callees: the combatant map find(const unsigned __int64&) @ 0x006F0250 (twice), CCombatWheel::GetRingRadius(long) const
//   @ 0x006E8850.
// Layout: as the landed 0x006E9D90: CCombatManager Combatants +0x10 (STLport map, node value +0x18); CCombatantInfo
//   AttackerInfo +4 (Attacked +0), CombatWheel +0x40 (vector<CCombatRing>, 28-byte rings).
// Shape: two inline GetCombatantInfo lookups whose GetUID() key temporaries share one frame slot (the find has a same-TU
//   noinline body, as 0x006E93C0); GetWheelRadius() = GetRingRadius(size() - 1) with the signed /28 size (`lea edx,
//   [edx+eax-1]`).
// Name fix (NF185, 2026-11-20, q4389): the invented CRetailRbMap_UID_CombatantInfo stand-in is replaced in place by the STLport
//   map<unsigned __int64, CCombatantInfo> (stlport/fable_map.h); its _M_find<unsigned __int64> 0x006F0250 is visible but out of line
//   (FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE), as the stand-in same-TU noinline body was; FABLE_RETAIL_STLP_TREE_CONSTFIND gives the const find body.
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "stlport/fable_map.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
#define FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
#include "engine/CDefendingCombatantInfo.h"                 // CCombatWheel
class CThingCreatureBase {
public:
    unsigned char    _pad[0x18];
    unsigned __int64 UniqueID;                              // +0x18
    unsigned __int64 GetUID() const { return UniqueID; }
};

class CAttackingCombatantInfo { public:
    const CThingCreatureBase* Attacked;                     // +0x00
    long AttackerNumber;                                    // +0x04
    long CombatWheelRingIndex;                              // +0x08
    unsigned char _rest[0x30 - 0x0c];
};

struct CCombatantInfo {                                     // retail layout (Ego_r.pdb names; 12-byte vectors/maps)
    const CThingCreatureBase* Parent;                       // +0x00
    CAttackingCombatantInfo AttackerInfo;                   // +0x04
    unsigned char Attackers[0x0c];                          // +0x34
    CDefendingCombatantInfo::CCombatWheel CombatWheel;                               // +0x40
};


class CCombatManager {
public:
    virtual void v00();
    unsigned char _sequences[0xc];                          // +0x04
    std::map<unsigned __int64, CCombatantInfo> Combatants;              // +0x10
    const CCombatantInfo& GetCombatantInfo(const CThingCreatureBase& creature) const
    {
        return Combatants.find(creature.GetUID())->second;
    }
    float GetCombatWheelRadiusForAttacker(const CThingCreatureBase& attacker) const;
};

float CCombatManager::GetCombatWheelRadiusForAttacker(const CThingCreatureBase& attacker) const
{
    const CCombatantInfo& info = GetCombatantInfo(attacker);
    return GetCombatantInfo(*info.AttackerInfo.Attacked).CombatWheel.GetWheelRadius();
}