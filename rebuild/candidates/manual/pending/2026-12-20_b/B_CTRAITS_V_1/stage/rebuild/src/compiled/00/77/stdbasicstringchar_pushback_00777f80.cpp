// std::basic_string<char>::push_back(char c) -- STLport string push_back: grow to size + max(size, 1) through reserve when the block is full, then store the character and move the terminator
// Leaf: ?push_back@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXD@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00777F80, 84 bytes (+ int3 padding), thiscall `ret 4`.
// Callee: basic_string<char>::reserve(size_type) @ 0x00777DB0.
// Callers: 0x007749F4, 0x00774AAB, 0x00774AB5, 0x00841AD8.
// Label correction: catalogued as `CCharString_PushBack_Char`; the body is STLport `basic_string<char>::push_back`.
// Layout: STLport _String_base<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x verbatim: `if (_M_finish + 1 == _M_end_of_storage._M_data) reserve(size() + (max)(size(),
//   size_type(1))); _M_construct_null(_M_finish + 1); _Traits::assign(*_M_finish, c); ++_M_finish;` -- `max` takes both
//   arguments by reference, so the constant 1 and the size get the two frame words (`mov [esp+4],1`).
// Form: the member of stlport/fable_string.h, explicitly instantiated, as in 0x005693B0. Its copy is pick-any, like those of its callers.
#include "stlport/fable_string.h"

template void std::basic_string<char>::push_back(char);
