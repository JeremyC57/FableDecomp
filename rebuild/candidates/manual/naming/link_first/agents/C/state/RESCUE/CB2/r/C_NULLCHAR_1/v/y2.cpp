#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CArray.h"

namespace std {
template<> void FABLE_FASTCALL fill(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>& x);   // 0x00BCD8F0
}
template void std::vector<CArray<C3DVector> >::resize(unsigned int, const CArray<C3DVector>&);
