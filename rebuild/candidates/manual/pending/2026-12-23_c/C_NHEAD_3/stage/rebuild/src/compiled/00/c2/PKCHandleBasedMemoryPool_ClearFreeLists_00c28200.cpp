// PKCHandleBasedMemoryPool::ClearFreeLists() -- empty all 256 size-bucket free lists
// Leaf: ?ClearFreeLists@PKCHandleBasedMemoryPool@@AAEXXZ
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function ClearFreeLists in the engine twin, CHandleBasedMemoryPool.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28200, 17 bytes (`ret`). The libpk build of the engine's
//   CHandleBasedMemoryPool::ClearFreeLists (Ego_r.pdb name set: `?ClearFreeLists@CHandleBasedMemoryPool@@AAEXXZ`);
//   the manifest's "$E1" (a dynamic-initializer name) is propagated.
// Layout: this library's pool keeps its free lists at +0x3C (InsertFreeArea 0x00C27EF0 indexes `[ecx+edx*4+3Ch]`),
//   one word above engine/CHandleBasedMemoryPool.h (FreeLists +0x38; the libpk pool has an embedded default failure
//   handler at +0x34 and the current handler pointer at +0x38, see AllocateHandle 0x00C22100);
//   the pool has a header of its own, libpk/PKCHandleBasedMemoryPool.h.
// Shape: an intrinsic memset of the 0x400-byte array (`mov ecx,100h ; xor eax,eax ; rep stosd`, this moved to edx).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

extern "C" void* __cdecl memset(void* dest, int value, unsigned int count);
#pragma intrinsic(memset)

void PKCHandleBasedMemoryPool::ClearFreeLists() throw()
{
    memset(FreeLists, 0, sizeof(FreeLists));
}
