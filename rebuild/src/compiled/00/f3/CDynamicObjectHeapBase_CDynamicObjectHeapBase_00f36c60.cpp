// CDynamicObjectHeapBase::CDynamicObjectHeapBase() -- link this heap at the head of the global list of heaps and clear its counters and its release flag
// Leaf: ??0CDynamicObjectHeapBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F36C60, length 34 bytes (+ int3 padding).
// Callees: none. Table 0x01301CD4 = CDynamicObjectHeapBase (RTTI). HeapList 0x0143E964 is the head of the list.
// One file: this constructor, the destructor 0x00F36C90, RefCountedRelease 0x00F36CA0, RefCountedReleaseAllHeaps 0x00F36CC0 and the deleting
//   destructor 0x00F36CF0 stand one after the other in Fable.exe; the four others are thin rows of this file. VC7.1 writes the class table and the
//   deleting destructor (31 bytes, the destructor's one store expanded) in the file of the constructor.
// Shape: HeapNext takes the old head, the head becomes `this`, then the flag and the two counters are cleared through one zero register.
#include "engine/CDynamicObjectHeap.h"

CDynamicObjectHeapBase::CDynamicObjectHeapBase()
{
    HeapNext = HeapList;
    HeapList = this;
    RefCountReleaseEnabled = false;
    AllocCount = 0;
    TotalAllocatorBlocks = 0;
}

CDynamicObjectHeapBase::~CDynamicObjectHeapBase()           // 0x00F36C90
{
}

void CDynamicObjectHeapBase::RefCountedRelease()            // 0x00F36CA0
{
    RefCountReleaseEnabled = true;
    if (AllocCount == 0)
        Release();
}

void FABLE_FASTCALL CDynamicObjectHeapBase::RefCountedReleaseAllHeaps()   // 0x00F36CC0
{
    for (CDynamicObjectHeapBase* heap = HeapList; heap != 0; heap = heap->HeapNext)
        heap->RefCountedRelease();
}
