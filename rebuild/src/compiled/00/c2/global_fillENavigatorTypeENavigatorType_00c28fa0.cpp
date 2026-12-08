// std::fill(CHandleInfo* _First, CHandleInfo* _Last, const CHandleInfo& _Val) -- VC7.1 Dinkumware <xutility> fill over the pool's
//   4-byte handle-table entry: `for (; _First != _Last; ++_First) *_First = _Val;`
// Leaf: ??$fill@PAVCHandleInfo@PKCHandleBasedMemoryPool@@V12@@std@@YIXPAVCHandleInfo@PKCHandleBasedMemoryPool@@0ABV12@@Z
// Flags: /EHsc /Gr
// Toolset: the lane default (no marker): std::fill's template is in both the WinDDK 3790.1830 <xutility> and the genuine VS .NET 2003
//   one (SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), and both views emit this leaf byte-identical to retail.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28FA0, 31 bytes (+ int3 padding), __fastcall under /Gr (_First ecx, _Last edx, &_Val on the
//   stack, `ret 4`). No callees.
// Identity: vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n @ 0x00C298D0 fills the insertion hole with
//   `fill(_ITER_BASE(_Where), _ITER_BASE(_Where) + _Count, _Tmp)`; its object built on the same headers calls this spelling where
//   retail calls 0x00C28FA0. Replaces the made-up `fill_ENavigatorType` (an engine enum carried over a byte-identical body).
// Shape: the empty-range test first, the value read through eax and stored through esi, one dword per step.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template void std::fill<PKCHandleBasedMemoryPool::CHandleInfo*, PKCHandleBasedMemoryPool::CHandleInfo>(
    PKCHandleBasedMemoryPool::CHandleInfo*, PKCHandleBasedMemoryPool::CHandleInfo*, const PKCHandleBasedMemoryPool::CHandleInfo&);
