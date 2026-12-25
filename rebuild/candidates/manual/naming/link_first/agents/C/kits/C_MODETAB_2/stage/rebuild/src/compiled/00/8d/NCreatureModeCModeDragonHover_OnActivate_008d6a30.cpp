// NCreatureMode::CModeDragonHover::OnActivate() -- the stand mode's own OnActivate, then the dragon is made no target of epic spells (tail call)
// Leaf: ?OnActivate@CModeDragonHover@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6A30. Callees: CModeStandBase::OnActivate 0x008621A0, CTCWillResponse::SetThingIsEpicSpellable(CThing*, bool) 0x007E4330.
// Name (account C, 2026-12-24): Ego_r.pdb + FableWin.pdb; slot 5 of the class table 0x0126845C (RTTI .?AVCModeDragonHover@NCreatureMode@@). Was the stand-in @FableDestValV_008d6a30@4 on overlay types; now on the shared headers.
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
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#define FABLE_RETAIL_CTCWILLRESPONSE_EPICSPELLABLE_SET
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
#include "engine/NCreatureMode_CModeDragonHover.h"
#include "engine/CTCWillResponse.h"
void NCreatureMode::CModeDragonHover::OnActivate()
{
    CModeStandBase::OnActivate();
    CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false);
}
