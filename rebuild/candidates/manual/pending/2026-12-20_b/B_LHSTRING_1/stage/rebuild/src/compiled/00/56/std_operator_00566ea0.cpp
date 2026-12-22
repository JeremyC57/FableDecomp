// std::operator!=(const basic_string& s, const char* text) -- STLport string-vs-C-string inequality: lengths first, then the characters
// Leaf: ??$?9DV?$char_traits@D@std@@V?$allocator@D@1@@std@@YA_NABV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566EA0, 79 bytes, `__cdecl` (`ret`, 10 callers in the scoreboard /
//   HTTP code: 0x0056156C.., 0x0083FA1C, 0x008412BA). It returns FALSE when the sizes and bytes agree
//   (`mov eax,1 ; test al,al ; sete cl`): STLport's `operator!=(const basic_string&, const _CharT*)` = `!(s == text)`
//   with operator== inlined.
// Callees: none (strlen and memcmp are the /Oi intrinsics: the `inc eax ; test cl,cl` scan and `repe cmpsb`).
// Shape: STLport 4.x verbatim: `size_t n = _Traits::length(s2); return s.size() == n &&
//   _Traits::compare(s.data(), s2, n) == 0;` inlined under `!`, which leaves the materialised 1/0 then the
//   `sete` inversion in both tails.
// B_LHSTRING_1 (2026-12-22): the explicit instance of the shared header's body, under the name every caller binds. Bytes unchanged.
#include "fable_compiler.h"
#include "stlport/fable_string.h"

template bool std::operator!=(const std::basic_string<char>& s, const char* c);
