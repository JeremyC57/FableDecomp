// std::vector<const CTCCreatureGenerator*>::_M_insert_overflow -- STLport growth insert, the POD overload (__true_type): allocate size + max(size, fill_len), memmove head, fill, memmove tail unless atend, free, adopt
// Leaf: ?_M_insert_overflow@?$vector@PBVCTCCreatureGenerator@@V?$allocator@PBVCTCCreatureGenerator@@@std@@@std@@IAEXPAPBVCTCCreatureGenerator@@ABQBV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00514F40, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity (LF21, LF21_VECOVF_1; best evidence, one source): the retail caller 0x00518340 (CThingSearchTools::GetAllTCsInRoughArea, compiled from shared engine headers) binds this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the element type is the caller's (descriptive_names
//   basis one-source:caller-binding). Was the placeholder element instance ?_M_insert_overflow@?$vector@PAVCUnprovenElement_00514f40@@V?$allocator@PAVCUnprovenElemen...
//   The body is STLport 4.6 vector::_M_insert_overflow from the shared header (explicit instantiation; RELOCATION_MATCH).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
class CTCCreatureGenerator;
namespace std {
template void vector<const CTCCreatureGenerator* >::_M_insert_overflow(const CTCCreatureGenerator**, const CTCCreatureGenerator* const&, const __true_type&, unsigned int, bool);
}
