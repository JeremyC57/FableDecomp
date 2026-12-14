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
