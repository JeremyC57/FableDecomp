// NUISystem::CTextSlider::`scalar deleting destructor'(unsigned int) -- run ~CTextSlider, then free the object when bit 0 of the flags is set
// Leaf: ??_GCTextSlider@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054A440, 30 bytes, thiscall `ret 4`: call ~CTextSlider 0x00549A00, `test [esp+8],1`,
//   operator delete 0x00BFE9BC.
// Identity: Ego_r.pdb ??_GCTextSlider@NUISystem@@UAEPAXI@Z (FableWin.pdb names the slot ??_E: no array delete); slot 0 of the
//   CTextSlider vtable 0x01248A8C, and the target of the adjustor thunks 0x0054A390 / 0x0054A3A0. Was the stand-in
//   ?ScalarDeletingDestructor@CTextSlider@@QAEPAXI@Z calling ?Dtor@CTextSlider@@QAEXXZ.
// TU: compiler-generated in the translation unit that defines the virtual destructor: the landed row 0x00549A00
//   (NUISystemCTextSlider_CTextSlider_00549a00.cpp), included below with no code of its own. Option S: one retail compiland.
// Pick-any: ??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ comes with the included TU, unreferenced (see 0x00549A00); booked debt against
//   the identical copy of the landed 0x0054A390 (PK_DEBT.tsv).
#include "../src/compiled/00/54/NUISystemCTextSlider_CTextSlider_00549a00.cpp"
