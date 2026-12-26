// CMemoryAllocatorBase::SetCurrentAlignment() -- copy this allocator's AlignmentShift and Alignment into the class statics that the area helpers read
// Leaf: ?SetCurrentAlignment@CMemoryAllocatorBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A643B0, 24 bytes, `ret`. Nothing in the image refers to this out-of-line copy: the same two
//   stores open many CMemoryAllocatorVariableSize bodies, where the compiler expands it (first: GetNoFreeAreas 0x00A64530).
// Name (ED4, 2026-12-26): FableWin.pdb ?SetCurrentAlignment@CMemoryAllocatorBase@@QAEXXZ (one PDB), in
//   lib_memory_allocator_variable_size.obj. The statics 0x013D28D8 / 0x013D28D4 are ?CurrentAlignmentShift@CMemoryAllocatorBase@@1KA
//   and ?CurrentAlignment@CMemoryAllocatorBase@@1KA (Ego_r.pdb, FableWin.pdb). Was the made-up CMemoryAllocatorBaseMethods::PublishAlignment
//   over g_CurrentAlignmentShift / g_CurrentAlignment.
// Shape: AlignmentShift is stored first, then Alignment, each through its own register. The body is the shared header's inline one, so
//   this object and every object that expands it carry the same pick-any copy.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#include "engine/CMemoryAllocatorBase.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest use of the header's inline body, so this object emits it as a pick-any COMDAT
// (as in the row 0x00A64C10). Internal to this file.
void UseSetCurrentAlignment(CMemoryAllocatorBase& allocator) { allocator.SetCurrentAlignment(); }
}
