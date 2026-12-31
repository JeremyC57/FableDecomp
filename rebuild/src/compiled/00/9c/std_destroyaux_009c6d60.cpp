// std::__destroy_aux(CFileInstaller::CBufferChunk* first, CFileInstaller::CBufferChunk* last, const __false_type&) -- run the inlined ~CBufferChunk over [first, last): give each chunk's memory back to the global allocator
// Inline-budget: /d2inlT114 -- the home 0x009C6020 (~CBufferChunk) compiles under the same flag; without it this TU's pick-any
//   ~CBufferChunk copy differs from the home's (69 v 98 bytes, the Deallocate expansion), with it the copy is comdat_cmp IDENTICAL and the
//   leaf still matches (B2 kit B_PICKHOME_2, 2026-12-20; folded into the resend of B_PICKHOME_1).
// Flags: /d2inlT114
// Revisit: inline-depth -- byte-exact under a per-row inline-threshold flag retail most likely never set per file; redo flag-free once the
//   retail mechanism for the Deallocate expansion is found.
// Inline: the header inlines CMemoryAllocator::Deallocate and Destroy (engine/CMemoryAllocator.h opt-in
//   FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE) are plain inline; VC7.1 expands both here at its default threshold (NF145 sweep:
//   MATCH with no inline control; the nf140 FABLE_FORCEINLINE is gone from the header).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C6D60, length 123 bytes (padded to 128).
// Leaf: ??$__destroy_aux@PAVCBufferChunk@CFileInstaller@@@std@@YIXPAVCBufferChunk@CFileInstaller@@0ABU__false_type@0@@Z
// Label: the catalog "_Destroy_range<std::allocator<CFileInstaller::CBufferChunk>>" names the element correctly: the
// stride is 8 = Ego_r.pdb CBufferChunk {Mem +0, Used +4}; as an STLport out-of-line body it is `__destroy_aux(first,
// last, const __false_type&)` (nine callers in the CFileInstaller code, 0x009C52E7 ...).
// Convention: LTCG register form -- first in ecx, last in edx, the tag pointer on the stack (`ret 4`).
// Callees: CMemoryAllocator::EnterSynchronisation @ 0x009F2000 / CMemoryAllocator::LeaveSynchronisation @ 0x009F2010, CMemoryAllocator::InternalDeallocate
//          @ 0x009F2920 / GetAllocationCount @ 0x009F1F10 / ~CMemoryAllocator @ 0x009F2310 / operator delete @ 0x009F1F90.
// Globals: the global allocator @ 0x013CAA90 and its destroy-when-empty flag @ 0x013CAA94.
// Shape: the chunk destructor tests Mem and calls the landed GFFreeFromGlobalAllocator body (0x009A4350) inline, whose
// own null test survives (`test esi,esi` twice) because it sits after the lock call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CMemoryAllocator.h"
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
inline CFileInstaller::CBufferChunk::~CBufferChunk()
{
    if (Mem)
        CMemoryAllocator::Deallocate(Mem);
}
template void std::__destroy_aux<CFileInstaller::CBufferChunk*>(CFileInstaller::CBufferChunk*, CFileInstaller::CBufferChunk*, const std::__false_type&);
