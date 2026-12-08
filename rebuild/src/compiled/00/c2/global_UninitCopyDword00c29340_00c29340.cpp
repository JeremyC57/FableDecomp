// std::_Uninit_copy(CHandleInfo* _First, CHandleInfo* _Last, CHandleInfo* _Dest, allocator<CHandleInfo>& _Al,
//   _Nonscalar_ptr_iterator_tag) -- VC7.1 Dinkumware <memory> copy into raw storage through the allocator: construct [_First, _Last)
//   at _Dest, return the advanced _Dest
// Leaf: ??$_Uninit_copy@PAVCHandleInfo@PKCHandleBasedMemoryPool@@PAV12@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@YIPAVCHandleInfo@PKCHandleBasedMemoryPool@@PAV12@00AAV?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z
// Flags: /EHsc /Gr
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1): the
//   element type comes from libpk/PKCHandleBasedMemoryPool.h's FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE branch, which includes the
//   genuine <vector>.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29340, 38 bytes, __fastcall under /Gr (_First ecx, _Last edx; _Dest, &_Al and the
//   empty tag on the stack, `ret 0Ch`).
// Callers: the forwarding wrapper 0x00C294F0 (`_Uninitialized_copy(first, last, dest, al)` -> `_Uninit_copy(..., _Ptr_cat(first,
//   dest))`), the vector insert helpers 0x00C295B0 / 0x00C298D0 and the catch funclet 0x00C29A3C; the 0x00C298D0 object built on the
//   same headers calls this spelling where retail calls 0x00C29340.
// Shape: genuine <memory> `_TRY_BEGIN for (; _First != _Last; ++_Dest, ++_First) _Al.construct(_Dest, *_First); _CATCH_ALL ...`:
//   the try/catch is dropped by VC7.1 because the trivial copy cannot throw; empty-range test first, placement-new null test on
//   _Dest, one dword copy through esi, both pointers stepped by 4, _Dest returned in eax.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

namespace std {
template PKCHandleBasedMemoryPool::CHandleInfo* _Uninit_copy<PKCHandleBasedMemoryPool::CHandleInfo*,
    PKCHandleBasedMemoryPool::CHandleInfo*, allocator<PKCHandleBasedMemoryPool::CHandleInfo> >(
    PKCHandleBasedMemoryPool::CHandleInfo*, PKCHandleBasedMemoryPool::CHandleInfo*, PKCHandleBasedMemoryPool::CHandleInfo*,
    allocator<PKCHandleBasedMemoryPool::CHandleInfo>&, _Nonscalar_ptr_iterator_tag);
}
