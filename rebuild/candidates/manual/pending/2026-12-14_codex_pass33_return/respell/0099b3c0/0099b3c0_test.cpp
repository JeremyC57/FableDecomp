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
};

int main() {
    for (unsigned trial=0;trial<4096;++trial) {
        wchar_t data[66];
        unsigned length=trial%65;
        for (unsigned j=0;j<65;++j) data[j]=(wchar_t)(0x400+(j+trial)%113);
        data[65]=0;
        const wchar_t* text=data;
        Access source;
        bool terminated=(trial&1)!=0;
        if (terminated) data[length]=0;
        CWideStringData* value=source.allocate(text,terminated?-1:(long)length);
        assert(value->NoRefs==1 && value->GetLength()==(long)length);
        assert(!wcsncmp(value->PeekStringData(),text,length) && !value->PeekStringData()[length]);
        delete value;
    }
    puts("0099b3c0_TEST PASS 4096 cases");
    return 0;
}
