// std::fill<CArray<C3DVector>*, CArray<C3DVector> >(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>& value) -- assigns the value to every array from first to last
// Leaf: ??$fill@PAV?$CArray@VC3DVector@@@@V1@@std@@YIXPAV?$CArray@VC3DVector@@@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCD8F0, oracle length 37 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Form: as row 0x00A74E20 (the same template function, other types), shared headers.
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/C3DVector.h"
#include "engine/CArray.h"

template void std::fill(CArray<C3DVector>*, CArray<C3DVector>*, const CArray<C3DVector>&);
