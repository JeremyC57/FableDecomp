// std::operator+(const basic_string& s, const basic_string& y) -- STLport string concatenation: reserve size()+size(), append both, return the result by value
// Leaf: ??$?HDV?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569690, 202 bytes, `__cdecl` returning the string through the hidden
//   pointer (`ret`). The catalog label "CTCElectrocutedEffect_InitFromStringRange" is propagated/descriptive.
// Callees: malloc @ 0x00BFEA0E, basic_string<char>::append<char*>(char*, char*, const forward_iterator_tag&)
//   @ 0x00567400 (x2, landed), basic_string<char>::_M_range_initialize<char*>(char*, char*, const
//   forward_iterator_tag&) @ 0x00567D00 (landed; the copy constructor of the return value), free @ 0x00BFEA14
//   (~__result), puts @ 0x00BFEAF2 / abort @ 0x00BFEAEC (the length error, inlined here).
// Layout: STLport basic_string<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x verbatim: `_Str __result(_Reserve_t(), s.size() + y.size()); __result.append(s);
//   __result.append(y); return __result;`. The _Reserve_t ctor is `_String_base(a, n + 1)` +
//   `_M_terminate_string()` (_M_allocate_block's `n <= max_size()+1 && n > 0` test -> the inlined
//   `puts("basic_string"); abort();` of _M_throw_length_error, abort noreturn as in <stdlib.h>: the cold
//   block ends `jmp abort`). VC7.1 has no NRVO: the return copies __result through the out-of-line range
//   initialise and frees it. The tag temporaries share the dead `s` argument slot.
// Instance: the STLport 4.6 templates as written (`basic_string<_CharT,_Traits,_Alloc>` over `_String_base<_Tp,_Alloc>`,
//   `char_traits` a class, `append` / `_M_range_initialize` member templates, operator+ a function template): both
//   appends forward `(__s._M_start, __s._M_finish)`, i.e. `char*`, so they bind `??$append@PAD@...` 0x00567400 (not the
//   `<const char*>` instance 0x00567D60), and the return copy binds `??$_M_range_initialize@PAD@...` 0x00567D00.
// Source: the shared stlport/fable_string.h and its bodies (link-first, C_LHNET_2); the row-local string model is gone. The visible
//   bodies of append and _M_range_initialize, which stay calls, keep __result unaliased, so the terminator store goes first, the end-of-storage store sinks to the first call and __result._M_start
//   stays in edi across the copy.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

namespace std {

template <class _CharT, class _Traits, class _Alloc>
basic_string<_CharT, _Traits, _Alloc> operator+(const basic_string<_CharT, _Traits, _Alloc>& __s,
                                                const basic_string<_CharT, _Traits, _Alloc>& __y)
{
    typedef basic_string<_CharT, _Traits, _Alloc> _Str;
    typedef typename _Str::_Reserve_t _Reserve_t;
    _Str __result(_Reserve_t(), __s.size() + __y.size());
    __result.append(__s);
    __result.append(__y);
    return __result;
}

template basic_string<char> operator+(const basic_string<char>&, const basic_string<char>&);

}
