// LHA::CET::`scalar deleting destructor'(unsigned int flags) -- ~CET 0x00C08780, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCET@LHA@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08790, 30 bytes, thiscall, `ret 4`; the one slot of the vftable 0x012B1A54.
// Name: Ego_r.pdb and FableWin.pdb hold the type record of LHA::CET with a virtual destructor in slot 0 (`__vecDelDtor`).
// TU: VC7.1 emits it beside the vftable, in the unit that stores the vftable: ~CET 0x00C08780, included below with no code of its own (Option S,
//   the landed form of 0x00C4CF80).
#include "../src/compiled/00/c0/CBase_CBase_00c08780.cpp"
