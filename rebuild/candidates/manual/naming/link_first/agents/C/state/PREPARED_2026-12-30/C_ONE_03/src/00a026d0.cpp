// public: unsigned long __thiscall CHandleBasedMemoryPool::GetSizeFromHandle(long)
// Leaf: ?GetSizeFromHandle@CHandleBasedMemoryPool@@QAEKJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A026D0.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"
unsigned long CHandleBasedMemoryPool::GetSizeFromHandle(long handle)
{
    return Handles[handle].Header->Size;
}
