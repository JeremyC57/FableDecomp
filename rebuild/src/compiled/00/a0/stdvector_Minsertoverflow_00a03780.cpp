// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __true_type&, size_type fill_len, bool atend) -- (vector<CUnprovenElement_00a03780*>) STLport POD growth insert: allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@PAVCHeader@CHandleBasedMemoryPool@@V?$allocator@PAVCHeader@CHandleBasedMemoryPool@@@std@@@std@@IAEXPAPAVCHeader@CHandleBasedMemoryPool@@ABQAV34@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03780, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CUnprovenElement_00a03780*` -- DESCRIPTIVE element type: `CUnprovenElement_00a03780*` is a placeholder for an unidentified 4-byte pointer element; evidence: its only caller is the out-of-line push_back after it (landed as the descriptive CRetailVector_dword); the element is not named.
//   Family F007 (32 byte-identical bodies; the same STLport source as family F005, split from it only by the int3 padding):
//   the manifest label "Std_Vector_Insert_Range" is propagated and wrong (no range is inserted). STLport 4.6 `vector<_Tp>::_M_insert_overflow(pos, x,
//   const __true_type&, fill_len, atend)` (the protected POD overload, defined in the class body) verbatim.
// Form: as row 0x006422B0 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#include "stlport/fable_containers.h"
#include "engine/CHandleBasedMemoryPool.h"   // CHandleBasedMemoryPool::CHeader
namespace std {
template void vector<CHandleBasedMemoryPool::CHeader*>::_M_insert_overflow(CHandleBasedMemoryPool::CHeader**, CHandleBasedMemoryPool::CHeader* const&, const __true_type&, unsigned int, bool);
}
