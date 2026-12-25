// NCreatureMode::CModeDragonRearUp::OnDeactivate() -- a player creature's suspended AI released, then the stand mode's own OnDeactivate (tail call)
// Leaf: ?OnDeactivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6A10. Callees: CThingAICreature::SuspendAI 0x00833A10, CModeStandBase::OnDeactivate 0x00861D00.
// Name (account C, 2026-12-24): Ego_r.pdb + FableWin.pdb; slot 6 of the class table 0x01268420 (RTTI .?AVCModeDragonRearUp@NCreatureMode@@). Was ?OnDeactivate@CModeDragonRearUp@@QAEXXZ on local classes; now on the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeDragonRearUp.h"
void NCreatureMode::CModeDragonRearUp::OnDeactivate()
{
    if (ParentThing.GetType() == 1)
        ((CThingAICreature&)ParentThing).SuspendAI(false, this);
    CModeStandBase::OnDeactivate();
}
