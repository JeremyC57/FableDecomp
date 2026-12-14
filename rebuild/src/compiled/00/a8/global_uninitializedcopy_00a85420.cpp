// __uninitialized_copy(const SNavLayerRecord* first, const SNavLayerRecord* last, SNavLayerRecord* result, const __false_type&) -- placement-copy a range of 40-byte records (three STLport vectors -- of indices, of lists, of pairs inside a CVectorMap) and return the end
// Grade: RELOCATION_MATCH (retry helper C) -- the two element __uninitialized_copy callees (0x00A82730, 0x00A83340) that take the __false_type tag by const reference get same-TU noinline bodies; the tags then overlay the dead `result` slot as retail (was DIFFER(320v316), frame-only: tag bytes in their own frame words).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85420, 316 bytes (+ int3 padding), `__fastcall` (first ecx, last edx), `ret 8`.
// Callees: malloc 0x00BFEA0E, memmove 0x00BFEAE6 (the POD vector's __copy_trivial), the list-element
//   __uninitialized_copy 0x00A82730 (4-byte STLport list<16-byte value>, landed as UninitCopy_List16_00a82730) and the
//   16-byte-pair __uninitialized_copy 0x00A83340 (both `__fastcall`, tag by reference).
// Fixed (rename1, 2026-10-24): the middle vector's element was modelled as a 4-byte int (`SNavCell`) whose same-TU
//   __uninitialized_copy stand-in copied one word; 0x00A82730 placement copy-constructs STLport lists (fresh 0x18-byte
//   self-linked header via malloc, then _M_insert_dispatch 0x005152C0 of the source range), so the element is now that
//   list (the model of the landed 0x00A82730) and the stand-in body is the real one. Bytes unchanged.
// Label note: "CNavQuadTree::CopyAllLayers" is a manifest label; the body is the STLport uninitialized_copy of a
//   0x28-byte element (CNavQuadTree::CNavigationLayer is 52 bytes in the PDB, so not that type); modelled by shape.
// Shape: SGI `for (; first != last; ++first, ++result) _Construct(&*result, *first)` with the placement-new null test;
//   the element copy is compiler-generated: three STLport vector copy ctors (_Vector_base(n, a) zero/allocate/set,
//   then __uninitialized_copy into _M_start), the map's empty comparator copied as nothing, its Dirty byte copied.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU bodies of the element __uninitialized_copy instantiations (0x00A82730, 0x00A83340; the tag is taken by
//   const reference and never read): placement-copy each element.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a85420 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_copy@PAVCNavigationLayer@CNavQuadTree@@PAV12@@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

typedef CNavQuadTree::CNavigationLayer Layer;
template Layer* FABLE_FASTCALL std::__uninitialized_copy(Layer*, Layer*, Layer*, const std::__false_type&);
