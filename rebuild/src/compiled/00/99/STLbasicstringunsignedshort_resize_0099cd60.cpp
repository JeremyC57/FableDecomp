// std::basic_string<unsigned short>::resize(size_type n, unsigned short c) -- STLport wide-string resize: truncate through erase (moving the terminator down) or append n - size() copies of c
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099CD60, length 95 bytes (96 with int3 padding).
// Callees: basic_string<unsigned short>::append(size_type n, unsigned short c) @ 0x0099CB00 (thiscall, `ret 8`),
// memmove @ 0x00BFEAE6 (cdecl, `add esp,0xc`).
// Label correction: the manifest's "CHistogram<long>::SetSize" is propagated. The element is 2 bytes (`sar 1`,
// `add eax,eax`), the erase moves (finish - last) + 1 elements -- the STLport string erase whose move "includes
// the terminating _CharT()" -- and the grow path 0x0099CB00 checks max_size 0x7FFFFFFE, reserves through
// 0x0099C990 and stores the 16-bit terminator (`mov word ptr [eax+ecx],0`): this is the STLport 4.x
// basic_string<unsigned short> (Fable's wide string) with _String_base { _M_start, _M_finish,
// _M_end_of_storage }; the caller 0x0099BCAF resizes a string to a count with c = 0.
// Shape: STLport `resize` (`n <= size()` -> erase(begin() + n, end()), else append(n - size(), c)) with the
// inline erase (`first != last` guard; char_traits move = `n == 0 ? s1 : memmove(s1, s2, n * 2)`, giving the
// `inc ; je` count test; new finish = finish - (last - first); the destroy of trivial elements vanishes).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The move includes the terminating _CharT().
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099cd60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?resize@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXIG@Z
// Flags: /O2 /Oy /W3
// Descriptive: STLport wide specialization with class char_traits and allocator.
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_WIDE_LENGTH_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

namespace std {
template<class C,class T,class A>
void basic_string<C,T,A>::resize(size_type count, C value)
{
    if (count <= size())
        erase(begin() + count, end());
    else
        append(count - size(), value);
}
template void basic_string<unsigned short>::resize(size_type, unsigned short);
}
