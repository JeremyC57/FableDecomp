// NUISystem::CTable::`scalar deleting destructor'(unsigned int flags) -- run ~CTable, free the control when bit 0 is set
// Leaf: ??_GCTable@NUISystem@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005540D0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CTable's primary vtable 0x0124A224 (rtti-vtables.tsv, RTTI .?AVCTable@NUISystem@@); it calls
//   ~CTable 0x00550D50 (FableWin.pdb ??1CTable@NUISystem@@UAE@XZ) and operator delete 0x00BFE9BC; the adjustor thunks 0x00553FD0 (+4)
//   and 0x00553FE0 (+0x18) jump to it. VC7.1 emits the function as ??_G and the vtable / thunk entry ??_ECTable@NUISystem@@UAEPAXI@Z
//   (FableWin.pdb's slot-0 name) as a weak alias of it (objdump -t: scl 105; no array new in the TU).
// Was: the free stand-in CTable_scalar_deleting_destructor (struct CTable model, rebuild/src/compiled/00/55/
//   NUISystemCTable_scalardeletingdestructor_005540d0.cpp).
// Header: engine/NUISystem_CTable.h.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x005517E0 ??0CTable@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCTable_CTable_005517e0.cpp"
