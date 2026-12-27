// CCreatureAction_ScorpionRecover::Initialise() -- the base Initialise, then the creature is set as drawable
// Leaf: ?Initialise@CCreatureAction_ScorpionRecover@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C3EE0, 27 bytes, thiscall, plain `ret`.
// Identity: slot 12 of the class table 0x01286724 (RTTI .?AVCCreatureAction_ScorpionRecover@@); Ego_r.pdb, FableWin.pdb.
// Callees: CCombatActionBase::Initialise @ 0x00857520, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature +0x08), then slot 28 (+0x70) of the creature,
//   CThing::SetAsDrawable(bool).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONRECOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONRECOVER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionRecover.h"
void CCreatureAction_ScorpionRecover::Initialise()
{
    CCombatActionBase::Initialise();
    PCreature->SetAsDrawable(true);
}
