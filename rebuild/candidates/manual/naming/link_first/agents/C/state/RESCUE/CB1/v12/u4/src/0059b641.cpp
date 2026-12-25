// NUISystem::CFrontEndManager::`scalar deleting destructor'(unsigned int flags) -- run the destructor, free the memory when bit 0 of flags is set
// Leaf: ??_GCFrontEndManager@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B641, 28 bytes, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of the class's table 0x012521A8 in Fable.exe (RTTI .?AVCFrontEndManager@NUISystem@@); it calls the destructor of the
//   class and operator delete 0x00BFE9BC.
// TU: VC7.1 writes the deleting destructor beside the class's table into the file whose code stores the table. This function comes from the file of the
//   constructor 0x005953E2 ??0CFrontEndManager@NUISystem@@QAE@XZ, which is included below with no code of its own here (an Option S thin row).
#include "../src/compiled/00/59/NUISystemCFrontEndManager_CFrontEndManager_005953e2.cpp"
