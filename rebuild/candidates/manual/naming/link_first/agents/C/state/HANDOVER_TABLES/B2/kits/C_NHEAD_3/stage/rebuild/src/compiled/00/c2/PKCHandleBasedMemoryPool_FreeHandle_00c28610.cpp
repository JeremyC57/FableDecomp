// PKCHandleBasedMemoryPool::InternalFreeHandle(long handle) -- clears a released handle's slot and pushes the handle onto the free-handle chain
// Leaf: ?InternalFreeHandle@PKCHandleBasedMemoryPool@@AAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28610, length 38 bytes (+10 int3 padding). The catalog label
// "CTCInventoryBase::GetCategoryWithIndex" is propagated and wrong: the only caller is PKCHandleBasedMemoryPool::Free
// (0x00C28690, which reads the header pointer from the same table at +0x440 before calling this), so the body is the pool's
// handle release; the name is that of the engine twin in both PDBs.
// Model: engine/CHandleBasedMemoryPool.h (PDB) puts the Handles CArray at +0x438 (16 bytes) and FirstUnusedHandle at +0x448;
// the retail body reads the handle table pointer at +0x440 and the free-chain head at +0x44C (libpk/PKCHandleBasedMemoryPool.h).
// Shape: the slot is cleared and then overwritten with the old chain head: both stores survive because the slot is a union of
// the header pointer and the free link written through one reference (`lea eax,[eax+edx*4] ; mov [eax],0 ; mov [eax],esi`).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void PKCHandleBasedMemoryPool::InternalFreeHandle(long handle)
{
    CHandleInfo& slot = Handles[handle];
    slot.Header = 0;
    slot.NextUnusedHandle = FirstUnusedHandle;
    FirstUnusedHandle = handle;
}
