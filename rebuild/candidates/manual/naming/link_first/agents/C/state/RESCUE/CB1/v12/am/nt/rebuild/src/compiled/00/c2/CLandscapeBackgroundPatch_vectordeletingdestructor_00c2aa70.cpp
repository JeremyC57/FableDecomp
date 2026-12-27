// CResourceEntry's deleting destructor
// Leaf: ??_GCResourceWorld@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AA70, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C36590.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#include "libpk/CResourceLists.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CResourceWorld* object)
{
    delete object;
}
}
