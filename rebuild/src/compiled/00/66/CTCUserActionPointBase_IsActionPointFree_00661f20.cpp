// CThingCreatureBase::HasQueuedActions() const -- the creature's queued-action list (PQueuedActions +0x108) is non-empty
// Leaf: ?HasQueuedActions@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661F20, 18 bytes (`ret`). Ego_r.pdb 0x0053CD70 + FableWin.pdb 0x01D93C10
//   ?HasQueuedActions@CThingCreatureBase@@QBE_NXZ; bound so by the landed caller 0x007332A0 CTCCombat::SetPossibleQueuedAction.
// Port + respell (agent BEH35, 2026-12-07): was the stand-in ?IsActionPointFree@CTCUserActionPointBase_Retail@@QAE_NXZ (a row-local struct with a
//   list "Users" at +0x108; the manifest label CTCUserActionPointBase::IsActionPointFree was propagated). Class model: engine/CThingCreatureBase.h
//   retail branch (PQueuedActions, std::list<CCountedPointer<CCreatureActionBase> > at +0x108) with the add-only _HASQUEUEDACTIONS opt-in.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HASQUEUEDACTIONS
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"

bool CThingCreatureBase::HasQueuedActions() const
{
    return !PQueuedActions.empty();
}
