// Leaf: ??0CCreatureActionHero180RunningTurn@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z
// CCreatureActionHero180RunningTurn::CCreatureActionHero180RunningTurn(CThingCreatureBase*, const C3DVector&) -- base CCombatActionBase(owner, 1, zeroed CSoundPair), own vtable (0x0127655C), RequiredFacing copied from the argument
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085BB10, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030
// Shape: the vtable store precedes the three dword copies of the vector (edx/ecx/edx): the init-list copy of the member
// through C3DVector's inlined memberwise copy constructor (a plain POD assignment addresses the member with `lea` and
// stores through it; a body assignment of a class with a user copy constructor has no default constructor to build on).
// RequiredFacing is the engine-header name (PDB +0x12c; retail CCombatActionBase is 0x114 bytes, so +0x114 here).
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
#define FABLE_RETAIL_CCREATUREACTIONHERO180RUNNINGTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTIONHERO180RUNNINGTURN_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureActionHero180RunningTurn.h"
CCreatureActionHero180RunningTurn::CCreatureActionHero180RunningTurn(CThingCreatureBase& owner, const C3DVector& requiredFacing)
    : CCombatActionBase(owner, 1, CSoundPair())
    , RequiredFacing(requiredFacing)
{
}
