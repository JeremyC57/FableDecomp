// NUISystem::CFrontEndScreen::`scalar deleting destructor'(unsigned int flags) -- run ~CFrontEndScreen, free the object when bit 0 is set; returns this
// Leaf: ??_GCFrontEndScreen@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E580, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity: slot 0 of CFrontEndScreen's primary vtable 0x012497E4 (RTTI .?AVCFrontEndScreen@NUISystem@@); it calls ~CFrontEndScreen 0x0054E450 and operator delete 0x00BFE9BC; the
//   adjustor thunks 0x0054E560 and 0x0054E570 jump to it. VC7.1 emits it as ??_G, with the table entry ??_E as a weak alias.
// Was: a free stand-in with a local class.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0054E3D0 ??0CFrontEndScreen@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCFrontEndScreen_CFrontEndScreen_0054e3d0.cpp"
