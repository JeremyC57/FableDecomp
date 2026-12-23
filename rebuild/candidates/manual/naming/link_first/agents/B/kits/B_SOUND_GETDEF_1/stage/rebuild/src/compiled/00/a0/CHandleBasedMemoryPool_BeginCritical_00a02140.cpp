// CHandleBasedMemoryPool::BeginCritical(bool tryOnly) -- enter the pool's critical section when the pool is multi-threaded (TryEnterCriticalSection when `tryOnly`, reporting its failure), else nothing
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02140, length 48 bytes.
// Callees: KERNEL32 TryEnterCriticalSection (IAT 0x0143FD30), EnterCriticalSection (IAT 0x0143FE0C). Shape: the MultiThreaded byte (+0x24) first, the section's address (+0x44c)
// formed once before the flag test, `xor al,al` on the failed try, `mov al,1` shared by the other exits, `ret 4`.
// Leaf: ?BeginCritical@CHandleBasedMemoryPool@@AAE_N_N@Z
// Unit: the inline body of engine/CHandleBasedMemoryPool.h, emitted by the unit of 0x00A02DF0 (as 0x00A01F50 0x00A02020 0x00A02730).
#include "../src/compiled/00/a0/CHandleBasedMemoryPool_PartialDefragment_00a02df0.cpp"
