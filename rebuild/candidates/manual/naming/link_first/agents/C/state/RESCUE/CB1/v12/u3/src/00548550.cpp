// NUISystem::CMovie::`scalar deleting destructor'(unsigned int flags) -- run the destructor, free the memory when bit 0 of flags is set
// Leaf: ??_GCMovie@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548550, 30 bytes, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of the class's table 0x0124881C in Fable.exe (RTTI .?AVCMovie@NUISystem@@); it calls the destructor of the class and
//   operator delete 0x00BFE9BC.
// TU: VC7.1 writes the deleting destructor beside the class's table into the file whose code stores the table. This function comes from the file of the
//   copy constructor 0x00548350 ??0CMovie@NUISystem@@QAE@ABV01@@Z, which is included below with no code of its own here (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCMovie_CMovie_00548350.cpp"
