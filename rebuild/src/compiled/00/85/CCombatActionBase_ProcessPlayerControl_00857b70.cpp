// CCombatActionBase::ProcessPlayerControl() -- once the last strike of the action is over, a player who pushes his creature away ends the action
// Leaf: ?ProcessPlayerControl@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00857B70.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThingPlayerCreature::GetCurrentRelativeMovementAngleXY 0x006A9640, C3DVector::RotateXY 0x00A14040,
//   the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCCombat::ResetComboChainPos 0x00733210.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_RESETCOMBO
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCCombat.h"
#include "engine/CMainGameComponent.h"

void CCombatActionBase::ProcessPlayerControl()
{
    const CThingPlayerCreature* creature = static_cast<const CThingPlayerCreature*>(PCreature.Get());
    if (IsStrikeEventFinishedBeingActive()) {
        float frames_per_second = (float)CMainGameComponent::GetConstantFPS();
        long after_strike = LastStrikeEventEndTime + 1;
        if (TotalTime - after_strike > (long)(frames_per_second * 0.33333f)) {
            C3DVector movement(creature->GetLastRelativeMovementAcceleration());
            if (movement.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
                float angle = creature->GetCurrentRelativeMovementAngleXY();
                movement.RotateXY(angle);
                if (FramesRunning - after_strike > (long)(frames_per_second * 0.4f)) {
                    FinishAction();
                    CTCCombat* tc_combat;
                    PCreature->GetTC(TCI_COMBAT, &tc_combat);
                    tc_combat->ResetComboChainPos();
                }
            }
        }
    }
}
