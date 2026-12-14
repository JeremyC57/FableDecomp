// Leaf: ?IsDefenderDueForAttack@CCombatManager@@QBE_NABUCCombatantInfo@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CCOMBATMANAGER_GETCOMBATANTINFO_INLINE
#define FABLE_RETAIL_CCOMBATMANAGER_ISDEFENDERDUEFORATTACK
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "engine/CThingCreatureBase.h"
#include "engine/CDefString.h"
#include "engine/CCombatManager.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CAttackPatternDef.h"
#include "engine/NCreatureMode.h"

bool CCombatManager::IsDefenderDueForAttack(const CCombatantInfo& defender_info) const
{
    if (!NCreatureMode::IsAbleToBeAttacked(*defender_info.Parent)) {
        DisplayCombatTrace(defender_info.Parent->GetDefName() + " - not attack - based on : mode");
        return false;
    }
    if (defender_info.DefenderInfo.Attackers.size() > 1) {
        typedef std::map<unsigned __int64,CThingCreatureBase*> Attackers;
        const Attackers& attackers = defender_info.DefenderInfo.Attackers;
        for (Attackers::const_iterator it = attackers.begin(); it != attackers.end(); ++it) {
            const CThingCreatureBase& attacker = *it->second;
            const CCombatantInfo& att_inf = GetCombatantInfo(attacker);
            if (att_inf.AttackerInfo.CurrentSequence >= 0) {
                const CCombatSequenceBase& comb_seq = *att_inf.AttackerInfo.CombatSequences[att_inf.AttackerInfo.CurrentSequence];
                if ((comb_seq.IsMeleeSequence() || comb_seq.IsBreakIntoMeleeSequence()) && comb_seq.IsRunning()) {
                    DisplayCombatTrace(defender_info.Parent->GetDefName() + " - not attack - based on : other attackers");
                    return false;
                }
            }
        }
    }
    if (defender_info.DefenderInfo.PAttackPattern->AttackPattern[defender_info.DefenderInfo.AttackPatternIndex] <= 0) {
        DisplayCombatTrace(defender_info.Parent->GetDefName() + " - not attack - based on : attack patterns");
        return false;
    }
    return true;
}
