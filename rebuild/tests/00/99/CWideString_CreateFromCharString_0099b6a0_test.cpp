#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#endif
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
}
#endif

long CWideString::NoStrings = 0;
const char CCharString::NullChar = 0;
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
inline CWideString::~CWideString() { UnassignString(); --NoStrings; }
#endif
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
inline CWideString::CWideString(const CCharString& input) : PStringData(0)
{
    ++NoStrings;
    long n = input.GetLength();
    PStringData = new CWideStringData(n);
    for (long i = 0; i < n; ++i)
        PStringData->SetChar(i, (unsigned char)input.GetChar(i));
}
#endif

struct Converted : CWideString {
    Converted(const CCharString& source) : CWideString(source) {}
};
int main()
{
    for (unsigned i = 0; i < 4096; ++i) {
        char input[96];
        unsigned length = i % 96;
        for (unsigned j = 0; j < length; ++j) input[j] = (char)(i + j * 31);
        CCharStringData block;
        char* text = input;
        memcpy(&block.Data, &text, sizeof(text));
        memcpy((char*)&block.Data + sizeof(text), &length, sizeof(length));
        CCharStringData* ptr = i % 31 ? &block : 0;
        const CCharString& source = *reinterpret_cast<CCharString*>(&ptr);
        CWideString result = CWideString::CreateFromCharString(source);
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
        Converted check(source);
        assert(check.GetLength()==result.GetLength());
#endif
        if (!ptr) length = 0;
        assert(result.GetLength() == (long)length);
        for (long j = 0; j < length; ++j)
            assert(result.GetAsCharArray()[j] == (unsigned char)input[j]);
        assert(result.GetAsCharArray()[length] == 0);
    }
    puts("0099b6a0_TEST PASS 4096 cases");
    return 0;
}
