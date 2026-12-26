// CSimpleMemoryPool::~CSimpleMemoryPool() -- free the memory blocks, then the base destructor
// Leaf: ??1CSimpleMemoryPool@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00987F10, 22 bytes. Class table 0x0129A064. Callees: CSimpleMemoryPool::ClearMemoryBlocks 0x00A5C600, ~CBaseClassNonCopyable 0x0099A300 (a tail jump).
// Linkage: the inline destructor of engine/CSimpleMemoryPool.h (user-written in both PDBs). Nothing in Fable.exe calls it: its users have the body expanded, among them the deleting destructor 0x00987F30.
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#include "engine/CSimpleMemoryPool.h"

namespace {
// An object of the class, whose destruction makes VC7.1 write the destructor.
void MakeOne()   // Fidelity: scaffolding, not retail; makes the compiler write the function
{
    CSimpleMemoryPool pool(0, 0);
}
}
