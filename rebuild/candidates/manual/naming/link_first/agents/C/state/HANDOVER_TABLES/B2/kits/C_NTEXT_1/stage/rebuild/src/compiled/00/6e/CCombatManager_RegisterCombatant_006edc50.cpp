// CCombatManager::RegisterCombatant(attacker, attacked, flag) -- starts a fight: builds a trace line, whose output is compiled out, then registers both sides and updates the attackers of the attacked
// Leaf: ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x006EDC50, 328 bytes.
// Callees: CThing::GetDefName 0x004C7CC0, CDefStringTable::GetString 0x009D49B0, CWorld::GetFrameAsString 0x0049D880, RegisterAttackedCombatant
// 0x006ED270, RegisterAttackingCombatant 0x006EDA80, UpdateAttackingCombatantsList 0x006ED030.
// GetWorld and DisplayCombatTrace (empty in the release build) are inline members, expanded in Fable.exe. The lookup in the last line is the body of
// the private GetCombatantInfo 0x006E9390, an ordinary function of combat_manager.cpp that Fable.exe expands: a call would need a second definition here.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GETFRAMEASSTRING
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKEDCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERATTACKINGCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT
#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"

CCharString FABLE_FASTCALL operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right);   // 0x0099F570

void CCombatManager::RegisterCombatant(CThingCreatureBase& attacker, CThingCreatureBase& attacked, bool flag)
{
    CCharString attacker_name = attacker.GetDefName();
    CCharString attacked_name = attacked.GetDefName();
    DisplayCombatTrace(attacker_name + " attacking " + attacked_name + " on frame " + GetWorld().GetFrameAsString());
    RegisterAttackedCombatant(attacker, attacked);
    RegisterAttackingCombatant(attacker, attacked, flag);
    UpdateAttackingCombatantsList(Combatants.find(attacked.GetUniqueID())->second, true);
}
