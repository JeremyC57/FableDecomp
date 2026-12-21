// std::vector<C3DVector*>::_M_insert_overflow -- STLport growth insert, the POD overload (__true_type): allocate size + max(size, fill_len), memmove head, fill, memmove tail unless atend, free, adopt
// Leaf: ?_M_insert_overflow@?$vector@PAVC3DVector@@V?$allocator@PAVC3DVector@@@std@@@std@@IAEXPAPAVC3DVector@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00765130, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity (LF21, LF21_VECOVF_1; best evidence, one source): the retail caller 0x007621C0 (NShape::CShape::UpdateSelectedPoint, compiled from the shared STLport header) binds this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the element type is the caller's (descriptive_names
//   basis one-source:caller-binding). Was the placeholder element instance ?_M_insert_overflow@?$vector@PAVCUnprovenElement_00765130@@V?$allocator@PAVCUnprovenElemen...
//   The body is STLport 4.6 vector::_M_insert_overflow from the shared header (explicit instantiation; RELOCATION_MATCH).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
class C3DVector;
namespace std {
template void vector<C3DVector* >::_M_insert_overflow(C3DVector**, C3DVector* const&, const __true_type&, unsigned int, bool);
}
