// NCreatureHitNotification::CFlash::`scalar deleting destructor'(unsigned int flags) -- the destructor (inline down to ~_List_base 0x004DB5BB of the member FlashGeometry), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCFlash@NCreatureHitNotification@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFD8A, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: Ego_r.pdb and FableWin.pdb have this spelling (object debug/tc_register.obj, symbol 6704, release/tc_register.obj, symbol 1524). NOT the
//   list: 0x0076FDE0 is ??_G of list<CWeaponTrailEntry> and one COMDAT has one address. CFlash {list<CWeaponTrailEntry> FlashGeometry; long
//   CreationFrame} (Ego_r layout) has only that member to destroy, vector<CFlash>::~vector 0x004E76FD destroys elements through 0x004DB5BB, and
//   both PDBs define ??_GCFlash in tc_register.obj, the unit of the neighbours.
// Callees: ??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ 0x004DB5BB, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_WEAPON_TRAIL_NODE_DEALLOCATE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CTCCreatureHitNotification.h"

namespace {
void EmitCFlashDeletingDestructor(NCreatureHitNotification::CFlash* p)
{
    p->~CFlash();
}
}
