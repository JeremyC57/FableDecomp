// CCombatManager::RegisterAttackingCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool using_combat_wheel) -- enters the attacker with its target and its sequences
// Leaf: ?RegisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EDA80, `ret 0Ch`.
// Callees: CThingCreatureBase::IsInMeleeAsAttacker 0x00662410, DeregisterAttackingCombatant 0x006ED510, RegisterAttackedCombatant 0x006ED270,
//   the find and insert of the Combatants map, CCombatantInfo() 0x006F4A00, its copy 0x006F4990 and the destructors of its parts,
//   FillCombatSequenceList 0x006EC4F0, the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCStealth::SetAsInDanger.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKEDCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKINGCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_FILLCOMBATSEQUENCELIST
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
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include <new>
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CTCStealth.h"

void CCombatManager::RegisterAttackingCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool using_combat_wheel)
{
    if (attacker.IsInMeleeAsAttacker()) {
        DeregisterAttackingCombatant(attacker);
        if (Combatants.find(attacked.GetUniqueID()) == Combatants.end())
            RegisterAttackedCombatant(attacker, attacked);
    }
    std::map<unsigned __int64, CCombatantInfo>::iterator it = Combatants.find(attacker.GetUniqueID());
    if (it == Combatants.end()) {
        CCombatantInfo info;
        info.Parent = &attacker;
        std::pair<std::map<unsigned __int64, CCombatantInfo>::iterator, bool> result =
            Combatants.insert(std::pair<const unsigned __int64, CCombatantInfo>(attacker.GetUniqueID(), info));
        it = result.first;
    }
    CCombatantInfo& info = it->second;
    FillCombatSequenceList(attacker, attacked, info.AttackerInfo.CombatSequences);
    info.AttackerInfo.Attacked = &attacked;
    info.AttackerInfo.AttackerNumber = Combatants.find(attacked.GetUniqueID())->second.DefenderInfo.Attackers.size();
    info.AttackerInfo.CurrentSequence = -1;
    info.AttackerInfo.CombatWheelRingIndex = -1;
    info.AttackerInfo.PreferredAttackDollySet = false;
    info.AttackerInfo.PreferredAttackDollyTimer = -1;
    info.AttackerInfo.UsingCombatWheel = using_combat_wheel;
    attacker.MeleeAttacker = true;
    CTCStealth* tc_stealth;
    if (attacked.GetTC(TCI_STEALTH, &tc_stealth))
        tc_stealth->SetAsInDanger(attacker, NStealth::DANGER_STATUS_COMBAT);
}
