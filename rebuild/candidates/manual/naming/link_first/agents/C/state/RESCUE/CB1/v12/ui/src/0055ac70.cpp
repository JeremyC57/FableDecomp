// NUISystem::CDraggable::`scalar deleting destructor'(unsigned int flags) -- run ~CDraggable, free the object when bit 0 is set; returns this
// Leaf: ??_GCDraggable@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055AC70, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity: slot 0 of CDraggable's primary vtable 0x0124BA94 (RTTI .?AVCDraggable@NUISystem@@); it calls ~CDraggable 0x0055ABA0 and operator delete 0x00BFE9BC; the
//   adjustor thunks 0x0055AC50 and 0x0055AC60 jump to it. VC7.1 emits it as ??_G, with the table entry ??_E as a weak alias.
// Was: a free stand-in with a local class.
// TU: VC7.1 emits the deleting destructor beside the class's tables, in a TU whose code stores them. The constructor 0x0055A9C0 ??0CDraggable@NUISystem@@QAE@J@Z
//   stores them, so this function comes from that translation unit, included below with no code of its own (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCDraggable_CDraggable_0055a9c0.cpp"
