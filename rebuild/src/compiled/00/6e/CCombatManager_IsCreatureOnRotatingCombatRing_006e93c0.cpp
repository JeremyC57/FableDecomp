// Leaf: ?IsCreatureOnRotatingCombatRing@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_ISCREATUREONROTATINGCOMBATRING
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_CCOMBATMANAGER_GETCOMBATANTINFO_INLINE
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_GETRING_BODY
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE
#include <math.h>
#include "stlport/fable_containers.h"
extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/GFCos.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCombatManager.h"
bool CCombatManager::IsCreatureOnRotatingCombatRing(const CThingCreatureBase& creature) const
{
    if (creature.IsInMeleeAsAttacker()) {
        const CCombatantInfo& info = GetCombatantInfo(creature);
        unsigned __int64 attackedUID = info.AttackerInfo.Attacked->GetUniqueID();
        long ringIndex = info.AttackerInfo.CombatWheelRingIndex;
        if (ringIndex >= 0) {
            const CCombatantInfo& defenderInfo = Combatants.find(attackedUID)->second;
            if (defenderInfo.DefenderInfo.CombatWheel.GetRing(ringIndex)->IsRotating())
                return true;
        }
    }
    return false;
}