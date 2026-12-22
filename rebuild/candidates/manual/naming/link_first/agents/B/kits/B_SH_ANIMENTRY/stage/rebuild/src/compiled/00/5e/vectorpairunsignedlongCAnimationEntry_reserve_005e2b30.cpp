// vector<pair<unsigned long, CAnimationEntry> >::reserve(unsigned int n) -- STLport vector reserve for the CRC-keyed animation entries: when the capacity is short, copy into a fresh malloc block, destroy and free the old one
// Leaf: ?reserve@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z
// Grade: RELOCATION_MATCH (near-miss retry agent901) -- same-TU auto_inline(off) noinline bodies for __uninitialized_copy and __destroy_aux (tags unnamed) home both __false_type temporaries on n's live argument slot
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E2B30, 226 bytes (+ padding to 240), `ret 4` (__fastcall).
// Callees: 0x00BFEA0E malloc, 0x005E16F0 __uninitialized_copy(first, last, result, __false_type) (landed), 0x00454404
//   __destroy_aux(first, last, __false_type) (ICF-shared body; manifest `_Destroy_range<allocator<CFlash>>`), 0x00BFEA14 free.
// Callers: 0x005E3976 (the CVectorMap<unsigned long, CAnimationEntry> of CAnimationSet).
// Shape: STLport `if (capacity() < n) { old_size = size(); if (_M_start) { tmp = _M_allocate_and_copy(n, _M_start,
//   _M_finish); _M_clear(); } else tmp = _M_end_of_storage.allocate(n); _M_set(tmp, tmp + old_size, tmp + n); }` with
//   the malloc allocator (`n != 0 ? malloc(n * 20) : 0`, `if (p) free(p)`) and both helpers inlined; the two empty
//   `__false_type` tag temporaries are homed in n's argument slot (`lea edx,[esp+18h]`) although n is read again for
//   _M_set, and tmp is spilled to the `push ecx` frame word across the copy/destroy calls.
// Label: catalogued as `std_Vector_Reserve`.
// B_SH_ANIMENTRY (2026-12-22): renamed to vector<pair<unsigned long, CAnimationEntry> >::reserve and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone. 0x00454404 is called under its own name.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_PAIR_ULONG_CANIMATIONENTRY_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"

template void std::vector<std::pair<unsigned long, CAnimationEntry> >::reserve(unsigned int);
