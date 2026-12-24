// NUISystem::CText::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECText@NUISystem@@WBI@AEPAXI@Z
// Flags: none
//
// Retail 0x00550020, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CText's CActionParam vtable 0x01249C9C (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x00550030 (Ego_r.pdb names the slot
// ??_ECText@NUISystem@@UAEPAXI@Z). VC7.1 emits the thunk in the TU that defines the virtual destructor (precedent:
// CScrollingViewport 0x0053FC10 / 0x0053FC20).
// Callees: ??_GCText@NUISystem@@UAEPAXI@Z 0x00550030.
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The destructor 0x0054F6E0 ??1CText@NUISystem@@UAE@XZ
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCText_CText_0054f6e0.cpp"
