// CHandleBasedMemoryPool::CHandleBasedMemoryPool() -- an empty pool: no buffer, no areas, no handles; defragmenting is on, with the default limits
// Leaf: ??0CHandleBasedMemoryPool@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A02D20. The destructor 0x00A02DB0 follows it in retail and in both PDBs, so this file holds both; the rows 0x00A02DB0 and
//   0x00A03AA0 (the deleting destructor) only include it.
// Class table 0x0129C964 (4 slots), RTTI .?AVCHandleBasedMemoryPool@@. The derived pools 0x00A62E20 and 0x00A148D0 call this constructor for their base.
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_INITIALISE
#include <string.h>
#include "engine/CHandleBasedMemoryPool.h"

CHandleBasedMemoryPool::CHandleBasedMemoryPool()
    : Buffer(0)
    , UnalignedBuffer(0)
    , PoolSize(0)
    , AllocatedSize(0)
    , NumAllocations(0)
    , LockCount(0)
    , MultiThreaded(false)
    , ShutdownFlag(false)
    , FailureHandler(0)
    , FirstUnusedHandle(-1)
{
    memset(FreeLists, 0, sizeof(FreeLists));
    EnableDefrag = true;
    EnableFullDefragIfPartialFails = true;
    MaxFreeSizeBeforeDefrag = 0x80000;
    MaxFreeSizeBeforeFailure = 0x100000;
    MaxBlocksToTryOnPartialDefrag = 16;
}

CHandleBasedMemoryPool::~CHandleBasedMemoryPool()         // 0x00A02DB0
{
    Uninitialise();
}
