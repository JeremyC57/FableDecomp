// CMemoryAllocator::InitDebugInfo(void* block, bool flag, long size) -- fill the debug trailer of a freshly allocated block: the 12-byte record at block + GetAllocationSize(block) - 0x14 gets {-1, the current allocator index (byte +0x414), size}, the dword just below the block is set to -1, and the per-index byte counter (+0 .. +0x3c, indexed by the byte +0x414) grows by the size
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F28D0, length 80 bytes.
// Leaf: ?InitDebugInfo@CMemoryAllocator@@IAEXPAX_NJ@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): ?InitDebugInfo@CMemoryAllocator@@IAEXPAX_NJ@Z (protected; the
//   unused second argument is a bool) is in the Ego_r and FableWin name sets. Placement: Ego_r object order, name-blind, and the caller match:
//   the landed CMemoryAllocator::InternalAllocate 0x009F2A40 calls this address, and its FableWin proc calls the hint at the same position (0 of 1).
//   Was ?InitDebugInfo@CMemoryAllocator@@QAEXPAXJJ@Z (public, long; the caller already bound the bool form).
// Callees: GetAllocationSize @ 0x009F2390 (called twice; the first result is discarded). Shape: `this` in esi, the block in edi, `ret 0Ch`.
struct SDebugTrailer_009f28d0 {
    long          m_guard;                         // -1
    unsigned long m_allocatorIndex;
    long          m_size;
};

class CMemoryAllocator { public:
    long          m_bytesByIndex[0x104];           // +0x000: per-allocator-index byte counters
    unsigned long m_noSubAllocators;               // +0x410
    unsigned char m_currentIndex;                  // +0x414
protected:
    void InitDebugInfo(void* block, bool flag, long size);
public:
    unsigned long GetAllocationSize(void*);   // 0x009F2390
};

void CMemoryAllocator::InitDebugInfo(void* block, bool flag, long size)
{
    GetAllocationSize(block);
    SDebugTrailer_009f28d0* trailer = (SDebugTrailer_009f28d0*)((char*)block + GetAllocationSize(block) - 0x14);
    trailer->m_guard = -1;
    trailer->m_allocatorIndex = m_currentIndex;
    trailer->m_size = size;
    ((long*)block)[-1] = -1;
    m_bytesByIndex[m_currentIndex] += size;
}