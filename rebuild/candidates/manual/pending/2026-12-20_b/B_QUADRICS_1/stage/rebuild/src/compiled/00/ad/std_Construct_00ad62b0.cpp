// std::_Construct(QuadricOptimiserInternals::CUniqueVertex*, const QuadricOptimiserInternals::CUniqueVertex&) -- placement copy of an optimiser unique vertex: exists flag and two index lists (out-of-line set copies)
// Retail: Fable.exe @ 0x00AD62B0, 41 bytes; __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CIndexList copy ctor @ 0x00AD3A10 (x2).
// Leaf: ??$_Construct@VCUniqueVertex@QuadricOptimiserInternals@@V12@@std@@YIXPAVCUniqueVertex@QuadricOptimiserInternals@@ABV12@@Z
#define FABLE_RETAIL_STLP_SET_COPY                         // 0x00AD3A10 is called
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
template void std::_Construct(QuadricOptimiserInternals::CUniqueVertex*, const QuadricOptimiserInternals::CUniqueVertex&);
