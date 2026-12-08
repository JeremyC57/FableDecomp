// std::fill(CHeader** _First, CHeader** _Last, CHeader* const& _Val) -- VC7.1 Dinkumware <xutility> fill over the pool's
//   defragment block stack: `for (; _First != _Last; ++_First) *_First = _Val;`
// Leaf: ??$fill@PAPAVCHeader@PKCHandleBasedMemoryPool@@PAV12@@std@@YIXPAPAVCHeader@PKCHandleBasedMemoryPool@@0ABQAV12@@Z
// Flags: /EHsc /Gr
// Toolset: the lane default (no marker): std::fill's template is in both the WinDDK 3790.1830 <xutility> and the genuine VS .NET 2003
//   one (SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1); the twin 0x00C28FA0 builds on the lane default.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28FC0, 31 bytes (+ int3 padding), __fastcall under /Gr (_First ecx, _Last edx, &_Val on the
//   stack, `ret 4`). No callees.
// Name (DEF60 2026-12-08, run c298; was the made-up ?fill_ENavigatorType@@YIXPAH0PBH@Z, an engine enum carried over a byte-identical
//   body): reloc_bindings already binds this spelling here (witness 0x00C295B0).
// Identity: vector<PKCHandleBasedMemoryPool::CHeader*>::_Insert_n @ 0x00C295B0 fills the insertion hole with
//   `fill(_ITER_BASE(_Where), _ITER_BASE(_Where) + _Count, _Tmp)`; retail's only two calls to 0x00C28FC0 (0x00C29750, 0x00C29784)
//   both sit in that body
//   (481 bytes, 0x00C295B0..0x00C29790); no absolute reference. ICF: retail holds 34 byte-identical 31-byte copies of this body, each a separate address (the
//   twin 0x00C28FA0, fill<CHandleInfo*>, among them), so nothing is folded here.
// Shape: the empty-range test first, the value re-read through eax and stored through esi, one dword per step.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template void std::fill<PKCHandleBasedMemoryPool::CHeader**, PKCHandleBasedMemoryPool::CHeader*>(
    PKCHandleBasedMemoryPool::CHeader**, PKCHandleBasedMemoryPool::CHeader**, PKCHandleBasedMemoryPool::CHeader* const&);
