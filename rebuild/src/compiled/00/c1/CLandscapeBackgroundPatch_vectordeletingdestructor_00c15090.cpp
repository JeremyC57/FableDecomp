// CInstanceRegistry deleting destructor: the destructor 0x00C2BE10, then operator delete
// Leaf: ??_GCInstanceRegistry@@QAEPAXI@Z
// Name: compiler-generated; the class is that of libpk/CResourceRegistry.h, told by the destructor that this function calls.
// Naming (kit C_PKTABLES_3): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15090, 30 bytes. No instruction and no table of Fable.exe refers to it.
#include "libpk/CResourceRegistry.h"

namespace {   // Fidelity: scaffolding, not retail
void DeleteCInstanceRegistry(CInstanceRegistry* object)
{
    delete object;
}
}
