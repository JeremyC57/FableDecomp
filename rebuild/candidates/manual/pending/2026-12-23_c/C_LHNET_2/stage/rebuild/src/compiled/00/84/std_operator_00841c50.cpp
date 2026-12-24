// std::operator+(const char* s, const basic_string& y) -- STLport string concatenation of a C string and a string: reserve strlen(s) + size(), append both, return the result by value
// Leaf: ??$?HDV?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@PBDABV10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00841C50, 210 bytes, __cdecl returning the string through the hidden pointer (`ret`).
// Identity: STLport 4.x `operator+(const _CharT* __s, const basic_string<_CharT,_Traits,_Alloc>& __y)` -- the landed
//   operator+(const basic_string&, const basic_string&) 0x00569690 with the first operand a C string: `__n =
//   _Traits::length(__s)`, `__result.append(__s, __s + __n)` then `__result.append(__y)`. Sibling of 0x00841B70. The manifest
//   label "String_PrependFromRange" is descriptive.
// Callees: malloc 0x00BFEA0E, basic_string::append<const char*>(first, last, const forward_iterator_tag&) 0x00567D60 and
//   append<char*> 0x00567400 (landed), _M_range_initialize 0x00567D00 (the return
//   copy), free 0x00BFEA14, puts 0x00BFEAF2 / abort 0x00BFEAEC (the inlined length error, ending `jmp abort`).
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

template basic_string<char> operator+(const char*, const basic_string<char>&);

}
