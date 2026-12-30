// std::vector<CEnginePrimitiveHandle>::reserve(size_type n) -- grow the handle vector's capacity to n: copy the handles into new storage (adding references) and release the old block, or just allocate when empty
// Leaf: ?reserve@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC5E90, 151 bytes, thiscall, `ret 4`.
// Identity: callers 0x00BC5AF2 / 0x00BC64E2; the out-of-line copy is the landed __uninitialized_copy<CEnginePrimitiveHandle*>
//   0x004400C0 (8-byte elements with vptr 0x0122F598) and the clear 0x00440A70 destroys each handle through its virtual
//   destructor before freeing the block. Catalog "std_vector_reserve_with_copy" is descriptive.
// Callees: malloc @ 0x00BFEA0E (allocate(n), both arms), __uninitialized_copy(first, last, result, const __false_type&)
//   0x004400C0 (/Gr-style __fastcall; the tag homed in the dead `n` slot), _M_clear() 0x00440A70.
// Shape: STLport 4.x `if (capacity() < n) { old_size = size(); if (_M_start) { tmp = _M_allocate_and_copy(n, _M_start,
//   _M_finish); _M_clear(); } else tmp = allocate(n); _M_set(tmp, tmp + old_size, tmp + n); }` with
//   _M_allocate_and_copy inline; the finish pointer parks in the `push ecx` frame word across the malloc call; the
//   copy is a same-TU noinline stand-in so the tag temporary shares the live `n` slot as in retail.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template void std::vector<CEnginePrimitiveHandle>::reserve(unsigned int);

namespace {
// Fidelity: scaffolding, not retail. The use that emits the inline functions (as in the unit of 0x0041BE50 and 0x004400C0).
void UseHandle() { CEnginePrimitiveHandle handle; }
}
