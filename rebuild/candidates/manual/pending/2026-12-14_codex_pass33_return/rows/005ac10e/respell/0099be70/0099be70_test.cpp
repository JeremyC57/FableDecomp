#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <wchar.h>
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32


#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_WIDE_DESTROY_PASS33
#include "fable_string.h"
#include <assert.h>
#include "stlport/fable_string_bodies.h"
#include <wchar.h>


long CWideString::NoStrings = 0;
#ifndef FABLE_TEST_WITH_WIDE_CTOR
inline CWideString::CWideString(const wchar_t* text) : PStringData(0)
{
    ++NoStrings;
    SetString(text);
}
#endif
namespace std {
template void basic_string<wchar_t>::_M_range_initialize<const wchar_t*>(
    const wchar_t*,const wchar_t*,const forward_iterator_tag&);
}

class TestString : public CWideString {
public:
    explicit TestString(const wchar_t* value) : CWideString(value) {}
    void share(TestString& src) { SetString(src); }
    void detach() { MakeOwnCopyOfData(); }
    static long LiveCount() { return NoStrings; }
    const CWideStringData* Block() const { return PStringData; }
};

CWideString FABLE_FASTCALL operator+(const CWideString&,const CWideString&);
int main()
{
    for (unsigned i=0;i<8192;++i) {
        wchar_t left[34],right[34],concatenated[67];
        unsigned l=(i/3)%33,r=(i/41)%33;
        for (unsigned j=0;j<l;++j)left[j]=(wchar_t)(0x410+(i+j)%33);
        for (unsigned j=0;j<r;++j)right[j]=(wchar_t)(0x490+(i+j)%17);
        left[l]=right[r]=0;
        {
            TestString a(left),b(right);
            const bool self=(i&15)==0;
            wcscpy(concatenated,left);wcscat(concatenated,self?left:right);
            const CWideString sum=operator+(a,self?a:b);
            assert(wcscmp(sum.GetAsCharArray(),concatenated)==0);
            assert(wcscmp(a.GetAsCharArray(),left)==0 && wcscmp(b.GetAsCharArray(),right)==0);
            assert(TestString::LiveCount()==3);
        }
        assert(TestString::LiveCount()==0);
    }
    puts("0099be70_TEST PASS 8192 wide string concatenations");
}
