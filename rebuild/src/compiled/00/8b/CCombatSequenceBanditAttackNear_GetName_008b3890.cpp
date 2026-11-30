// Leaf: ?GetName@CCombatSequence_BanditAttackNear@@UBE?AVCCharString@@XZ
// CCombatSequence_BanditAttackNear::GetName  @ 0x008b3890
// Returns a CCharString by value constructed from a fixed string literal.
// The 'this' pointer is unused; the function just builds a constant name
// string into the hidden struct-return buffer.
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCombatSequence_BanditAttackNear.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOMBATSEQUENCE_BANDITATTACKNEAR_VIRTUAL_MODEL FABLE_RETAIL_CCOMBATSEQUENCEBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?GetName@CCombatSequence_BanditAttackNear@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITATTACKNEAR_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_BanditAttackNear.h"

CCharString CCombatSequence_BanditAttackNear::GetName() const
{
	return CCharString("COMBAT_SEQUENCE_BANDIT_ATTACK_SHORT", -1);
}
