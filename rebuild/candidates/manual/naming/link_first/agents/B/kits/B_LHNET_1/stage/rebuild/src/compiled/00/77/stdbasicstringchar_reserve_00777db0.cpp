// std::basic_string<char>::reserve(unsigned int res_arg) -- STLport string reserve: move the characters into a fresh max(res_arg, size()) + 1 byte block, terminate it and free the old block
// Leaf: ?reserve@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00777DB0, 140 bytes, thiscall `ret 4`.
// Callees: basic_string::_M_throw_length_error() const @ 0x00565A30 (the exceptions-off `puts("basic_string")` +
//   abort trampoline, `__declspec(noreturn)`: VC7.1 keeps the call inline before the dead fall-through, still assumes
//   res_arg in ecx after it, and pushes ebx/ebp/esi only after the check), malloc @ 0x00BFEA0E
//   (allocator<char>::allocate, null for 0), memmove @ 0x00BFEAE6 (the trivial uninitialized_copy), free @ 0x00BFEA14
//   (_M_deallocate_block).
// Callers: basic_string<char>::push_back 0x00777F80 (this chunk) and 0x00774A37, 0x0083EC5A, 0x0083ED7A.
// Label correction: catalogued as `CString_Reserve`; the body is STLport `basic_string<char>::reserve`.
// Layout: STLport _String_base<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x verbatim: `if (res_arg > max_size()) _M_throw_length_error(); n = (max)(res_arg, size()) + 1;
//   new_start = allocate(n); new_finish = uninitialized_copy(_M_start, _M_finish, new_start); _M_construct_null(
//   new_finish); _Destroy(..); _M_deallocate_block(); _M_start = new_start; _M_finish = new_finish; _M_end_of_storage =
//   new_start + n;` -- `max` by reference (the size spilled to the `push ecx` frame word, n stored back over res_arg),
//   the trivial copy is `last == first ? result : memmove(result, first, n) + n`.
#define FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template void std::basic_string<char>::reserve(unsigned int);
