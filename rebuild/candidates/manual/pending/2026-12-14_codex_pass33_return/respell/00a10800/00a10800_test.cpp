#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
#include <string.h>
unsigned g_uCP=1252, g_uOption=0;
int FABLE_FASTCALL WordWrap_TokenizeA(const char*,char**);
#ifndef FABLE_TEST_WITH_BREAK
inline bool FABLE_FASTCALL WordWrap_CanBreakLineAt(const Unit* s,const Unit* start)
{
    return s!=start && (*s==9 || *s==13 || *s==32);
}
#endif
int main()
{
#ifndef FABLE_TEST_WITH_BREAK
    const Unit adjacent[]={'x',32,0};
    if (!WordWrap_CanBreakLineAt(adjacent+1,adjacent)) return 6;
#endif
    const char alphabet[]="Aa7_ \t\r";
    if (WordWrap_TokenizeA(0,0)) return 1;
    for (unsigned seed=0;seed<8192;++seed) {
        char input[16]={0};
        char* output[17]={0};
        unsigned state=seed+93, end[17]={0};
        int length=seed%15, count=0;
        for (int i=0;i<length;++i) {
            state=1664525*state+1013904223;
            unsigned code=(state>>16)%7;
            input[i]=alphabet[code];
            if (i && code>=4) end[++count]=i;
        }
        if (length) end[++count]=length;
        if (WordWrap_TokenizeA(input,0)!=count) return 2;
        if (WordWrap_TokenizeA(input,output) || output[count]) return 3;
        for (int j=0;j<count;++j) {
            unsigned size=end[j+1]-end[j];
            if (!output[j] || strlen(output[j])!=size || memcmp(input+end[j],output[j],size)) return 4;
            operator delete(output[j]);
        }
    }
    g_uCP=0xffffffff;
    if (WordWrap_TokenizeA("invalid page",0)) return 5;
    puts("00a10800_TEST PASS 8194");
    return 0;
}
