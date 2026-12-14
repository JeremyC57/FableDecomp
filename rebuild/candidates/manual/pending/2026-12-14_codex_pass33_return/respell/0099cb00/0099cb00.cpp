// Leaf: ?append@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@IG@Z
// Flags: /O2 /Oy /W3
// Descriptive: STLport wide specialization with class char_traits and allocator.
#define FABLE_RETAIL_WIDE_APPEND_LENGTH_ERROR_PASS33
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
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
basic_string<C,T,A>& basic_string<C,T,A>::append(size_type count, C value)
{
    if (count > max_size() || size() > max_size() - count)
        this->_M_throw_length_error();
    if (size() + count > capacity())
        reserve(size() + (max)(size(), count));
    if (count > 0) {
        uninitialized_fill_n(this->_M_finish + 1, count - 1, value);
        _M_construct_null(this->_M_finish + count);
        T::assign(*end(), value);
        this->_M_finish += count;
    }
    return *this;
}

template basic_string<unsigned short>& basic_string<unsigned short>::append(size_type, unsigned short);
}
