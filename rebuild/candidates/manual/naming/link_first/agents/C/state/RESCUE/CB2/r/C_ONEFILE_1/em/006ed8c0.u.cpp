// CCombatManager::DeregisterAttackedCombatant(CThingCreatureBase& attacked) -- look the creature's combatant record up; while it still has attackers, deregister each (the record goes once the last attacker leaves, so the function returns then); with none, clear its last attacker, attack pattern and index, drop its MeleeAttacked bit and, when it is no attacker itself, erase its record
// Leaf: ?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006ED8C0, length 242 bytes (`ret 4`). Name: Ego_r.pdb and FableWin.pdb (private, a reference); no overload.
// Callees: Combatants: _M_find 0x006F0250, erase(key) 0x006F50B0; DeregisterAttackingCombatant 0x006ED510 (declared only: Fable.exe calls it); CBaseIntelligentPointer constructor
//   0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, destructor 0x00A01C10 (the assignment of 0 to PLastAttacker goes through a temporary, class table 0x01238C6C); slot 1 of the
//   attack pattern; CThingCreatureBase::IsInMeleeAsAttacker 0x00662410.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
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
#define FABLE_RETAIL_CDEFPOINTER_RESET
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

void CCombatManager::DeregisterAttackedCombatant(CThingCreatureBase& attacked)
{
    CCombatantInfo& info = Combatants.find((unsigned long)attacked.GetUniqueID())->second;
    long count = info.DefenderInfo.Attackers.size();
    while (count > 0) {
        DeregisterAttackingCombatant(*info.DefenderInfo.Attackers.begin()->second);
        --count;
        if (count == 0)
            return;
    }
    info.DefenderInfo.PLastAttacker = 0;
    info.DefenderInfo.PAttackPattern.Reset(0);
    info.DefenderInfo.AttackPatternIndex = -1;
    attacked.MeleeAttacked = false;
    if (!attacked.IsInMeleeAsAttacker())
        Combatants.erase(attacked.GetUniqueID());
}
