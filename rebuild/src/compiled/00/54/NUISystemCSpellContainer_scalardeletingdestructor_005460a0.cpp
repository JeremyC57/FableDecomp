// NUISystem::CSpellContainer::`scalar deleting destructor'(unsigned int flags) -- run ~CSpellContainer, free the object when bit 0 is set; returns this
// Leaf: ??_GCSpellContainer@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005460A0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity: slot 0 of CSpellContainer's primary vtable 0x0124786C (RTTI .?AVCSpellContainer@NUISystem@@); it calls ~CSpellContainer 0x00545840 and operator delete 0x00BFE9BC; the
//   adjustor thunks 0x00546080 and 0x00546090 jump to it. VC7.1 emits it as ??_G, with the table entry ??_E as a weak alias.
// Was: a free stand-in with a local class.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00545720 ??0CSpellContainer@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCSpellContainer_CSpellContainer_00545720.cpp"
