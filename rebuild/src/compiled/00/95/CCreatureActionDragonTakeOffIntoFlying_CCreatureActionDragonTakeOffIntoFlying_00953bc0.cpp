// Leaf: ??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@ABV0@@Z
// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test uses a copy_model stand-in)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(const CCreatureAction_DragonTakeOffIntoFlying&)
//   -- member-wise copy: combat-action base, the three points, the movement-point vector, the flag and the counted end action
// Retail: Fable.exe (TLC, VC7.1) @ 0x00953BC0, 0xC1 bytes. Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&)
//   0x0062F3B0 (manifest), the STLport vector<C3DVector> copy ctor 0x006F0810 (label "Vector_CopyFrom"); vtable
//   0x01293A7C = CCreatureAction_DragonTakeOffIntoFlying.
// Layout: PDB (Ego_r) names/types; the TLC CCombatActionBase is 0x114 bytes (PDB 0x12c), so retail offset = PDB - 0x18:
//   Dest +0x114, StartPos +0x120, PreviousPoint +0x12c, MovementPoints +0x138 (12-byte STLport vector), UsePreviousPoint
//   +0x144, PEndAction +0x148 (CCountedPointer: Data, Info; the shared CCPPointerInfo keeps RefCount at +0).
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_COPYCTOR_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureAction_DragonTakeOffIntoFlying.h"
CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(const CCreatureAction_DragonTakeOffIntoFlying& o)
    : CCombatActionBase(o), Dest(o.Dest), StartPos(o.StartPos), PreviousPoint(o.PreviousPoint),
      MovementPoints(o.MovementPoints), UsePreviousPoint(o.UsePreviousPoint), PEndAction(o.PEndAction)
{
}