// CGridCursor's deleting destructor
// Leaf: ??_GCGridCursor@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AA90, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Calls the destructor 0x00C37130.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#include "libpk/CGridCursor.h"

void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

namespace {
// Fidelity: scaffolding, not retail: a delete makes this object emit the deleting destructor. File-local; never called.
void Delete(CGridCursor* object)
{
    delete object;
}
}
