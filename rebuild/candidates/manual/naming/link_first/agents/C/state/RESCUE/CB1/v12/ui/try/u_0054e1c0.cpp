// NUISystem::CFrontEndButton::`scalar deleting destructor'(unsigned int flags) -- run ~CFrontEndButton, free the control when bit 0 is set
// Leaf: ??_GCFrontEndButton@NUISystem@@UAEPAXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E1C0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CFrontEndButton's primary vtable 0x01249554 (RTTI .?AVCFrontEndButton@NUISystem@@); it calls
//   ~CFrontEndButton 0x0054DED0 (Ego_r.pdb / FableWin.pdb ??1CFrontEndButton@NUISystem@@UAE@XZ) and operator delete 0x00BFE9BC; the matched
//   adjustor thunks 0x0054E1A0 / 0x0054E1B0 jump to it. VC7.1 emits the function as ??_G and the vtable / thunk entry
//   ??_ECFrontEndButton@NUISystem@@UAEPAXI@Z as a weak alias of it (objdump -t: scl 105; no array new in the TU).
// Was: the stand-in CFrontEndButton::ScalarDeletingDestructor calling CFrontEndButton::Dtor (?Dtor@CFrontEndButton@@QAEXXZ, local struct
//   model, rebuild/src/compiled/00/54/NUISystemCFrontEndButton_scalardeletingdestructor_0054e1c0.cpp).
// TU: the destructor's TU, the text of row 0x0054DED0 (~CFrontEndButton over the FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS members, /Gr as
//   that row; it is its own row, not graded here, and stays a call in the ??_G, as in retail). On the header's opaque default branch (the
//   0x0054E1B0 thunk TU) the empty destructor is expanded into the ??_G (DIFFER 50v30). Only the ??_G is this row.
// Header: engine/NUISystem_CFrontEndButton.h (FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS), stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
#define FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CFrontEndButton.h"
// Scaffolding: the shared text of _List_base's constructor, specialized only to give its copy in this object the size shape it has in Fable.exe (0x0042AB01).
// The state at the end of a file holds for all template members and for the thunks alike, and the thunks need the speed state (alignment 16).
#pragma optimize("s", on)
namespace std {
template <> inline _List_base<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >::_List_base(const allocator<NUISystem::CActionParam*>&)
    : _M_node(allocator<_List_node<NUISystem::CActionParam*> >(), 0)
{
    _List_node<NUISystem::CActionParam*>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
}
#pragma optimize("", on)
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x0054E0B0) is expanded there and gives no copy of its own; the destructor stays a call.
FABLE_FORCEINLINE CFrontEndButton::CFrontEndButton(long owner)
    : CClickable(owner)
{
    GetDataFromDef();
}

namespace {
CFrontEndButton* MakeOne(long def)
{
    return new CFrontEndButton(def);
}
}
}
