// Leaf: ?GetName@CCombatSequence_VillagerAttack@@UBE?AVCCharString@@XZ
// CCombatSequence_VillagerAttack::GetName -> CCharString by value
// retail 0x008b45b0
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCombatSequence_VillagerAttack.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERATTACK_VIRTUAL_MODEL FABLE_RETAIL_CCOMBATSEQUENCEBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?GetName@CCombatSequence_VillagerAttack@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_VillagerAttack.h"

CCharString CCombatSequence_VillagerAttack::GetName() const {
    return CCharString("COMBAT_SEQUENCE_VILLAGER_ATTACK", -1);
}
