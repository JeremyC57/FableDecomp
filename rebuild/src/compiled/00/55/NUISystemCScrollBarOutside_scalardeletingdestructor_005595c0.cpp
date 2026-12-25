// NUISystem::CScrollBarOutside::`scalar deleting destructor'(unsigned int flags) -- run ~CScrollBarOutside, free the object when bit 0 is set; returns this
// Leaf: ??_GCScrollBarOutside@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005595C0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity: slot 0 of CScrollBarOutside's primary vtable 0x0124B54C (RTTI .?AVCScrollBarOutside@NUISystem@@); it calls ~CScrollBarOutside 0x00559520 and operator delete 0x00BFE9BC; the
//   adjustor thunks 0x005595A0 and 0x005595B0 jump to it. VC7.1 emits it as ??_G, with the table entry ??_E as a weak alias.
// Was: a free stand-in with a local class.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x00559360 ??0CScrollBarOutside@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCScrollBarOutside_CScrollBarOutside_00559360.cpp"
