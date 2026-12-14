#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <wchar.h>
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32


#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>


#ifdef FABLE_TEST_WITH_LENGTH_GROUP
const char CCharString::NullChar = 0;
#endif
long CWideString::NoStrings = 0;
#ifndef FABLE_TEST_WITH_WIDE_CTOR
inline CWideString::CWideString(const wchar_t* text) : PStringData(0)
{
    ++NoStrings;
    SetString(text);
}
#endif
#ifndef FABLE_TEST_WITH_RANGE_OWNER
namespace std {
template void basic_string<wchar_t>::_M_range_initialize<const wchar_t*>(
    const wchar_t*,const wchar_t*,const forward_iterator_tag&);
}

#endif
class TestString : public CWideString {
public:
    explicit TestString(const wchar_t* value) : CWideString(value) {}
    static long LiveCount() { return NoStrings; }
    const CWideStringData* Block() const { return PStringData; }
};
static unsigned failures, checks;
static void check(bool ok) { ++checks; if (!ok) ++failures; }
static unsigned rng(unsigned& seed) { seed=seed*1664525u+1013904223u; return seed; }
static void replace_reference(const wchar_t* text, const wchar_t* needle,
                              const wchar_t* replacement, wchar_t* output) {
    const size_t n=wcslen(needle), r=wcslen(replacement);
    while (*text) {
        if (!wcsncmp(text, needle, n)) {
            for (size_t i=0;i<r;++i) *output++=replacement[i];
            text+=n;
        } else *output++=*text++;
    }
    *output=0;
}
int main() {
    unsigned seed=41;
    for (unsigned i=0;i<4096;++i) {
        wchar_t original[25], search[7], replacement[8], expected[601];
        unsigned len=(rng(seed)>>8)%25, n=1+(rng(seed)>>8)%5, r=(rng(seed)>>8)%7;
        for (unsigned j=0;j<len;++j) original[j]=(wchar_t)(0x410+((rng(seed)>>8)%4));
        for (unsigned j=0;j<n;++j) search[j]=(wchar_t)(0x410+((rng(seed)>>8)%4));
        for (unsigned j=0;j<r;++j) replacement[j]=(wchar_t)(0x410+((rng(seed)>>8)%4));
        original[len]=0;search[n]=0;replacement[r]=0;
        {
            TestString result(original), what(search), with(replacement), shared(L"");
            static_cast<CWideString&>(shared)=result;
            const CWideString* pattern=&what;
            const CWideString* subst=&with;
            if (i%6==1) subst=&result;
            if (i%6==2 && len) pattern=&result;
            if (i%6==3 && len) { pattern=&result; subst=&result; }
            if (i%6==4) subst=&shared;
            if (i%6==5) subst=&what;
            replace_reference(original, pattern->GetAsCharArray(), subst->GetAsCharArray(), expected);
            check(TestString::LiveCount()==4);
            result.Replace(*pattern,*subst);
            check(!wcscmp(result.GetAsCharArray(),expected));
            check(!wcscmp(shared.GetAsCharArray(),original));
            check(!wcscmp(with.GetAsCharArray(),replacement));
            check(!wcscmp(what.GetAsCharArray(),search));
            if (shared.Block()) check(shared.Block()->NoRefs==(result.Block()==shared.Block()?2:1));
            if (result.Block()) check(result.Block()->NoRefs==(result.Block()==shared.Block() || result.Block()==what.Block() || result.Block()==with.Block()?2:1));
            check(TestString::LiveCount()==4);
        }
        check(TestString::LiveCount()==0);
    }
    printf("0099c1e0_TEST %s 4096 cases, %u checks, %u failures\n", failures?"FAIL":"PASS", checks, failures);
    return failures!=0;
}
