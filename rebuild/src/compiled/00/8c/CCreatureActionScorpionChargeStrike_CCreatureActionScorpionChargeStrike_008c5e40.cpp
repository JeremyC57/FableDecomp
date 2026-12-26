// CCreatureAction_ScorpionChargeStrike::CCreatureAction_ScorpionChargeStrike(const CCreatureAction_ScorpionChargeStrike& other) -- copy constructor: the CCombatActionBase copy, this class's vtable, then ChargeDistance, StartPos memberwise
// Leaf: ??0CCreatureAction_ScorpionChargeStrike@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C5E40, 75 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x01281184 whose RTTI is .?AVCCreatureAction_ScorpionChargeStrike@@; FableWin.pdb ??0CCreatureAction_ScorpionChargeStrike@@QAE@ABV0@@Z (donor 0x02A23E90);
//   only caller the landed CCreatureAction_ScorpionChargeStrike::Clone 0x008C5E10 (which names this callee); members are Ego_r.pdb's at retail offsets
//   (PDB - 0x18: the CCombatActionBase shrink).
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Shape (family K038, representative 0x008B8A10): the compiler's memberwise copy (written out as the init list it
//   generates): base copy constructor out of line, the vtable store, each member in declaration order (a C3DVector as
//   its three words through C3DVector's inline user copy constructor -- a trivial C3DVector copy re-bases both
//   pointers instead of using direct offsets).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGESTRIKE_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGESTRIKE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionChargeStrike.h"
CCreatureAction_ScorpionChargeStrike::CCreatureAction_ScorpionChargeStrike(const CCreatureAction_ScorpionChargeStrike& other)
    : CCombatActionBase(other)
    , ChargeDistance(other.ChargeDistance)
    , StartPos(other.StartPos)
{
}
