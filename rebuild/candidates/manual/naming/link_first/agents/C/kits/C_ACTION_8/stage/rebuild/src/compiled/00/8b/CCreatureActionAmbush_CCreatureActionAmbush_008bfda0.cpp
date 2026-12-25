// CCreatureAction_Ambush::CCreatureAction_Ambush(CThingCreatureBase*, CThing*, const C3DVector&) -- base CCombatActionBase(owner, target, 250, zeroed CSoundPair), own vtable (0x0127FF14), JumpDest copied from the argument
// Leaf: ??0CCreatureAction_Ambush@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFDA0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30
// Shape: the vtable store precedes the three dword copies of the vector (ecx/edx/eax): the init-list copy of the member
// through C3DVector's inlined memberwise copy constructor (a plain POD assignment addresses the member with `lea`
// and stores through it instead). JumpDest is the engine-header name (PDB +0x12c; retail
// CCombatActionBase is 0x114 bytes, so +0x114 here). `ret 0Ch`: three arguments.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_AMBUSH_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_AMBUSH_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_Ambush.h"
CCreatureAction_Ambush::CCreatureAction_Ambush(CThingCreatureBase& owner, CThing& target, const C3DVector& jumpDest)
    : CCombatActionBase(owner, target, 250, CSoundPair())
    , JumpDest(jumpDest)
{
}
