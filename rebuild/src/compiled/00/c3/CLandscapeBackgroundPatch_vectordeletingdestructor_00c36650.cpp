// CAmbientEmitter's deleting destructor
// Leaf: ??_GCAmbientEmitter@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36650, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C44F80.
// Naming (kit C_ONE_12C, 2026-12-31): the self was ?ScalarDeletingDestructor_00c36650@T@@QAEPAXI@Z.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CAmbientEmitter* object)
{
    delete object;
}
}
