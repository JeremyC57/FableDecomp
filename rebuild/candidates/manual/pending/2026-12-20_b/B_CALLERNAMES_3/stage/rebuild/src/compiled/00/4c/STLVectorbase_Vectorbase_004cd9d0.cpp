// std::_Vector_base::_Vector_base(unsigned int n, const allocator<unsigned long>& a) -- STLport vector base for 4-byte elements: null the three pointers, allocate room for n elements, finish = start, end of storage = start + n
// Leaf: ??0?$_Vector_base@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@IABV?$allocator@VCCharString@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD9D0, 56 bytes, thiscall `ret 8` (n and the allocator reference).
// Caller: 0x0057FCEB, the vector<unsigned long>(size_type n, const unsigned long& value) constructor at 0x0057FCDD
//   (manifest "std::vector<ulong>::vector"; it fills the block through 0x0044B150 afterwards). The body is one COMDAT
//   per 4-byte element type, each kept apart (retail does no identical-COMDAT folding, R35-1); byte twin of the landed
//   _Vector_base<long> 0x0050FA40 (respelt from _Vector_base<void*> at landing def36_vb).
// Callee: malloc 0x00BFEA0E (`__cdecl`, result kept: `add esp,4`).
// Shape: STLport `_Vector_base(n, a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0) { _M_start =
//   _M_end_of_storage.allocate(n); _M_finish = _M_start; _M_end_of_storage._M_data = _M_start + n; }` with the
//   end-of-storage pointer in an `_STLP_alloc_proxy` over the empty allocator; `allocate(n)` = `n != 0 ? malloc(n * 4) : 0`
//   reuses the shared zero register for the null block. The catalog's "std::vector_ctor" is descriptive.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template class std::_Vector_base<CCharString, std::allocator<CCharString> >;
