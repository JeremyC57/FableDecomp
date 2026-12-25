// NUISystem::CMouseCursor::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0055C8D0
// Leaf: ??_ECMouseCursor@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055C8C0, 8 bytes: `sub ecx,18h ; jmp 0x0055C8D0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CMouseCursor's CActionParam vtable 0x0124C200 at +0x18 (rtti-vtables.tsv, RTTI .?AVCMouseCursor@NUISystem@@; the
//   catalog's "vfunc_0"), and its jump target 0x0055C8D0 is slot 0 of the primary vtable 0x0124C22C, the class's ??_G. VC7.1 names the
//   slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4, WBI@ = 24).
// Callees: ??_GCMouseCursor@NUISystem@@UAEPAXI@Z 0x0055C8D0 (bound as its ??_E alias).
// Header: engine/NUISystem_CMouseCursor.h (new), engine/NUISystem_CManager.h (FABLE_RETAIL_CMANAGER_MOUSECURSOR: the inline
//   Ego_r.pdb ?SetMouseCursor@CManager@NUISystem@@QAEXPAVCComponent@2@@Z).
// Twin: 0x0055C8B0 is the other adjustor thunk of the same vtable set (same TU).
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0055C650 ??0CMouseCursor@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCMouseCursor_CMouseCursor_0055c650.cpp"
