// NUISystem::CHoverable::`scalar deleting destructor'(unsigned int flags) -- run the destructor, free the memory when bit 0 of flags is set
// Leaf: ??_GCHoverable@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055C4A0, 30 bytes, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of the class's table 0x0124BFB4 in Fable.exe (RTTI .?AVCHoverable@NUISystem@@); it calls the destructor of the class
//   and operator delete 0x00BFE9BC.
// TU: VC7.1 writes the deleting destructor beside the class's table into the file whose code stores the table. This function comes from the file of the
//   destructor 0x0055BC30 ??1CHoverable@NUISystem@@UAE@XZ, which is included below with no code of its own here (an Option S thin row).
#include "../src/compiled/00/55/NUISystemCHoverable_CHoverable_0055bc30.cpp"
