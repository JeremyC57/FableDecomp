#define FABLE_TEST_LINK_SUBJECT
#include "00a10350.cpp"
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
        const Unit* expected=last<0 ? 0 : text+last;
        if (FindNonWhiteSpaceBackward(text+5,text+1)!=expected) return 1;
        if (FindNonWhiteSpaceBackward(text,text+1)) return 2;
    }
    puts("00a10350_TEST PASS 33614");
    return 0;
}
