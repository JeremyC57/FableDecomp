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


int main() {
    for (unsigned trial=0;trial<4096;++trial) {
        wchar_t data[66];
        unsigned length=trial%65;
        for (unsigned j=0;j<65;++j) data[j]=(wchar_t)(0x400+(j+trial)%113);
        data[65]=0;
        const wchar_t* text=data;
        std::basic_string<unsigned short> value(text,length);
        assert(value.size()==length && value.capacity()==length);
        unsigned requested=(trial/65)*2;
        value.reserve(requested);
        assert(value.size()==length && value.capacity()==(length>requested?length:requested));
        assert(!wcsncmp(value.c_str(),text,length) && !value.c_str()[length]);
    }
    puts("0099c990_TEST PASS 4096 cases");
    return 0;
}
