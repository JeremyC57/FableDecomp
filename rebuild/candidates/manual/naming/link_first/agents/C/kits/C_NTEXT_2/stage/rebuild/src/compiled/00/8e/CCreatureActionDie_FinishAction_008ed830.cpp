// CCreatureAction_Die::FinishAction() -- finishes the action as its base class does, then kills the creature
// Leaf: ?FinishAction@CCreatureAction_Die@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008ED830, 27 bytes.
// Callees: CCreatureActionBase::FinishAction 0x00694430, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_DIE
#define FABLE_RETAIL_ACTION_DIE_CLONE_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Die.h"

void CCreatureAction_Die::FinishAction()
{
    CCreatureActionBase::FinishAction();
    PCreature->Kill(true);
}
