// NUISystem::CSprite::`scalar deleting destructor'(unsigned int flags) -- run the destructor, free the memory when bit 0 of flags is set
// Leaf: ??_GCSprite@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C760, 30 bytes, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of the class's table 0x0122F5D4 in Fable.exe (RTTI .?AVCSprite@NUISystem@@); it calls the destructor of the class and
//   operator delete 0x00BFE9BC.
// TU: VC7.1 writes the deleting destructor beside the class's table into the file whose code stores the table. This function comes from the file of the
//   destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ, which is included below with no code of its own here (an Option S thin row).
#include "../src/compiled/00/41/NUISystemCSprite_CSprite_0041ab40.cpp"
