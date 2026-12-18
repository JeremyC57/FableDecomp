// CHandleBasedMemoryPool::Unlock(long handle) -- clear the lock byte of the handle's area and drop the pool lock count
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02710.
// PLAN7 Q1 (2026-12-18): the row moves onto engine/CHandleBasedMemoryPool.h (FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG: Ego_r.pdb CHeader /
// CHandleInfo names, the Handles CArray) under its Ego_r.pdb / FableWin.pdb spelling, with the free-list and handle members of the opt-in
// FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS, in place of the row-local pool / header models. Kit Q1_HBP_1 proves it against HEAD.
// Leaf: ?Unlock@CHandleBasedMemoryPool@@QAEXJ@Z
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"
void CHandleBasedMemoryPool::Unlock(long handle)
{
    CHeader* area = Handles[handle].Header;
    if (area->Locked) {
        area->Locked = 0;
        LockCount--;
    }
}
