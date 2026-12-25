// NUISystem::CTable::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x005540D0
// Leaf: ??_ECTable@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00553FD0, 8 bytes: `sub ecx,4 ; jmp 0x005540D0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CTable's CObserver vtable 0x0124A1FC at +4 (rtti-vtables.tsv, RTTI .?AVCTable@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x005540D0 is slot 0 of the primary vtable 0x0124A224, the class's ??_G (it calls
//   ~CTable 0x00550D50; FableWin.pdb ??_ECTable@NUISystem@@UAEPAXI@Z). VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G
//   when the TU has no array new) and spells the thunk with the adjustor (W3 = 4); objdump -t of this object shows the leaf.
// Callees: ??_GCTable@NUISystem@@UAEPAXI@Z 0x005540D0 (bound as its ??_E alias; landed placeholder ?Override_005540d0@CMulti_005540d0@@UAEXXZ, NAME_FIXES.tsv).
// Header: engine/NUISystem_CTable.h (new).
// Twin: 0x00553FE0 is the +0x18 (CActionParam) adjustor thunk of the same vtable set.
// TU: VC7.1 emits the thunks and the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x005517E0 ??0CTable@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCTable_CTable_005517e0.cpp"
