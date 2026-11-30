#include "rebuild_abi.h"
// Leaf: ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z
// CSimpleMemoryPool::SetCapacity @ 0x00a5c5c0
// mov eax,[esp+4]; add eax,0xf; shr eax,4; shl eax,4; mov [ecx+8],eax; ret 4
// Round the requested size up to the next multiple of 16 and store as capacity.
// NF533 (2026-11-30): the row-local class ported onto engine/CSimpleMemoryPool.h's retail branch (FABLE_RETAIL_CSIMPLEMEMORYPOOL:
//   Capacity +0x08, the header's offset assert; Ego_r ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z).
// NF535 (2026-11-30; RHP5-9 EQ branch, NF531-3): retail auto-inlines SetCapacity into the constructor 0x00A5C570 (same TU, /Ob2) and
//   keeps this out-of-line copy; the rebuild's constructor row carries SetCapacity inline and emits it as a pick-any COMDAT (pk EQ at this
//   address). So this row defines SetCapacity `inline` (row-carried, the NF532-1 ~CShape form) and emits it as a pick-any COMDAT too, not
//   a strong copy: the two copies are one symbol at link (0 duplicates added).
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#include "engine/CSimpleMemoryPool.h"
inline void CSimpleMemoryPool::SetCapacity(unsigned long n)
{
    Capacity = ((n + 0xf) / 16) * 16;
}

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the inline SetCapacity, compiled with inline expansion off, so this
//   object emits ?SetCapacity@CSimpleMemoryPool@@QAEXK@Z as a pick-any COMDAT (an anonymous-namespace function; the HP1 0x00430370 inline_depth form without a local class). Internal to this TU.
#pragma inline_depth(0)
void UseSetCapacity(CSimpleMemoryPool& pool, unsigned long n)
{
    pool.SetCapacity(n);
}
#pragma inline_depth()
}
