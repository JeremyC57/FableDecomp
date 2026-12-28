// NUISystem::CSlider::`scalar deleting destructor'(unsigned int flags) -- run ~CSlider, free the control when bit 0 is set
// Leaf: ??_GCSlider@NUISystem@@UAEPAXI@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C1B0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CSlider's primary vtable 0x01248D04 (RTTI .?AVCSlider@NUISystem@@); it calls ~CSlider 0x0054B360
//   (Ego_r.pdb / FableWin.pdb ??1CSlider@NUISystem@@UAE@XZ) and operator delete 0x00BFE9BC; the matched adjustor thunks 0x0054C140 (+4) /
//   0x0054C150 (+0x18) jump to it. VC7.1 emits the function as ??_G and the vtable / thunk entry ??_ECSlider@NUISystem@@UAEPAXI@Z
//   (Ego_r.pdb's slot-0 name, egor_pdb_names 0x005C6060) as a weak alias of it (objdump -t: scl 105; no array new in the TU).
// The compiler writes this function in the file of ~CSlider 0x0054B360, which is included here and adds nothing of its own to this row.
#include "../src/compiled/00/54/NUISystemCSlider_CSlider_0054b360.cpp"
