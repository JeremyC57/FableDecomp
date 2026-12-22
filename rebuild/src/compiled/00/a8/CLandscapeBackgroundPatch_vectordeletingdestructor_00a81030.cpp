// std::list<C2DLineF>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x005127A0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A81030, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_nav_quad_tree.obj, symbol 1724); one PDB set is enough. No other deleting destructor
//   calls that destructor. The row lies in the lib_nav_quad_tree.obj run (0x00A80E90..0x00A812F0), where FableWin has the name; the
//   pair<_K,list<C2DLineF>> form would destroy at +8, this one destroys at +0.
// Callees: ??1?$_List_base@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAE@XZ 0x005127A0, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#include "engine/C2DLineF.h"
#include "stlport/fable_containers.h"
namespace std { template<> _List_base<C2DLineF, allocator<C2DLineF> >::~_List_base(); }   // 0x005127A0
typedef std::list<C2DLineF> TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
