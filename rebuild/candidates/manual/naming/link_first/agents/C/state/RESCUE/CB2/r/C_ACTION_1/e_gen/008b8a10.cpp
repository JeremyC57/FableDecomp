// CCreatureAction_ProjectileCrouch::CCreatureAction_ProjectileCrouch(const CCreatureAction_ProjectileCrouch& other) -- copy constructor: the CCombatActionBase copy, this class's vtable, then TurnToFaceTarget, FacePos memberwise
// Leaf: ??0CCreatureAction_ProjectileCrouch@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8A10, 75 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x0127AC94 whose RTTI is .?AVCCreatureAction_ProjectileCrouch@@; FableWin.pdb ??0CCreatureAction_ProjectileCrouch@@QAE@ABV0@@Z (donor 0x029FE890);
//   only caller the landed CCreatureAction_ProjectileCrouch::Clone 0x008B89E0 (which names this callee); members are Ego_r.pdb's at retail offsets
//   (PDB - 0x18: the CCombatActionBase shrink).
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Shape (family K038, representative 0x008B8A10): the compiler's memberwise copy (written out as the init list it
//   generates): base copy constructor out of line, the vtable store, each member in declaration order (a C3DVector as
//   its three words through C3DVector's inline user copy constructor -- a trivial C3DVector copy re-bases both
//   pointers instead of using direct offsets).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_COPY_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_CLASS
#define FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_VIRTUALS
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ProjectileCrouch.h"
CCreatureAction_ProjectileCrouch::CCreatureAction_ProjectileCrouch(const CCreatureAction_ProjectileCrouch& other)
    : CCombatActionBase(other)
    , TurnToFaceTarget(other.TurnToFaceTarget)
    , FacePos(other.FacePos)
{
}
