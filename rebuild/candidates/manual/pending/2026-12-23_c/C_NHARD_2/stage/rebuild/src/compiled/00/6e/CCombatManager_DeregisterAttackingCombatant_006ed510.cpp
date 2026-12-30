// CCombatManager::DeregisterAttackingCombatant(CThingCreatureBase& attacker) -- takes an attacker out of its fight: the defender forgets it (and leaves the fight when it was the last one), its combat sequences go, a bow is reset, the weapon is put back, the attacked creature is out of danger
// Leaf: ?DeregisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006ED510, 941 bytes.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x024145F0).
// DisplayCombatTrace is empty in Fable.exe; the texts for it are still built.
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_CCOMBATMANAGER_UNSHEATH
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK
#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKING_CALLEES
#define FABLE_RETAIL_CTCWEAPON_RESETAIMING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_EQ
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CDefString.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCStealth.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CCombatManager.h"

CCharString __fastcall GFIntToCharString(long value);

void CCombatManager::DeregisterAttackingCombatant(CThingCreatureBase& attacker)
{
    CCombatantInfo& info = Combatants.find(attacker.GetUniqueID())->second;
    CThingCreatureBase& attacked = *info.AttackerInfo.Attacked;
    CCombatantInfo& attacked_info = Combatants.find(attacked.GetUniqueID())->second;
    if (attacked_info.DefenderInfo.PLastAttacker == &attacker) {
        attacked_info.DefenderInfo.PLastAttacker = 0;
        if (info.AttackerInfo.CurrentSequence >= 0) {
            CCombatSequenceBase& sequence = *info.AttackerInfo.CombatSequences[info.AttackerInfo.CurrentSequence];
            if (sequence.IsMeleeSequence() || sequence.IsBreakIntoMeleeSequence())
                IncrementDefenderAttackPattern(attacked_info);
        }
    }
    DisplayCombatTrace("Deregistering combatant " + attacker.GetDefName() + " was attacking " + info.AttackerInfo.Attacked->GetDefName()
        + " (who has " + GFIntToCharString(attacked_info.DefenderInfo.Attackers.size() - 1) + " things still attacking)");
    attacked_info.DefenderInfo.Attackers.erase(attacker.GetUniqueID());
    if (attacked_info.DefenderInfo.Attackers.empty()) {
        DeregisterAttackedCombatant(attacked);
    } else {
        DisplayCombatTrace("deregistered guy but defender is still has " + GFIntToCharString(attacked_info.DefenderInfo.Attackers.size()) + " attackers");
        UpdateAttackingCombatantsList(attacked_info, true);
    }
    info.AttackerInfo.CombatSequences.clear();
    info.AttackerInfo.Attacked = 0;
    attacker.MeleeAttacker = false;
    if (!attacker.IsInMeleeAsAttacked()) {
        Combatants.erase(attacker.GetUniqueID());
        const CTCCarrying* carrying;
        if (attacker.PeekTC(TCI_CARRYING, &carrying)) {
            CThing* item = carrying->GetThingInPrimarySlot();
            CTCWeapon* weapon;
            if (IS_THING_ALIVE(item) && item->GetTC(TCI_WEAPON, &weapon)) {
                if (weapon->IsProjectileWeapon())
                    weapon->ResetAiming();
            }
        }
        const CThingCreatureDef* def = GFDebugPDynamicCast(attacker.GetPBaseDef().Get(), (const CThingCreatureDef*)0);
        if (def->UnsheatheWeaponsAutomatically)
            CreatureUnsheathWeapon(attacker, UNSHEATHE_DEFAULT_WEAPON);
    }
    CTCStealth* stealth;
    if (attacked.GetTC(&stealth))
        stealth->SetAsInDanger(attacker, NStealth::DANGER_STATUS_NULL);
}
