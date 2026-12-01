// CDynamicObjectHeap<156,2100>::~CDynamicObjectHeap() -- this class's vftable, Release() (every grown allocator block freed), then ~CDynamicObjectHeapBase as the tail jump
// Leaf: ??1?$CDynamicObjectHeap@$0JM@$0IDE@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF89F0, 22 bytes, thiscall.
// Identity: the vftable stored is 0x0129F644, RTTI .?AV?$CDynamicObjectHeap@$0JM@$0IDE@@@ : CDynamicObjectHeapBase; its caller is the scalar
//   deleting destructor 0x00AF8A70 in slot 0 of that vftable. Ego_r.pdb / FableWin.pdb have the template (engine/CDynamicObjectHeap.h:
//   `virtual ~CDynamicObjectHeap();`) but no <156,2100> names: the spelling is the template's mangling for the RTTI arguments.
//   The landed "DtorIPM_B(CInputProcessManager*)" stand-in and its "SubCleanup" callee were made up.
// Callees: CDynamicObjectHeap<156,2100>::Release 0x00AF8860 (a direct call: the destructor's own class), ~CDynamicObjectHeapBase 0x00F36C90.
// wfb1 (2026-12-01): was a free stand-in typing the vftable address as a number; now the member destructor on the engine header.
// wfh4 F-WB1-HEAP (2026-12-01): the destructor body moves from this row onto the header opt-in (RN-B3-4 debt closed).
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

template CDynamicObjectHeap<156, 2100>::~CDynamicObjectHeap();
