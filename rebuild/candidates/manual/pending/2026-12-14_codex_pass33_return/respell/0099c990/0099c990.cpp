// Leaf: ?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3
// Descriptive: the unsigned-short specialization follows the STLport declaration and the wide string callers.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#include "fable_string.h"

#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std {
template<>
void basic_string<unsigned short>::reserve(size_type count)
{
    if (count > max_size()) this->_M_throw_length_error();
    size_type n = (max)(count, size()) + 1;
    unsigned short* new_start = this->_M_end_of_storage.allocate(n);
    unsigned short* new_finish = uninitialized_copy(this->_M_start, this->_M_finish, new_start);
    _M_construct_null(new_finish);
    this->_M_deallocate_block();
    this->_M_start = new_start;
    this->_M_finish = new_finish;
    this->_M_end_of_storage._M_data = new_start + n;
}
}
