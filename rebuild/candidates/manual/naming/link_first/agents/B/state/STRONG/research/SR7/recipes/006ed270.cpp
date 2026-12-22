// CCombatManager::RegisterAttackedCombatant: creates the attacked creature's combatant entry when missing, adds the attacker to it and
// resets the defender's attack pattern to the default one.
// Leaf: ?RegisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0@Z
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CCOMBATMANAGER_DEFENDERATTACKPATTERN
#define FABLE_RETAIL_CCOMBATANTINFO_COPIES_OUTOFLINE
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKEDCOMBATANT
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

namespace { extern const CCharString DEFAULT_ATTACK_PATTERN_DEF_NAME; }   // 0x013BABB0 ("ATTACK_PATTERN_CONTINUOUS")

void CCombatManager::RegisterAttackedCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked)
{
    std::map<unsigned __int64, CCombatantInfo>::iterator it = Combatants.find(attacked.GetUniqueID());
    if (it == Combatants.end()) {
        CCombatantInfo info;
        info.Parent = &attacked;
        info.AttackerInfo.Attacked = 0;
        std::pair<std::map<unsigned __int64, CCombatantInfo>::iterator, bool> result =
            Combatants.insert(std::pair<const unsigned __int64, CCombatantInfo>(attacked.GetUniqueID(), info));
        it = result.first;
    }
    CCombatantInfo& info = it->second;
    info.DefenderInfo.Attackers.insert(std::pair<const unsigned __int64, CThingCreatureBase*>(attacker.GetUniqueID(), &attacker));
    CDefPointer<const CAttackPatternDef> pattern;
    World.PeekDefinitionManager().GetDef(DEFAULT_ATTACK_PATTERN_DEF_NAME, &pattern);
    ResetDefenderAttackPattern(info, pattern);
    attacked.MeleeAttacked = true;
}
