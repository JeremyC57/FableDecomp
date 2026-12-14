// CCombatManager::IsDefenderDueForAttack(const CCombatantInfo&) const -- a defender may be attacked now only when it is attackable, none of its other attackers is already running a melee or ranged sequence, and its attack pattern's current entry is an attack; each refusal builds (and drops) a "<def name> - not attack - based on : ..." trace string
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E97F0, 358 bytes (368 with padding). `ret 4`.
// Callees: `__fastcall` NCreatureMode::IsAbleToBeAttacked(const CThing&) 0x0085FB30; CThing::GetDefName 0x004C7CC0
//          (CDefString by hidden pointer), CDefStringTable::GetString 0x009D49B0 on the table 0x013CA828,
//          `__fastcall` operator+(const CCharString&, const char*) 0x0099F600, ~CCharString 0x0099EAE0; the attacker
//          map's out-of-line iterator increment 0x006EF790 and the combatant map's find 0x006F0250; the sequence's
//          virtual slots 7 (+0x1c) and 8 (+0x20). Literals " - not attack - based on : mode" 0x01261E28,
//          "... : attack patterns" 0x01261DFC, "... : other attackers" 0x01261DD0.
//
// Shape: each trace is a block with the looked-up name and the message as NAMED locals handed to an inline no-op
// (the debug output is compiled out but its argument is still built and destroyed): the name lands in the dead
// argument slot and is passed by `lea`, and the message keeps its own frame slot (a temporary message lets VC7.1
// share it with the CDefString temporary, giving an 8-byte frame). The other-attackers walk is a __forceinline
// predicate, so its refusal block sits after the loop (iterator in the dead argument slot, increment out of line)
// and is cross-jumped with the attack-pattern block; each attacker's UniqueID goes to the inline GetCombatantInfo
// (find, no end test, as the landed 0x006E9E40). The final test is `<= 0` so `return true` is the last block.
// Layout: the retail CCombatantInfo of the landed rows (0x006E86A0, 0x006E9E40): Parent +0, CurrentSequence +0x24,
// CombatSequences +0x28, DefenderInfo.Attackers {header +0x34, count +0x38}, PAttackPattern +0x64,
// AttackPatternIndex +0x68; CAttackPatternDef::AttackPattern +0x3c; CCombatManager::Combatants +0x10.
// Name fix (agentNF5 2026-11-10): CDefStringTable::GetString 0x009D49B0 is ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z (Ego_r.pdb / FableWin.pdb): const, takes the long table index (the CDefString's one word).
// Name fix (NF199, 2026-11-20, q4389): the invented CRetailRbMap_UID_CombatantInfo stand-in is replaced by the STLport map<unsigned __int64,
//   CCombatantInfo> (stlport/fable_map.h); find's out-of-line _M_find<unsigned __int64> 0x006F0250 is declared only (FABLE_RETAIL_STLP_TREE_MFIND_DECL, FABLE_RETAIL_STLP_TREE_CONSTFIND for the const find), so the call binds the self row's member-template spelling.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006e97f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
