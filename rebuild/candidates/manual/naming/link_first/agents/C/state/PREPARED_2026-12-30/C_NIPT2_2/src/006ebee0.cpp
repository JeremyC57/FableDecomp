// CCombatRing::AssignAttackerToProng(CProng* prong, CThingCreatureBase* attacker, CAttackingCombatantInfo* info, bool outerRing) -- put the attacker on the prong, grow the ring thickness to fit it, and have the combat manager unsheathe its weapon (type 5 on an outer ring, 4 otherwise)
// Leaf: ?AssignAttackerToProng@CCombatRing@CDefendingCombatantInfo@@AAEXPAVCProng@2@PAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EBEE0, 141 bytes (144 with padding).
// Callees: CProng::SetPOccupyingAttacker 0x006F17A0, CThingCreatureBase::GetCombatTypeDef 0x00666D10,
//          CThingCreatureBase::GetCombatManager 0x00661ED0, CCombatManager::CreatureUnsheathWeapon 0x006EBDD0.
//          Float pool 0x0125AADC = 1.5f.
// Shape: a ring other than the first (Index != 0) is sized by the attacker's diameter times 1.5, the first ring by the combat type def's FrontFarLimit
// (+0x6C); both only make the ring thicker. The weapon call is written in each arm, as retail repeats the call and the return.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG_SETTERS
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATMANAGER_UNSHEATH
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_DIAMETER
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CAttackingCombatantInfo.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCombatManager.h"
#include "engine/CDefendingCombatantInfo.h"

void CDefendingCombatantInfo::CCombatRing::AssignAttackerToProng(CProng* prong, CThingCreatureBase* attacker, CAttackingCombatantInfo* attacker_info, bool outer_ring)
{
    attacker_info->CombatWheelRingIndex = Index;
    prong->SetPOccupyingAttacker(*attacker);
    if (Index != 0) {
        float size = attacker->GetPhysicsTC()->GetDiameter();
        if (size > RingThickness)
            RingThickness = size * 1.5f;
    } else {
        float size = attacker->GetCombatTypeDef().FrontFarLimit;
        if (size > RingThickness)
            RingThickness = size;
    }
    if (outer_ring)
        attacker->GetCombatManager().CreatureUnsheathWeapon(*attacker, UNSHEATHE_RANGED_WEAPON);
    else
        attacker->GetCombatManager().CreatureUnsheathWeapon(*attacker, UNSHEATHE_MELEE_WEAPON);
}
