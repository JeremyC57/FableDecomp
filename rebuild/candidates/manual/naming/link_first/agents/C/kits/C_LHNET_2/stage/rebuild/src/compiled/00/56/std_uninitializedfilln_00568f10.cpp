// std::__uninitialized_fill_n(basic_string* first, unsigned int n, const basic_string& x, const __false_type&) -- STLport placement fill of n raw string slots with copies of x
// Leaf: ??$__uninitialized_fill_n@PAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@IV12@@std@@YIPAV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@PAV10@IABV10@ABU__false_type@0@@Z
// Bounds: int3-after-noreturn row: RELOCATION_MATCH against the 143-byte row read straight from Fable.exe (byte 142 is the 0xCC VC7.1 emits after the final noreturn _M_throw_length_error call; the chunk row and q.py strip it as padding). Land against an N+1 oracle row (GOTCHAS: int3-after-noreturn rows).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00568F10, 142 bytes (the noreturn length-error call is the last instruction),
//   /Gr `__fastcall` (first in ecx, n in edx, &x and the tag on the stack: `ret 8`). Caller:
//   vector<string>::_M_insert_overflow 0x00569E30 (the fill_len != 1 arm). The catalog label
//   "ElectrocutedEffect_FillFromRange" is propagated/descriptive.
// Callees: malloc @ 0x00BFEA0E (allocator<char>::allocate), memmove @ 0x00BFEAE6 (__copy_trivial),
//   _String_base<char>::_M_throw_length_error() const @ 0x00565A30 (never returns).
// Layout: STLport basic_string<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x `for (; n > 0; --n, ++cur) _Construct(&*cur, x); return cur;` (unsigned n: `jbe`/`ja`)
//   with the string copy constructor inline exactly as in the sibling __uninitialized_copy 0x00568E70; n lives
//   in the first frame word, x's finish in the second.
// Source: an explicit instance of the shared stlport/fable_containers.h body over the shared std::string (link-first, C_LHNET_2); the row-local models are gone.
#include "rebuild_abi.h"
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template std::string* __fastcall std::__uninitialized_fill_n<std::string*, unsigned int, std::string>(std::string*, unsigned int, const std::string&, const std::__false_type&);
