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
template<class C,class T,class A>
void basic_string<C,T,A>::resize(size_type n, C c)
{
    if (n > size()) reserve(n);
    while (size() < n) *this->_M_finish++ = c;
    this->_M_finish = begin() + n;
    _M_construct_null(end());
}
template void basic_string<unsigned short>::resize(size_type, unsigned short);
}
#endif

long CWideString::NoStrings = 0;
const char CCharString::NullChar = 0;
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
inline CWideString::~CWideString() { UnassignString(); --NoStrings; }
#endif
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
inline CWideString::CWideString() : PStringData(0) { ++NoStrings; }
#endif
#ifndef FABLE_TEST_WITH_LENGTH_GROUP
inline CWideStringData* CWideString::AllocStringData(const wchar_t* text, long n)
{
    assert(n >= 0);
    CWideStringData* copy = new CWideStringData(n);
    for (long i=0; i<n; ++i) copy->SetChar(i,text[i]);
    return copy;
}
inline void CWideString::MakeOwnCopyOfData()
{
    if (PStringData && PStringData->NoRefs > 1) {
        CWideStringData* original = PStringData;
        long n = original->GetLength();
        PStringData = new CWideStringData(n);
        for (long i=0; i<n; ++i)
            PStringData->SetChar(i,original->PeekStringData()[i]);
        --original->NoRefs;
    }
}
#endif
struct Access : CWideString {
    CWideStringData* block() { return PStringData; }
    void checkFixture() {
        PStringData = AllocStringData(L"abc",3);
        MakeOwnCopyOfData();
        assert(GetLength()==3 && GetAsCharArray()[1]==L'b');
    }
    void share(Access& other) { PStringData = other.block(); ++PStringData->NoRefs; }
};
int main()
{
    Access probe;
    probe.checkFixture();
    Text fill(3u, L' ');
    assert(fill.size()==3 && fill[2]==L' ');
    for (unsigned i=0; i<4096; ++i) {
        Access original, value;
        long before = 1 + i % 41, after = i / 41 % 67;
        value.SetLength(0);
        assert(!value.block());
        original.SetLength(before);
        for (long j = 0; j < before; ++j) {
            assert(original.GetAsCharArray()[j] == L' ');
            original.block()->SetChar(j, (wchar_t)(i + j + 1));
        }
        value.share(original);
        assert(original.block()->NoRefs == 2);
        value.SetLength(after);
        assert(original.block()->NoRefs==1 && original.GetLength()==before);
        assert(value.GetLength()==after && value.block()!=original.block());
        if (after) assert(value.block()->NoRefs==1);
        else assert(!value.block());
        for (long j = 0; j < before; ++j)
            assert(original.GetAsCharArray()[j] == i + j + 1);
        for (long j = 0; j < after; ++j)
            assert(value.GetAsCharArray()[j] == (j < before ? i + j + 1 : 0));
        assert(!value.GetAsCharArray()[after]);
        original.SetLength(after);
        assert(original.GetLength()==after);
        for (long j = 0; j < after; ++j)
            assert(original.GetAsCharArray()[j] == value.GetAsCharArray()[j]);
    }
    puts("0099bc50_TEST PASS 4096 cases");
    return 0;
}
