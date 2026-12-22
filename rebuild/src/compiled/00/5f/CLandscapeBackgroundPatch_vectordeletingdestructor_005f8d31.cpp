// std::pair<long, CDefPointer<const CHeroAbilityDef> >::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x005F8736, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8D31, 28 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_inventory_abilities.obj, symbol 998); one PDB set is enough. No other deleting destructor
//   calls that destructor.
// Callees: ??1?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@QAE@XZ 0x005F8736, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
typedef std::pair<long, CDefPointer<const CHeroAbilityDef> > TSelf;
namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
