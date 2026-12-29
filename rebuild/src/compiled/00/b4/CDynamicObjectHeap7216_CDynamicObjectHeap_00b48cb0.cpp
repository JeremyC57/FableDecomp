// CDynamicObjectHeap<72,16>::CDynamicObjectHeap(bool allow_heap_to_grow) -- an empty heap; the 16 entries of its own block go on the free list, the last one first
// Leaf: ??0?$CDynamicObjectHeap@$0EI@$0BA@@@QAE@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B48CB0, 89 bytes, thiscall, `ret 4`. Callee: CDynamicObjectHeapBase::CDynamicObjectHeapBase 0x00F36C60.
// Identity (proven): class table 0x012A20F0 with the RTTI name of CDynamicObjectHeap<72,16>; FableWin.pdb and Ego_r.pdb name the constructor. FreeList +0x14, StartBlock +0x18, AllowHeapToGrow +0x49C.
// This is the file of all copies of the template that Fable.exe has for this size (engine_lighting.obj in FableWin.pdb); the other rows include it:
//   Release 0x00B48D40, CreateMoreBlocks 0x00B48F90, Alloc 0x00B49610, ~CDynamicObjectHeap 0x00B495F0, scalar deleting destructor 0x00B496E0
// The bodies stand in engine/CDynamicObjectHeap.h. The explicit instantiation makes the compiler write every copy; in the game its use by the heap of engine_lighting.cpp does.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_BODIES
#include "engine/CDynamicObjectHeap.h"

template class CDynamicObjectHeap<72, 16>;
