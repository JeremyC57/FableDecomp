// CHandleBasedMemoryPool::InternalAllocateHandle() -- pop the free-handle chain (FirstUnusedHandle threads free slots of the handle array through the slots themselves; -1 ends it): the popped slot is marked -1 and its index returned; otherwise append a null slot and return the old count
// Leaf: ?InternalAllocateHandle@CHandleBasedMemoryPool@@AAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03040, length 136 bytes.
// Callees: the retail vector's reallocating insert @ 0x00A03900 (_M_insert_overflow).
// Layout: the 0x00A0xxxx pool build -- the 12-byte retail CArray<CHandleInfo> (first/last/end) at +0x438 and
// FirstUnusedHandle at +0x444 (engine/CHandleBasedMemoryPool.h has a 16-byte CArray and +0x448; local model).
// The 0x00C28A80 twin (landed) belongs to the other pool build (+0x43c/+0x44c, out-of-line push_back).
// Shape: the count is a plain `last - first` (no null test); push_back inlined as in the landed PushBackConstant
// family: the null value is a named local (8-byte frame: the empty tag temporary at byte 7, the value at +8),
// a null-checked placement store when there is room, else the insert with the tag, 1, true.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_RESIZEAREA
#include "engine/CHandleBasedMemoryPool.h"

inline CHandleBasedMemoryPool::CHandleInfo::CHandleInfo() : Header(0) { }

long CHandleBasedMemoryPool::InternalAllocateHandle()
{
    long index = FirstUnusedHandle;
    if (index != -1) {
        CHandleInfo& slot = Handles[index];
        FirstUnusedHandle = slot.NextFree;
        slot.NextFree = -1;
        return index;
    }
    long count = Handles.size();
    CHandleInfo empty;
    Handles.push_back(empty);
    return count;
}
