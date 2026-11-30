// Leaf: ?GetName@CCombatSequence_BanditUnblockableAttack@@UBE?AVCCharString@@XZ
// CCombatSequence_BanditUnblockableAttack::GetName -> CCharString by value
// retail 0x008b35b0
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCombatSequence_BanditUnblockableAttack.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOMBATSEQUENCE_BANDITUNBLOCKABLEATTACK_VIRTUAL_MODEL FABLE_RETAIL_CCOMBATSEQUENCEBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?GetName@CCombatSequence_BanditUnblockableAttack@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITUNBLOCKABLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_BanditUnblockableAttack.h"

CCharString CCombatSequence_BanditUnblockableAttack::GetName() const {
    return CCharString("COMBAT_SEQUENCE_BANDIT_UNBLOCKABLE", -1);
}
