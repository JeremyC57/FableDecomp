// CResourceRegistry deleting destructor: the destructor 0x00C2A9B0, then operator delete
// Leaf: ??_GCResourceRegistry@@QAEPAXI@Z
// Name: compiler-generated; the class is that of libpk/CResourceRegistry.h, told by the destructor that this function calls.
// Naming (kit C_PKTABLES_3): the self was ?ScalarDeletingDestructor_00c150b0@T@@QAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C150B0, 30 bytes. No instruction and no table of Fable.exe refers to it.
#include "libpk/CResourceRegistry.h"

namespace {   // Fidelity: scaffolding, not retail
void DeleteCResourceRegistry(CResourceRegistry* object)
{
    delete object;
}
}
