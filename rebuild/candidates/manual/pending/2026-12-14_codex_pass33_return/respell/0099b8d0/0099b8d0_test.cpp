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

int main()
{
    for (unsigned i=0;i<4096;++i) {
        wchar_t start[34], suffix[34], expected[67];
        unsigned m=(i/8)%33, n=(i/87)%33;
        for (unsigned j=0;j<m;++j) start[j]=(wchar_t)(0x410+(j+i)%19);
        for (unsigned k=0;k<n;++k) suffix[k]=(wchar_t)(0x790+(k+i)%31);
        start[m]=suffix[n]=0;
        TestString value(start), added(suffix), prior(L"");
        // Check the detach observer before exercising private copy-on-write.
        prior.detach();
        if (i&1) prior.share(value);
        wcscpy(expected,start);
        wcscat(expected,suffix);
        const CWideString& result=(value+=static_cast<const CWideString&>(added));
        assert(&result==&value && !wcscmp(value.GetAsCharArray(),expected));
        assert(!wcscmp(prior.GetAsCharArray(),i&1?start:L""));
        assert(!wcscmp(added.GetAsCharArray(),suffix));
        assert(TestString::LiveCount()==3);
    }
    assert(TestString::LiveCount()==0);
    puts("0099b8d0_TEST PASS 4096 cases");
    return 0;
}
