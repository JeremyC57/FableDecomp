// NCreatureMode::CModeScreamerAggressive::OnDeactivate() -- kill a live effect, clear the target, disable melee readiness and deactivate the stand state.
// Leaf: ?OnDeactivate@CModeScreamerAggressive@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DA690, 258 bytes; slot 6 of the vftable 0x012681EC.
// Name: Ego_r.pdb and FableWin.pdb. Class from engine/NCreatureMode_CModeScreamerAggressive.h, as the landed OnActivate 0x008DA410;
//   the row had flattened local models (ModeScreamer, ModeStandNative, ThingNative, IntelligentThingPointer).
// Callees: CBaseIntelligentPointer 0x00A01B10 / 0x00A01B50 / 0x00A01B90 / 0x00A01C10, CThing::Kill 0x004C9B80, CModeStandBase::OnDeactivate 0x00861D00.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_READYFORMELEE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CTCCombat.h"
#include "engine/NCreatureMode_CModeScreamerAggressive.h"
#include "engine/ThingAlive.h"
void NCreatureMode::CModeScreamerAggressive::OnDeactivate()
{
    if (IS_THING_ALIVE(PEffect)) {
        PEffect->Kill(true);
        PEffect = CIntelligentPointer<CThing>(0);
    }
    PTarget = CIntelligentPointer<CThing>(0);
    CTCCombat* pcombat;
    GetParentThing().GetTC(&pcombat);
    pcombat->SetIsReadyForMelee(false);
    CModeStandBase::OnDeactivate();
}
