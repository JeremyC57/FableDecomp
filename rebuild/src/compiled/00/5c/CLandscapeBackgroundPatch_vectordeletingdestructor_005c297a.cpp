// NInventory::CCategory::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x005C2739, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCategory@NInventory@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C297A, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_inventory_quests.obj, symbol 412); one PDB set is enough.
// Callees: ??1CCategory@NInventory@@QAE@XZ 0x005C2739, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
namespace NInventory { class CCategory { public: ~CCategory(); }; }   // destructor declaration only, as before; the members are in engine/CCategory.h

namespace {
void EmitCCategoryDeletingDestructor(NInventory::CCategory* p)
{
    p->~CCategory();
}
}
