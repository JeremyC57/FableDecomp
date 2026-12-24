// NUISystem::CFrontEndButton::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0054E1C0
// Leaf: ??_ECFrontEndButton@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E1B0, 8 bytes: `sub ecx,18h ; jmp 0x0054E1C0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CFrontEndButton's CActionParam vtable 0x01249528 at +0x18 (rtti-vtables.tsv, RTTI .?AVCFrontEndButton@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0054E1C0 is slot 0 of the primary vtable 0x01249554, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed; this source is the destructor's TU: ~CFrontEndButton (0x0054DED0) has an empty user body (vptrs, the UIActionParams list and two action vectors, ~CClickable).
//   That function is not graded here (it is its own row); the class's code precedes the thunks and the ??_G in retail.
// Callees: ??_GCFrontEndButton@NUISystem@@UAEPAXI@Z 0x0054E1C0 (bound as its ??_E alias).
// Header: engine/NUISystem_CFrontEndButton.h.
// Twin: 0x0054E1A0 is the other adjustor thunk of the same vtable set (same TU).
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
