#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATTYPE
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include <new>
#include "engine/CThingCreatureBase.h"
#include "engine/CAttackPatternDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"

void CCombatManager::DeregisterAttackedCombatant(CThingCreatureBase* attacked)
{
    CCombatantInfo& info = Combatants.find(attacked->GetUniqueID())->second;
    long count = info.DefenderInfo.Attackers.size();
    while (count > 0) {
        DeregisterAttackingCombatant(*info.DefenderInfo.Attackers.begin()->second);
        --count;
        if (count == 0)
            return;
    }
    info.DefenderInfo.PLastAttacker = CIntelligentPointer<CThing>();
    info.DefenderInfo.PAttackPattern = (const CAttackPatternDef*)0;
    info.DefenderInfo.AttackPatternIndex = -1;
    attacked->MeleeAttacked = false;
    if (!attacked->IsInMeleeAsAttacker())
        Combatants.erase(attacked->GetUniqueID());
}
