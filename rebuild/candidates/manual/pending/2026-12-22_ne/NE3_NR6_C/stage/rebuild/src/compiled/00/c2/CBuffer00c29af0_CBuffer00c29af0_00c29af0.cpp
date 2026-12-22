// std::vector<PKCHandleBasedMemoryPool::CHeader*>::~vector() -- free the block, then clear the three pointers
// Leaf: ??1?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C29AF0.
// Name: standard library (Dinkumware) spelling: destructor of the local vector of PKCHandleBasedMemoryPool::PartialDefragment 0x00C28870, its only caller; the class is nested in the pool, as both PDBs have it for CHandleBasedMemoryPool.
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#include "libpk/PKCHandleBasedMemoryPool.h"

template std::vector<PKCHandleBasedMemoryPool::CHeader*>::~vector();
