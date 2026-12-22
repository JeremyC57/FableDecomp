// std::vector::operator=(const vector<pair<EBodyLocation, CWoundMorphs::CEntry> >& x) -- STLport copy assignment of a wound-morph map's entries: reallocate and copy when x outgrows the capacity, else assign over the live prefix and copy-construct the rest
// Leaf: ??4?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$allocator@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00674520, 313 bytes, thiscall `ret 4`, returns `*this`. Callers:
//   CCreatureDef::operator= 0x00675C00 (landed: the CVectorMap<EBodyLocation, CWoundMorphs::CEntry> payload's vector),
//   CTCCarryable::OnKill 0x00674790 (twice) and 0x00674B89.
// Callees (out of line in this TU): malloc 0x00BFEA0E (allocate), __uninitialized_copy(.., const __false_type&)
//   0x00673D30, free 0x00BFEA14 (deallocate), __copy_ptrs(.., const __false_type&) 0x00673760 (`__fastcall`).
// Label correction: the catalog "Vector_Assign_44byte" -- the 44-byte element is pair<EBodyLocation,
//   CWoundMorphs::CEntry> (Ego_r.pdb CEntry: Location .. PermanentScarStrength, 40 bytes).
// Shape: STLport 4.6 operator= verbatim: `_M_allocate_and_copy` inlined around the out-of-line __uninitialized_copy,
//   `_M_clear` = the (vanishing) trivial _Destroy loop + the null-tested free; `__copy_ptrs(.., __false_type)` is an
//   out-of-line call here; the helpers are same-TU noinline bodies (auto_inline off) that never touch their tags, so
//   VC7.1 homes x._M_finish and the empty tags in x's dead argument slot, as retail.
// B_SH_VECOVF_POD (2026-12-22): the row-local vector is replaced by the shared stlport/fable_containers.h and engine/CWoundMorphs.h, so its copies of 0x00673760 and 0x00673D30 equal their homes. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
typedef std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry> > TWounds;
template TWounds& TWounds::operator=(const TWounds&);
