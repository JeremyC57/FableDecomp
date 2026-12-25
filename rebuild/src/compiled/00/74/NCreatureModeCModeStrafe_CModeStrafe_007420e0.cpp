// NCreatureMode::CModeStrafe::~CModeStrafe() -- release the four projectile-anim counted pointers, destroy the filter and the strafe anim name, then the inlined CModeBase destructor
// Leaf: ??1CModeStrafe@NCreatureMode@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007420E0, 210 bytes (`ret`).
// Callees: operator delete 0x00BFE9BC (the count block), ~CCharString 0x0099EAE0 (filter group, StrafeAnimName,
// the base's WeaponBasedFilter group).
// Vtables stored: 0x0122FFCC (CAnimFilterBase, at +0x2c and +8; held in edi), 0x012673CC (CModeBase); the class's own
// vtable 0x01268588 is not re-stored (modelled `__declspec(novtable)`, as the landed
// CModeDragonFlying destructor 0x00743000).
// Layout (PDB 0x70, matches retail; see the ctor 0x00741FE0): StrafeAnimName +0x20, Filter +0x2c,
// PAnimProjectileAim +0x50, PAnimProjectileBuildUp +0x58, PAnimProjectilePullBack +0x60, PAnimStrafeUpperBody +0x68.
// Shape: each CCountedPointer dtor drops a reference, calls the block's member-function destroy on the item when it
// reaches zero, deletes the block and zeroes both words; members are destroyed in reverse order.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeStrafe.h with the implicit destructor in place of the local copy with a written one and `__declspec(novtable)`: retail stores no table of the class itself, as an implicit destructor does.
//   The base's table 0x012673CC has its 12 slots (it had one).
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeStrafe.h"
namespace {
// Not part of the function: this use makes VC7.1 emit the implicit destructor (as in 0x0073EAC0).
void ReferenceDestructor(NCreatureMode::CModeStrafe* mode)
{
    mode->NCreatureMode::CModeStrafe::~CModeStrafe();
}
}
