// std::operator+(const basic_string& s, const char* t) -- STLport string concatenation with a C string: reserve size() + strlen(t), append both, return the result by value
// Leaf: ??$?HDV?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00841B70, 219 bytes, __cdecl returning the string through the hidden pointer (`ret`).
// Identity: STLport 4.x `operator+(const basic_string<_CharT,_Traits,_Alloc>& __s, const _CharT* __s2)` -- the landed
//   operator+(const basic_string&, const basic_string&) 0x00569690 with the second operand a C string: `__n =
//   _Traits::length(__s2)` (the inline strlen loop, compared against the zero register), `__result.append(__s2, __s2 + __n)`.
//   Callers are the LHNetworkLib HTTP request builders. The manifest label "String_Concatenate" is descriptive.
// Callees: malloc 0x00BFEA0E, basic_string::append<char*>(first, last, const forward_iterator_tag&) 0x00567400 and
//   append<const char*> 0x00567D60 (both landed),
//   _M_range_initialize 0x00567D00 (the return copy), free 0x00BFEA14 (~__result), puts 0x00BFEAF2 / abort 0x00BFEAEC
//   (the inlined length error; the row ends `jmp abort` -- no int3 after it inside the row).
// Shape: STLport 4.6 _string.c operator+ on the shared stlport/fable_string.h basic_string<char> (retail expands the _Reserve_t
//   constructor's length error in place, `push "basic_string" ; call puts ; jmp abort`); the private range append and _M_range_initialize stay out of line.
// Source: operator+ and append from stlport/fable_string_bodies.h (link-first, C_LHNET_2); both append instances stay out of line, and
//   their visible body tells VC7.1 that the call leaves __result's words alone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

namespace std {

template basic_string<char> operator+(const basic_string<char>&, const char*);

}
