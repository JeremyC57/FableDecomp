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

int main() {
    for (unsigned trial=0;trial<4096;++trial) {
        wchar_t data[66];
        unsigned length=trial%65;
        for (unsigned j=0;j<65;++j) data[j]=(wchar_t)(0x400+(j+trial)%113);
        data[65]=0;
        const wchar_t* text=data;
        CWideStringData* value=new CWideStringData(text,(long)length);
        assert(value->NoRefs==1 && value->GetLength()==(long)length);
        assert(!wcsncmp(value->PeekStringData(),text,length) && !value->PeekStringData()[length]);
        delete value;
    }
    puts("0099cc40_TEST PASS 4096 cases");
    return 0;
}
