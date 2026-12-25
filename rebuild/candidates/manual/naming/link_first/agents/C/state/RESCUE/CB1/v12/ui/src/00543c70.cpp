// NUISystem::CIconText::`scalar deleting destructor'(unsigned int flags) -- run ~CIconText, free the control when bit 0 is set
// Leaf: ??_GCIconText@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543C70, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CIconText's primary vtable 0x012470CC (RTTI .?AVCIconText@NUISystem@@); it calls ~CIconText
//   0x005424B0 and operator delete 0x00BFE9BC; the adjustor thunks 0x00543B30 (+4) and 0x00543B40 (+0x18) jump to it. VC7.1 emits the
//   function as ??_G and the vtable / thunk entry ??_ECIconText@NUISystem@@UAEPAXI@Z as a weak alias of it (objdump -t: scl 105, no
//   array new in the TU); FableWin.pdb names the slot-0 entry ??_ECIconText@NUISystem@@UAEPAXI@Z.
// Was: the free stand-in CIconText_scalar_deleting_destructor (struct CIconText model, rebuild/src/compiled/00/54/
//   NUISystemCIconText_scalardeletingdestructor_00543c70.cpp).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The destructor 0x005424B0 ??1CIconText@NUISystem@@UAE@XZ
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCIconText_CIconText_005424b0.cpp"
