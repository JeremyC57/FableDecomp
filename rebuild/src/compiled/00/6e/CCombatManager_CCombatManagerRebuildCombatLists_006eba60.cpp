// GetClosestAttackersToPos(attackers, pos, outer_ring_attackers, inner_ring_attackers) -- sorts a defender's attackers into the two lists, those that prefer the outer ring and the others, each list by distance from pos
// Leaf: ?GetClosestAttackersToPos@?A0x23d54357@@YIXABV?$map@_KPAVCThingCreatureBase@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@3@@std@@ABVC3DVector@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@3@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EBA60, 351 bytes.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb (?GetClosestAttackersToPos@?A0x...@@YIX..., a function of the unnamed namespace of the combat manager's file; the Leaf stops at the file's hash). No call and no pointer in Fable.exe leads here. The name RebuildCombatLists that this row had was made up.
// FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27 gives the copy of _M_increment the body of its home.
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CCOMBATMANAGER_OUTERRINGPREFERRER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SORT
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CCombatManager.h"
#include "engine/CThingCompare_Nearest.h"

namespace {
void FABLE_FASTCALL GetClosestAttackersToPos(const std::map<unsigned __int64, CThingCreatureBase*>& attackers, const C3DVector& pos,
    std::list<const CThingCreatureBase*>& outer_ring_attackers, std::list<const CThingCreatureBase*>& inner_ring_attackers)
{
    outer_ring_attackers.clear();
    inner_ring_attackers.clear();
    for (std::map<unsigned __int64, CThingCreatureBase*>::const_iterator it = attackers.begin(); it != attackers.end(); ++it) {
        const CThingCreatureBase* attacker = it->second;
        if (attacker->GetCombatManager().IsCreatureOuterRingPreferrer(*attacker))
            outer_ring_attackers.push_back(attacker);
        else
            inner_ring_attackers.push_back(attacker);
    }
    outer_ring_attackers.sort(CThingCompare_Nearest(pos));
    inner_ring_attackers.sort(CThingCompare_Nearest(pos));
}
}
