// Leaf: ??0CCreatureAction_DuckAndCover@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z
// CCreatureAction_DuckAndCover::CCreatureAction_DuckAndCover(CThingCreatureBase&, const C3DVector&) --
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009717A0, length 112 bytes, `ret 8`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CCharString::~CCharString @ 0x0099EAE0. Own vtable 0x012974A4.
// Shape: base call as in the landed SnapDragon family (implicit literal temporary, hidden-pointer CSoundPair, string
//   destroyed after the base); then the vtable store and the three dwords of the position argument copied straight
//   into +0x114..+0x11c (ecx/edx/eax): three scalar members
//   (a struct member is addressed once with `lea` and copied through it).
// Class: engine/CCreatureAction_DuckAndCover.h; the retail CCombatActionBase is 0x114 bytes.
// Name fix (agentNF24): own symbol takes the owner by reference, as both PDBs spell it: ??0CCreatureAction_DuckAndCover@@QAE@AAVCThingCreatureBase@@ABVC3DVector@@@Z (was PAV); landed 0x009711D0 binds it through engine/CCreatureAction_DuckAndCover.h
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_DUCKANDCOVER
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
#define FABLE_RETAIL_CCREATUREACTION_DUCKANDCOVER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DuckAndCover.h"
CCreatureAction_DuckAndCover::CCreatureAction_DuckAndCover(CThingCreatureBase& owner, const C3DVector& pos)
    : CCombatActionBase(owner, 150, GetSoundPair(owner, "SWORD_SWING"))
    , FacingDirection(pos)
{
}
