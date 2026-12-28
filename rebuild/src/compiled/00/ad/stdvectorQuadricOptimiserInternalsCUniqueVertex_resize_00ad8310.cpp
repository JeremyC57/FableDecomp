// std::vector<QuadricOptimiserInternals::CUniqueVertex>::resize(unsigned int) -- resize, filling with default records
// Leaf: ?resize@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD8310, 44 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. STLport 4.6 `void resize(size_type n) { resize(n, _Tp()); }`.
// Unit: this file also holds 0x00AD4C40, the default constructor of CUniqueVertex. No source text exists for it: FableWin.pdb lists it without
//   lines, so the compiler made it, inline and pick-any. This function is its only caller in Fable.exe (0x00AD831A). 0x00AD4C40 is a thin row.
// Callees: CUniqueVertex::CUniqueVertex() 0x00AD4C40, resize(n, const CUniqueVertex&) 0x00AD8090, ~CUniqueVertex 0x00AD4A70.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "engine/CArray.h"
#include "engine/QuadricOptimiserTypes.h"

template void std::vector<QuadricOptimiserInternals::CUniqueVertex>::resize(unsigned int);
