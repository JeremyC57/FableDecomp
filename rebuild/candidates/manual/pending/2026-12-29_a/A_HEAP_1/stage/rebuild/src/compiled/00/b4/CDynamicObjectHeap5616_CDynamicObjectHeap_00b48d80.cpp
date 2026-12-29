// CDynamicObjectHeap<56,16>::CDynamicObjectHeap(bool allow_heap_to_grow) -- an empty heap; the 16 entries of its own block go on the free list, the last one first
// Leaf: ??0?$CDynamicObjectHeap@$0DI@$0BA@@@QAE@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48D80, 86 bytes, thiscall, `ret 4`. Callee: CDynamicObjectHeapBase::CDynamicObjectHeapBase 0x00F36C60.
// Identity (proven): class table 0x012A20FC with the RTTI name of CDynamicObjectHeap<56,16>; FableWin.pdb and Ego_r.pdb name the constructor. FreeList +0x14, StartBlock +0x18, AllowHeapToGrow +0x39C.
// This is the file of all copies of the template that Fable.exe has for this size (engine_lighting.obj in FableWin.pdb); the other rows include it:
//   Release 0x00B48E10, CreateMoreBlocks 0x00B49010, Alloc 0x00B49660, ~CDynamicObjectHeap 0x00B49640, scalar deleting destructor 0x00B49710
// The bodies stand in engine/CDynamicObjectHeap.h. The explicit instantiation makes the compiler write every copy; in the game its use by the heap of engine_lighting.cpp does.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES
#include "engine/CDynamicObjectHeap.h"

template class CDynamicObjectHeap<56, 16>;
