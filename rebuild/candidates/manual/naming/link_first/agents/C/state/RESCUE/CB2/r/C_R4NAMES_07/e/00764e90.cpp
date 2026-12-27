// std::vector<C3DVector, std::allocator<C3DVector>> * std::__copy<std::vector<C3DVector, std::allocator<C3DVector>> *, std::vector<C3DVector, std::allocator<C3DVector>> *, int>(std::vector<C3DVector, std::allocator<C3DVector>> *, std::vector<C3DVector, std::allocator<C3DVector>> *, std::vector<C3DVect
// Leaf: ??$__copy@PAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00764E90, oracle length 66 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::vector<C3DVector> TPoints;
template <> TPoints& TPoints::operator=(const TPoints&);   // 0x0075B8D0
template TPoints* __fastcall std::__copy(TPoints*, TPoints*, TPoints*, const std::random_access_iterator_tag&, int*);
