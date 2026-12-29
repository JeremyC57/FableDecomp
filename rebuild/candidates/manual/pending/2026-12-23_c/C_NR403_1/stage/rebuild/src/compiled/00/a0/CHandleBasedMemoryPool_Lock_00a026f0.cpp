// CHandleBasedMemoryPool::Lock(long) -- locks the area of a handle and counts the locks
// Leaf: ?Lock@CHandleBasedMemoryPool@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A026F0.
// Name: as in the PDB name sets.
// Class: local, offsets as in engine/CHandleBasedMemoryPool.h (LockCount +0x18, Handles +0x438); that header declares Lock only in the branch without the members.
struct PoolEntry {
    char pad[0xf];
    unsigned char locked;   // +0xf
};

class CHandleBasedMemoryPool { public:
    char pad0[0x18];
    unsigned long lockCount;    // +0x18
    char pad1[0x438 - 0x18 - 4];
    PoolEntry** entries;        // +0x438

    void Lock(long handle);
};

void CHandleBasedMemoryPool::Lock(long handle)
{
    PoolEntry* e = entries[handle];
    if (e->locked == 0) {
        e->locked = 1;
        lockCount++;
    }
}
