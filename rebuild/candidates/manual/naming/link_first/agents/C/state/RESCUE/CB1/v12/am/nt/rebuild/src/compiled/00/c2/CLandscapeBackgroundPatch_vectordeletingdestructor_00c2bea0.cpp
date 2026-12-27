// CSoundEmitter's deleting destructor
// Leaf: ??_GCSoundEmitter@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BEA0, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C37DA0.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ?ScalarDeletingDestructor_00c2bea0@T@@QAEPAXI@Z.
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#include "libpk/CSoundEmitter.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CSoundEmitter* object)
{
    delete object;
}
}
