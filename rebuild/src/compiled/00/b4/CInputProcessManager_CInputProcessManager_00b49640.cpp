// CDynamicObjectHeap<56, 16>::~CDynamicObjectHeap() -- the fixed-size object heap's destructor: this class's vftable, Release() (the chained allocator blocks freed), then the out-of-line base destructor as the tail jump
// Leaf: ??1?$CDynamicObjectHeap@$0DI@$0BA@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B49640, 22 bytes: push esi ; mov esi,ecx ; mov [esi], offset vftable ; call Release ;
//   mov ecx,esi ; pop esi ; jmp ~CDynamicObjectHeapBase.
// Identity: it stores vftable 0x012A20FC, RTTI .?AV?$CDynamicObjectHeap@$0DI@$0BA@@@ (CDynamicObjectHeap<56, 16> : CDynamicObjectHeapBase;
//   slot 0 the scalar deleting destructor 0x00B49710, which expands this body inline, slot 1 Release 0x00B48E10); FableWin.pdb
//   ??1?$CDynamicObjectHeap@$0DI@$0BA@@@UAE@XZ (one PDB). No call sites: the out-of-line copy of the template's header-inline destructor.
//   wfb1 (2026-12-01): was a free stand-in over CInputProcessManager that typed the vftable address in as a number.
// Callees: CDynamicObjectHeap<56, 16>::Release() 0x00B48E10 (private virtual, called directly: ?Release@?$CDynamicObjectHeap@$0DI@$0BA@@@EAEXXZ),
//   CDynamicObjectHeapBase::~CDynamicObjectHeapBase() 0x00F36C90.
// Layout: engine/CDynamicObjectHeap.h (FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE: the header-inline destructor body, instantiated here).
// wfh4 F-WB1-HEAP (2026-12-01): the destructor body moves from this row onto the header opt-in (RN-B3-4 debt closed).
#define FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE
#include "engine/CDynamicObjectHeap.h"

template CDynamicObjectHeap<56, 16>::~CDynamicObjectHeap();
