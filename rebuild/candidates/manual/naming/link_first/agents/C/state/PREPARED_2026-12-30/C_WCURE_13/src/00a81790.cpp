// std::vector<C2DBoxF>::operator=(const vector& x) -- STLport assignment: if x is not *this, grow into a fresh block (malloc, copy-construct, free the old one) when x is larger than the capacity, else assign over the live elements and copy-construct the tail; size becomes x.size()
// Leaf: ??4?$vector@VC2DBoxF@@V?$allocator@VC2DBoxF@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00a81790, 253 bytes, thiscall, returns *this, `ret 4`.
// Identity (proven): Ego_r.pdb ??4?$vector@VC2DBoxF@@...@QAEAAV01@ABV01@@Z; CNavQuadTree::Initialise 0x00A7A8D0 calls it on this+0x5C = CNavQuadTree::DetailedAreas (vector<C2DBoxF>, after ActionPoints at +0x50).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __copy_ptrs<T>(first, last, result, const __false_type&) 0x00A7EA30 and
//   __uninitialized_copy<const T*, T*>(first, last, result, const __false_type&) 0x00A7EA70 (both __fastcall, out of line).
// Shape (family L030): STLport 4.6 vector.c operator= verbatim (trivial destructors fold _Destroy away); the empty tags
//   are homed on the x argument slot, which VC7.1 does only when the two tag-taking helpers have same-TU bodies
//   out of line (those of the shared header).
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
template std::vector<C2DBoxF>& std::vector<C2DBoxF>::operator=(const std::vector<C2DBoxF>&);
