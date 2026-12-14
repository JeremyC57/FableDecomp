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
