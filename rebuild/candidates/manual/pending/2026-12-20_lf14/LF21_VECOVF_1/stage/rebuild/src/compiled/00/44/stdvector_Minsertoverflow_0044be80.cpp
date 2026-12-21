// std::vector<CPlayer*>::_M_insert_overflow -- STLport growth insert, the POD overload (__true_type): allocate size + max(size, fill_len), memmove head, fill, memmove tail unless atend, free, adopt
// Leaf: ?_M_insert_overflow@?$vector@PAVCPlayer@@V?$allocator@PAVCPlayer@@@std@@@std@@IAEXPAPAVCPlayer@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044BE80, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity (LF21, LF21_VECOVF_1; best evidence, one source): the retail caller 0x0044A1A0 (CPlayerManager::CreatePlayer, compiled from a row-local STLport model) binds this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the element type is the caller's (descriptive_names
//   basis one-source:caller-binding (row-local model)). Support: binder model row-local; element type from Ego_r CPlayerManager::Players (+12) vector<CPlayer*> (struct_layouts_egor.tsv), the list CPlayerManager::CreatePlayer appends to.
//   Was the placeholder element instance ?_M_insert_overflow@?$vector@PAVCUnprovenElement_0044be80@@V?$allocator@PAVCUnprovenElemen...
//   The body is STLport 4.6 vector::_M_insert_overflow from the shared header (explicit instantiation; RELOCATION_MATCH).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
class CPlayer;
namespace std {
template void vector<CPlayer* >::_M_insert_overflow(CPlayer**, CPlayer* const&, const __true_type&, unsigned int, bool);
}
