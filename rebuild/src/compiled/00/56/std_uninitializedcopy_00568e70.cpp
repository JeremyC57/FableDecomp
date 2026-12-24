// std::__uninitialized_copy(const basic_string* first, const basic_string* last, basic_string* result, const __false_type&) -- STLport placement copy of a range of strings into raw storage
// Leaf: ??$__uninitialized_copy@PAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@PAV12@@std@@YIPAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@PAV10@00ABU__false_type@0@@Z
// Bounds: int3-after-noreturn row: RELOCATION_MATCH against the 149-byte row read straight from Fable.exe (byte 148 is the 0xCC VC7.1 emits after the final noreturn _M_throw_length_error call; the chunk row and q.py strip it as padding). Land against an N+1 oracle row (GOTCHAS: int3-after-noreturn rows).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00568E70, 148 bytes (the noreturn length-error call is the last instruction),
//   /Gr `__fastcall` (first in ecx, last in edx, result and the tag on the stack: `ret 8`). Callers:
//   vector<string>::_M_insert_overflow 0x00569E30 (twice). The catalog label "std_uninitialized_copy_range_strings"
//   is descriptive.
// Callees: malloc @ 0x00BFEA0E (allocator<char>::allocate), memmove @ 0x00BFEAE6 (__copy_trivial),
//   _String_base<char>::_M_throw_length_error() const @ 0x00565A30 (never returns).
// Layout: STLport basic_string<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x `for (; first != last; ++first, ++cur) _Construct(&*cur, *first); return cur;` with the
//   whole string copy constructor inline: `_String_base(s.get_allocator())` (three zero stores after the
//   placement null test), `_M_range_initialize(s._M_start, s._M_finish)` = `_M_allocate_block(n + 1)` (the
//   never-true `cmp ebp,-1 ; ja` then `jbe` on zero), `uninitialized_copy` -> `__copy_trivial` (memmove when
//   non-empty) and the terminator. first/last live in the two frame words, the source's finish in the dead
//   `result` argument slot.
// Source: an explicit instance of the shared stlport/fable_containers.h body over the shared std::string (link-first, C_LHNET_2); the row-local models are gone.
#include "rebuild_abi.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template std::string* __fastcall std::__uninitialized_copy<std::string*, std::string*>(std::string*, std::string*, std::string*, const std::__false_type&);
