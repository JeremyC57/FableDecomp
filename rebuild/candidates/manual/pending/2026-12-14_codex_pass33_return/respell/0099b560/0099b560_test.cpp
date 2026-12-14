#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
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
template void std::basic_string<unsigned short>::_M_range_initialize<const unsigned short*>(const unsigned short*,const unsigned short*,const std::forward_iterator_tag&);

long CWideString::NoStrings=0;
inline CWideString::CWideString() : PStringData(0) { ++NoStrings; }
inline CWideString::~CWideString() { UnassignString(); --NoStrings; }
struct Access : CWideString {
    CWideStringData* allocate(const wchar_t* text,long n) { return AllocStringData(text,n); }

    void detach() { MakeOwnCopyOfData(); }
    void share(Access& other) { SetString(other); }
    void init(const wchar_t* text) { PStringData=allocate(text,-1); }
    CWideStringData* block() const { return PStringData; }
};

int main() {
    for (unsigned trial=0;trial<4096;++trial) {
        wchar_t data[66];
        unsigned length=trial%65;
        for (unsigned j=0;j<65;++j) data[j]=(wchar_t)(0x400+(j+trial)%113);
        data[65]=0;
        const wchar_t* text=data;
        Access original, other;
        original.detach();
        assert(!original.block());
        data[length]=0;
        original.init(text);
        CWideStringData* first=original.block();
        original.detach();
        assert(first==original.block() && first->NoRefs==1);
        other.share(original);
        assert(other.block()==first && first->NoRefs==2);
        other.detach();
        assert(other.block()!=first && first->NoRefs==1 && other.block()->NoRefs==1);
        assert(!wcscmp(first->PeekStringData(),text) && !wcscmp(other.block()->PeekStringData(),text));
    }
    puts("0099b560_TEST PASS 4096 cases");
    return 0;
}
