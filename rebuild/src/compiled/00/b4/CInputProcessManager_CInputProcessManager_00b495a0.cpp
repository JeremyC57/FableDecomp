// CDynamicObjectHeap<12, 16>::~CDynamicObjectHeap() -- the heap template's destructor for the 12-byte, 16-per-block heap: the class's own vtable, Release() (every allocator block freed), then the base destructor
// Leaf: ??1?$CDynamicObjectHeap@$0M@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B495A0, 22 bytes (+ int3 padding), thiscall, tail jump:
//   `push esi ; mov esi,ecx ; mov [esi],offset vtable 0x012A20E4 ; call Release 0x00B48C70 ; mov ecx,esi ; pop esi ; jmp ~CDynamicObjectHeapBase 0x00F36C90`.
// Identity: FableWin.pdb ??1?$CDynamicObjectHeap@$0M@$0BA@@@UAE@XZ; the stored vtable is ??_7?$CDynamicObjectHeap@$0M@$0BA@@@6B@ (Ego_d name
//   set; RTTI .?AV?$CDynamicObjectHeap@$0M@$0BA@@@ : CDynamicObjectHeapBase), whose slot 1 is the Release this body calls directly
//   (?Release@?$CDynamicObjectHeap@$0M@$0BA@@@EAEXXZ, Ego_r + FableWin) and whose slot 0 0x00B496B0 expands this same destructor. No retail
//   caller: the out-of-line copy of the header's inline destructor. The catalog's CInputProcessManager label is propagated.
// wfb1 / wfh4 F-WB1-HEAP (2026-12-01): was the free stand-in DtorIPM_D on a row-local one-pointer model with the vtable address typed as a number (purity grade
//   baked_address). Now the template's own destructor from engine/CDynamicObjectHeap.h (FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE),
//   instantiated here.
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

template CDynamicObjectHeap<12, 16>::~CDynamicObjectHeap();
