// CAmbientSource's deleting destructor
// Leaf: ??_GCAmbientSource@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37E80, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C473F0.
// Naming (kit C_ONE_12C, 2026-12-31): the self was ?ScalarDeletingDestructor_00c37e80@T@@QAEPAXI@Z.
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CAmbientSource.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CAmbientSource* object)
{
    delete object;
}
}
