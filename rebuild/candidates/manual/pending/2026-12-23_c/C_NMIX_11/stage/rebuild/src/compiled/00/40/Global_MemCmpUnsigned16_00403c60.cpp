// std::__char_traits_base<wchar_t, wint_t>::compare(const wchar_t* s1, const wchar_t* s2, size_t n) -- STLport 4.6 char_traits.h: the first pair of 16-bit units that differs decides, unsigned; 0 when the runs are equal or n is 0
// Leaf: ?compare@?$__char_traits_base@GG@std@@SAHPBG0I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00403C60, 75 bytes, __cdecl. No callees. The comparison behind the equality and the order of CWideString.
// Name: char_traits<wchar_t> inherits this static member; wchar_t and wint_t are unsigned short without /Zc:wchar_t.
#define FABLE_RETAIL_STLP_CHAR_TRAITS_COMPARE_INLINE
#include "stlport/fable_string.h"

template int __cdecl std::__char_traits_base<unsigned short, unsigned short>::compare(const unsigned short*, const unsigned short*, size_t);
