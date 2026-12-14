// std::vector::reserve(n) -- Grow capacity without changing the number of elements.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Layout: retail reserve00a85a60 divides pointer differences by40; owned CNavigationLayer is40bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a85a60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?reserve@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

typedef CNavQuadTree::CNavigationLayer Layer;
template void std::vector<Layer>::reserve(unsigned int);
