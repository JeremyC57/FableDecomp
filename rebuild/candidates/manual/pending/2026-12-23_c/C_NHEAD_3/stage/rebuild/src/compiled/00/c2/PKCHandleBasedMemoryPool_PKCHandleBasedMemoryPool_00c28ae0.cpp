// PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool() -- zeroes the buffer, size and count words, clears the 256 free lists, makes the default failure handler the current one and sets the four defragmentation defaults
// Leaf: ??0PKCHandleBasedMemoryPool@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28AE0, length 158 bytes. Callee: ClearFreeLists 0x00C28200.
// Name: descriptive (libpk has no PDB or RTTI). The class is this library's copy of the engine's CHandleBasedMemoryPool; it stores vftable 0x012B4098, as the destructor 0x00C287E0 does.
// Layout: libpk/PKCHandleBasedMemoryPool.h. The pool holds its default failure handler (+0x34, vftable 0x012B37FC) and a pointer to the current one (+0x38); the engine's pool has only the pointer.
// Shape: retail opens an exception frame but stores no state. ClearFreeLists does not throw; the frame comes from the handle vector's VC7.1 default constructor, `vector() { _Buy(0); }`,
//   whose call of the throwing _Xlen (0x00C28DC0) folds away after the frame is laid out. Retail's FuncInfo 0x0136CED0 has one unwind action (the handler at +0x34, funclet 0x012134E3).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_LIBPK_POOL_CONSTRUCTOR
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"
PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool()
    : Buffer(0), UnalignedBuffer(0), PoolSize(0), AllocatedSize(0), NumAllocations(0), LockCount(0),
      FailureHandler(0),
      FirstUnusedHandle(-1)
{
    ClearFreeLists();
    FailureHandler = &DefaultFailureHandler;
    MaxFreeSizeBeforeDefrag = 0x80000;
    MaxFreeSizeBeforeFailure = 0x100000;
    EnableFullDefragIfPartialFails = 1;
    MaxBlocksToTryOnPartialDefrag = 0x10;
}
