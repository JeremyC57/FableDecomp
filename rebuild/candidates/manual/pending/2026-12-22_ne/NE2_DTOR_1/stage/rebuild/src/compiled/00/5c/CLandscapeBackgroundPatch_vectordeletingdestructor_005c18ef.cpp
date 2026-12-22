// std::vector<CCharString>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00414EA0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C18EF, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_inventory_base.obj, symbol 295); one PDB set is enough. No other deleting destructor calls
//   that destructor. Calls 00414ea0, landed ??1?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ the row lies in the
//   tc_inventory_base.obj run (0x005C18C6 / 0x005C190B vector<CItem> helpers, 0x005C18E3 CPerItemData), and FableWin has the name in
//   tc_inventory_base.obj; no other ??_G class of the PDBs has only a vector<CCharString> to destroy.
// Callees: ??1?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ 0x00414EA0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::vector<CCharString> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
