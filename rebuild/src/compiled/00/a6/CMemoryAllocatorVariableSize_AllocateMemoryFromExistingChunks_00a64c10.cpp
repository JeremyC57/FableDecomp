// CMemoryAllocatorVariableSize::GetTreeAreaWithSizeGreaterThanOrEqualTo(long size) const -- the best-fit walk of the free-area tree from
//   PTreeRoot (+0xc34): an area whose DataSize (+0x18) equals the size returns at once, otherwise the smallest area whose DataSize exceeds it
//   (the left child +0x10 when the area is larger, the right child +0x04 when smaller); null when none fits.
// Leaf: ?GetTreeAreaWithSizeGreaterThanOrEqualTo@CMemoryAllocatorVariableSize@@IBEPAVCMemoryArea@1@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A64C10, length 55 bytes, thiscall `ret 4`. Callers: AllocateMemoryFromExistingChunks
//   0x00A656E0 and Allocate 0x00A659C0 (which inlines AllocateMemoryFromExistingChunks and calls this out of line).
// Names: FableWin.pdb / Ego_r.pdb ?GetTreeAreaWithSizeGreaterThanOrEqualTo@CMemoryAllocatorVariableSize@@IBEPAVCMemoryArea@1@J@Z. The
//   manifest label AllocateMemoryFromExistingChunks belongs to 0x00A656E0 (PDB ?AllocateMemoryFromExistingChunks@...@QAEPAVCMemoryArea@1@K@Z).
// B3 (group 2 wrong binding): was AllocateMemoryFromExistingChunks over a local chunk model (a strong definition) while Allocate 0x00A659C0
//   defined the PDB spelling strongly in its own TU. Now the ONE shared body from engine/CMemoryAllocatorVariableSize.h (opt-in
//   FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_TREEAREA_BODY, inline + noinline), so this object and 0x00A659C0's both carry it as an
//   identical pick-any COMDAT.
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_TREEAREA_BODY
#include "engine/CMemoryAllocatorVariableSize.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the header's inline body (the call retail's
// AllocateMemoryFromExistingChunks makes), so this object emits it as a pick-any COMDAT (GOTCHAS nf86). Internal to this TU.
struct CTreeAreaUser : public CMemoryAllocatorVariableSize {
    CMemoryArea* Find(long size) const { return GetTreeAreaWithSizeGreaterThanOrEqualTo(size); }
};
CMemoryAllocatorVariableSize::CMemoryArea* ReferenceGetTreeArea(const CTreeAreaUser& allocator, long size)
{
    return allocator.Find(size);
}
}
