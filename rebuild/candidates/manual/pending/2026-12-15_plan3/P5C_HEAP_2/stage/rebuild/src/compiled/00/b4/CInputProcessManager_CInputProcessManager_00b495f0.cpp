// CDynamicObjectHeap<72, 16>::~CDynamicObjectHeap() -- this class's vftable, Release() (every grown allocator block freed), then ~CDynamicObjectHeapBase as the tail jump
// Leaf: ??1?$CDynamicObjectHeap@$0EI@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B495F0, 22 bytes, thiscall.
// Identity: the vftable stored is 0x012A20F0, RTTI .?AV?$CDynamicObjectHeap@$0EI@$0BA@@@ : CDynamicObjectHeapBase; its caller is the scalar deleting
//   destructor 0x00B496E0 in slot 0 of that vftable. FableWin.pdb names the template's destructor ??1?$CDynamicObjectHeap@...@@UAE@XZ
//   (engine/CDynamicObjectHeap.h, header-inline in retail); this is its out-of-line copy, as 0x00AF89F0 is for <156,2100> (the same body).
//   The landed "@DtorInputProcessManager@8" stand-in, its CInputProcessManager class and its "MemberDtor_686df0_00b48d40" callee were made up
//   (P5C_HEAP_2, pilot PILOT_HEAP2).
// Callees: CDynamicObjectHeap<72, 16>::Release 0x00B48D40 (a direct call: the destructor's own class), ~CDynamicObjectHeapBase 0x00F36C90.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

template CDynamicObjectHeap<72, 16>::~CDynamicObjectHeap();
