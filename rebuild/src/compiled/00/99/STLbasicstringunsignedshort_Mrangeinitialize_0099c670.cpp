// std::basic_string<unsigned short>::_M_range_initialize(const unsigned short* f, const unsigned short* l, const forward_iterator_tag&) -- allocate (l-f)+1 wide characters, copy the range and terminate it
// Bounds: int3-after-noreturn row: RELOCATION_MATCH against the 98-byte row read straight from Fable.exe (byte 97 is the 0xCC VC7.1 emits after the final noreturn _M_throw_length_error call; the chunk row and q.py strip it as padding). Land against an N+1 oracle row (GOTCHAS: int3-after-noreturn rows).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099C670, 97 bytes, thiscall `ret 0Ch` (the empty forward-iterator tag is the 3rd
// argument). The function ends in the noreturn length-error call (nothing follows it).
// Callees: malloc @ 0x00BFEA0E (allocator::allocate; the n != 0 test folds away under n > 0), memmove @ 0x00BFEAE6
// (__copy_trivial), basic_string<unsigned short>::_M_throw_length_error() const @ 0x0099C550 (landed BasicStringRaise,
// puts + abort with exceptions off; `mov ecx,esi`, noreturn).
// Label correction: the manifest's "CCharString_AllocStringData" is propagated; the body is the wide sibling of the
// landed CNetString_Retail::RangeInitialize 0x00567D00 (2-byte element: `sar 1`, max_size 0x7FFFFFFE, 16-bit NUL).
// Shape: STLport 4.x verbatim: _M_allocate_block(n + 1) (`n <= max_size() + 1 && n > 0`, else the length error),
// finish = uninitialized_copy(f, l, start) through __copy_trivial (the byte distance l - f is kept for memmove and the
// end pointer), then _M_construct_null(finish).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099c670 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$_M_range_initialize@PBG@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@AAEXPBG0ABUforward_iterator_tag@1@@Z
// Flags: /O2 /Oy /W3
// Descriptive: the unsigned-short specialization follows the STLport declaration and the wide string callers.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32

#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

template void std::basic_string<unsigned short>::_M_range_initialize<const unsigned short*>(const unsigned short*, const unsigned short*, const std::forward_iterator_tag&);
