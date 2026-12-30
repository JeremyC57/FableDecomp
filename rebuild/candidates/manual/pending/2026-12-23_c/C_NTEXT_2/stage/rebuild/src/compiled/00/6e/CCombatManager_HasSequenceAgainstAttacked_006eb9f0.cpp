// CCombatManager::HasSequenceAgainstAttacked(const CThingCreatureBase& creature) -- whether the creature has a combat sequence against the one it attacks
// Leaf: ?HasSequenceAgainstAttacked@CCombatManager@@QAE_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EB9F0, `ret 4`.
// Callees: the find of the Combatants map (_M_find, twice), GetBestSequenceIndexAttackerOnDefender 0x006EAE20.
// The name is descriptive: no PDB has one for it.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CCOMBATMANAGER_HASSEQUENCEAGAINSTATTACKED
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
#define FABLE_RETAIL_CCOMBATANTINFO_COPIES_OUTOFLINE
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include <new>
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"

bool CCombatManager::HasSequenceAgainstAttacked(const CThingCreatureBase& creature)
{
    CCombatantInfo& attacker = Combatants.find(creature.GetUniqueID())->second;
    const CThingCreatureBase& attacked = *attacker.AttackerInfo.Attacked;
    CCombatantInfo& defender = Combatants.find(attacked.GetUniqueID())->second;
    return GetBestSequenceIndexAttackerOnDefender(attacker, defender) >= 0 ? true : false;
}
