#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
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

typedef std::basic_string<unsigned short> Text;
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
#include "stlport/fable_string_bodies.h"
namespace std {
template<class C,class T,class A>
basic_string<C,T,A>::basic_string(size_type count, C value, const A& a)
    : _Base(a, count + 1)
{
    while (count--) *this->_M_finish++ = value;
    _M_construct_null(this->_M_finish);
}
template<class I,class N,class T>
I FABLE_FASTCALL uninitialized_fill_n(I first, N n, const T& value)
{
    while (n--) *first++ = value;
    return first;
}
template unsigned short* FABLE_FASTCALL uninitialized_fill_n(unsigned short*, unsigned, const unsigned short&);
template void basic_string<unsigned short>::reserve(size_type);
}
#endif
int main()
{
    for (unsigned i=0; i<4096; ++i) {
        unsigned before=i%64, after=i/64;
        wchar_t first=(wchar_t)(i+1), next=(wchar_t)(i*33);
        Text t(before, first);
        assert(&t.append(after,next)==&t);
        after += before;
        assert(t.size()==after && t.capacity()>=after && !*t.end());
        for (unsigned j=0; j<after; ++j)
            assert(t[j]==(j<before ? first : next));
    }
    puts("0099cb00_TEST PASS 4096 cases");
    return 0;
}
