// basic_string<char>::find(const char* s, unsigned int pos) const -- STLport string search: the index of the first occurrence of the C string s at or after pos, or npos
// Leaf: ?find@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00841790, 84 bytes, __fastcall, `ret 8`.
// Identity: STLport 4.x `size_type find(const _CharT* __s, size_type __pos = 0) const { return find(__s, __pos,
//   _Traits::length(__s)); }` with the out-of-line find(s, pos, n) inlined: strlen loop, `pos + n > size()` -> npos,
//   else std::search over [start + pos, finish) for [s, s + n) and `result != finish ? result - start : npos`. Caller
//   LHHttp2 URL parsing (manifest "LHHttp2_ParseURL"); TLC has no PDB names for its STLport instantiations, so the
//   template's own name is used. The manifest label "StringSearch_FindPatternInRange" is an autoname.
// Callee: std::search<const char*, const char*, _Eq_traits<char_traits<char> > > 0x00567120 (__fastcall under /Gr: first1
//   in ecx, last1 in edx; first2, last2 and the empty predicate by value on the stack -- retail pushes the `s` argument
//   slot as the predicate's uninitialised dword). Its STLport body sits in the TU (`__declspec(noinline)`), so VC7.1
//   knows it writes no memory and keeps start / finish cached across the call (a bare declaration reloads both).
#define FABLE_RETAIL_STLP_STRING_FIND
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH
#include "stlport/fable_string.h"

template unsigned int std::basic_string<char>::find(const char*, unsigned int) const;
