#include "rebuild_abi.h"
// Leaf: ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z
// CSimpleMemoryPool::SetCapacity @ 0x00a5c5c0
// mov eax,[esp+4]; add eax,0xf; shr eax,4; shl eax,4; mov [ecx+8],eax; ret 4
// Round the requested size up to the next multiple of 16 and store as capacity.
// NF533 (2026-11-30): the row-local class ported onto engine/CSimpleMemoryPool.h's retail branch (FABLE_RETAIL_CSIMPLEMEMORYPOOL:
//   Capacity +0x08, the header's offset assert; Ego_r ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z).
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#include "engine/CSimpleMemoryPool.h"
void CSimpleMemoryPool::SetCapacity(unsigned long n)
{
    Capacity = ((n + 0xf) / 16) * 16;
}