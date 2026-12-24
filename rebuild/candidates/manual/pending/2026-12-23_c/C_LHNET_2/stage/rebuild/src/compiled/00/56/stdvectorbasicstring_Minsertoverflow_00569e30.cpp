// std::vector<basic_string>::_M_insert_overflow(basic_string* pos, const basic_string& x, const __false_type&, size_type fill_len, bool atend) -- STLport vector growth: move into a max(size, n)+size block with x inserted fill_len times at pos
// Leaf: ?_M_insert_overflow@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEXPAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@2@ABV32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569E30, 225 bytes, thiscall `ret 14h`. Callers: vector<string>::push_back
//   0x0056A2D0 (`_M_insert_overflow(_M_finish, x, __false_type(), 1, true)`) and the string-vector inserts of the
//   scoreboard/HTTP TU. The catalog label "Vector_ReallocateStructArray" is descriptive.
// Callees: malloc @ 0x00BFEA0E (allocator::allocate, 12-byte strings), __uninitialized_copy @ 0x00568E70 (x2) and
//   __uninitialized_fill_n @ 0x00568F10 (this chunk's rows), basic_string::_M_range_initialize(const char*, const
//   char*, const forward_iterator_tag&) @ 0x00567D00 (landed; the fill_len == 1 copy construct), _M_clear()
//   @ 0x00569A40 (landed: destroy the old strings, free the block).
// Layout: STLport vector {_M_start, _M_finish, _M_end_of_storage}; basic_string<char> 12 bytes.
// Shape: STLport 4.x `_M_insert_overflow(.., const __false_type&, ..)` verbatim: `old_size = size(); len = old_size +
//   (max)(old_size, fill_len)` (max through references: the `lea ecx` pick between the spilled size and the
//   fill_len slot), allocate, copy the prefix, `_Copy_Construct` when fill_len == 1 else fill_n, copy the suffix
//   unless atend, `_M_clear()`, `_M_set(..)`. The two opt-ins keep the tag-taking helpers out of line with visible bodies
//   that never touch the tag, so VC7.1 homes every `__false_type()` / tag temporary on the live `atend` slot
//   (GOTCHAS 0x4ADB50).
// Source: an explicit instance of the shared stlport/fable_containers.h body over the shared std::string (link-first, C_LHNET_2); the row-local models are gone.
#include "rebuild_abi.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template void std::vector<std::string>::_M_insert_overflow(std::string*, const std::string&, const std::__false_type&, unsigned int, bool);
