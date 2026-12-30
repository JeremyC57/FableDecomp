// std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::`scalar deleting destructor'(unsigned int flags) -- the list destructor (inline: ~_List_base 0x004DB5BB), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076FDE0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_weapon_trail.obj, symbol 322); one PDB set is enough. The unit is tc_weapon_trail
//   (neighbours 0x0076FD40, 0x0076FE10, 0x0076FF90 are members of list<CWeaponTrailEntry>); FableWin has the name in tc_weapon_trail.obj. The
//   second body over the same ~_List_base, 0x004DFD8A, is ??_GCFlash.
// Callees: ??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ 0x004DB5BB, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_WEAPON_TRAIL_NODE_DEALLOCATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#include "stlport/fable_containers.h"
typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
