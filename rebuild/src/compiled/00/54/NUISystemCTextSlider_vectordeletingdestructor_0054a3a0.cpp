// NUISystem::CTextSlider::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECTextSlider@NUISystem@@WBI@AEPAXI@Z
// Flags: none
//
// Retail 0x0054A3A0, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CTextSlider's CActionParam vtable 0x01248A60 (+0x18); it
// moves `this` back to the full object and jumps to the deleting destructor ??_G 0x0054A440. VC7.1 names the slot-0 entry
// of a class with no array delete `??_E` and emits the thunk in the TU that defines the virtual destructor (precedent:
// CScrollingViewport 0x0053FC10 / 0x0053FC20, CWorldMap 0x0051CDF0), so this row compiles the destructor's TU:
// ~CTextSlider (0x00549A00, landed) defined there makes the compiler emit ??_G and both thunks.
// Callees: ??_GCTextSlider@NUISystem@@UAEPAXI@Z 0x0054A440.
// TU: the landed row 0x00549A00 (NUISystemCTextSlider_CTextSlider_00549a00.cpp), included below with no code of its own (Option S:
//   one retail compiland; this row used to carry its own copy of that destructor).
#include "../src/compiled/00/54/NUISystemCTextSlider_CTextSlider_00549a00.cpp"
