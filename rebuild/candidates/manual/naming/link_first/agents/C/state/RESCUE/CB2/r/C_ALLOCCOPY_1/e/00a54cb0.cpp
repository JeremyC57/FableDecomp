// std::vector::operator=(const vector& x) -- (vector<C3DAnimationSequenceData::C3DVectorWord>) STLport assignment: if x is not *this, grow into a fresh block (_M_allocate_and_copy, free the old one) when x is larger than the capacity, else assign over the live elements or copy-construct the tail; size becomes x.size()
// Leaf: ??4?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54CB0, 268 bytes, thiscall, returns *this, `ret 4`.
// Identity: Ego_r.pdb ??4?$vector@VC3DVectorWord@C3DAnimationSequenceData@@...@QAEAAV01@ABV01@@Z. Callers: four sites in
//   0x00A4EFC0 (the C3DAnimationSequenceData compressor: it sets PositionTrackMode, bits 2-3 of byte +0x0B, right before
//   each assignment of a local position-track vector) and the CArray<C3DVectorWord>::operator= forwarder 0x00A54DE0.
//   The element is 6 bytes (0x2AAAAAAB, no shift) = Ego_r C3DAnimationSequenceData::C3DVectorWord {short X, Y, Z}
//   (class key V; C3DAnimationSequenceData::PositionTrack is a C3DVectorWord*). The catalog's
//   "Array_C3DVectorWord_Assign" is descriptive.
// Callees: _M_allocate_and_copy(n, first, last) 0x00A53650 (thiscall, out of line; the landed source calls the element
//   C3DTriangle2 -- NAME_FIXES), free 0x00BFEA14 (_M_clear's deallocate; the trivial _Destroy vanishes),
//   __copy(first, last, result, const random_access_iterator_tag&, int*) 0x00A52260 and __uninitialized_copy(first, last,
//   result, const __false_type&) 0x00A52040 (both /Gr __fastcall).
// Shape: STLport 4.6 _vector.c operator= verbatim (landed twin 0x00A46790); the empty tags are homed on the x argument
//   slot because __copy / __uninitialized_copy have same-TU noinline bodies.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_READ
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationSequenceData.h"
template std::vector<C3DAnimationSequenceData::C3DVectorWord >& std::vector<C3DAnimationSequenceData::C3DVectorWord >::operator=(const std::vector<C3DAnimationSequenceData::C3DVectorWord >&);
