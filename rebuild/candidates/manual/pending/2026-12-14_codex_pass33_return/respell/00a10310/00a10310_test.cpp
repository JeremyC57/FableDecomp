#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
int main()
{
    Unit alphabet[]={9,13,32,0x3000,10,65,0x4e00};
    Unit text[8]={0};
    for (int trial=0;trial<16807;++trial) {
        int n=trial, first=-1, last=-1;
        for (int i=1;i<=5;++i) {
            int code=n%7;
            n/=7;
            text[i]=alphabet[code];
            if (first<0 && code>=4) first=i;
            if (code>4) last=i;
        }
        if (first>0 && text[first]==10) ++first;
        if (first==6) first=-1;
        const Unit* expected=first<0 ? 0 : text+first;
        if (WordWrap_FindNonWhiteSpaceForward(text+1)!=expected) return 1;
        if (WordWrap_FindNonWhiteSpaceForward(text+6)) return 2;
    }
    puts("00a10310_TEST PASS 33614");
    return 0;
}
