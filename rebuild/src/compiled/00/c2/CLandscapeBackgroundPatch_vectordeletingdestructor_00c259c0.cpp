// PKCThreadManager::`scalar deleting destructor'(unsigned int flags) -- the compiler's own deleting destructor of a class without virtual functions: ~PKCThreadManager, then operator delete when bit 0 of the flags is set; returns the object
// Leaf: ??_GPKCThreadManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C259C0, 30 bytes, thiscall `ret 4`. Nothing in Fable.exe calls it or points to it; the class has no class table.
// Identity: the first call goes to 0x00C354A0, the destructor of PKCThreadManager (libpk, no PDB and no RTTI; the class is named by its trace text .\PKCThreadManager.cpp).
//   Before 29 December 2026 the row had a generated stand-in name on a class T.
// Callees: ~PKCThreadManager 0x00C354A0, operator delete 0x00BFE9BC.
// Shape: `delete` through the not virtual destructor makes VC7.1 write this function; DeleteThread below is not a retail function.
#include "libpk/PKCThreadManager.h"

void __cdecl operator delete(void* block);   // 0x00BFE9BC

namespace {
void DeleteThread(PKCThreadManager* thread)   // Fidelity: scaffolding, not retail; its use makes the compiler write the deleting destructor
{
    delete thread;
}
}
