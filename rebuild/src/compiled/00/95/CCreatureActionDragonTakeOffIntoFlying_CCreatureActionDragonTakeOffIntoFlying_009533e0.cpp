// CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase*, const vector<C3DVector>&) -- combat action with the SWORD_SWING sound pair (action code 250), copies the movement points, UsePreviousPoint = true, empty end-action pointer
// Leaf: ??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@AAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009533E0, length 119 bytes, `ret 8`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::~CCharString @ 0x0099EAE0, the out-of-line copy constructor of the 12-byte retail
//          vector<C3DVector> @ 0x006F0810 (landed CBasicShape model). Own vtable 0x01293A7C.
// Shape: base call as in the landed SnapDragon family (implicit literal temporary, hidden-pointer CSoundPair); the
//   vtable store is scheduled between the vector-copy argument push and the copy call; then the initialisers in
//   declaration order: UsePreviousPoint byte 1, and the CCountedPointer's inline constructor zeroing Data/Info from
//   one zero register.
// Layout: engine/CCreatureAction_DragonTakeOffIntoFlying.h is the PDB build (base 0x12c, 16-byte vectors): the retail
//   base is 0x114 and the vector 12 bytes, so MovementPoints sits at +0x138, UsePreviousPoint at +0x144 and the
//   PEndAction counted pointer at +0x148 here (the Dest/StartPos/PreviousPoint vectors at +0x114..+0x137 are untouched).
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
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_TYPED_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_DRAGONTAKEOFFINTOFLYING_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureAction_DragonTakeOffIntoFlying.h"
CCreatureAction_DragonTakeOffIntoFlying::CCreatureAction_DragonTakeOffIntoFlying(CThingCreatureBase& creature, std::vector<C3DVector>& movement_points)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
    , MovementPoints(movement_points)
    , UsePreviousPoint(true)
{
}
