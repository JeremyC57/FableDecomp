// NUISystem::CTable::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18,
//   jump to the deleting destructor 0x005540D0
// Leaf: ??_ECTable@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00553FE0, 8 bytes: `sub ecx,18h ; jmp 0x005540D0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CTable's CActionParam vtable 0x0124A1F4 at +0x18 (rtti-vtables.tsv, RTTI .?AVCTable@NUISystem@@),
//   and its jump target 0x005540D0 is slot 0 of the primary vtable 0x0124A224, the class's ??_G (calls ~CTable 0x00550D50); VC7.1
//   spells the +0x18 thunk ??_E...W BI@ (adjustor 24), as objdump -t of this object shows. Twin of the matched +4 thunk 0x00553FD0
//   (??_ECTable@NUISystem@@W3AEPAXI@Z).
// Was: the placeholder CMulti_005540d0::Override_005540d0 adjustor (local CFirstBase / CSecondBase / CMulti_005540d0 model,
//   rebuild/src/compiled/00/55/unattributed_Override005540d0_00553fe0.cpp).
// Callee: ??_ECTable@NUISystem@@UAEPAXI@Z 0x005540D0 (the weak ??_E alias of ??_GCTable@NUISystem@@UAEPAXI@Z).
// Header: engine/NUISystem_CTable.h.
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x005517E0 ??0CTable@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCTable_CTable_005517e0.cpp"
