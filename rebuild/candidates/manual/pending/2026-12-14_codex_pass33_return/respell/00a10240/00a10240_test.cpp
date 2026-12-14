#define FABLE_TEST_LINK_SUBJECT
#include "00a10240.cpp"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
unsigned g_uOption;
static unsigned char expected[65536];
int main()
{
    // Normal coverage and the option that excludes modern Hangul.
    for (unsigned k=0;k<65536;++k) {
        if (k/256==0x11 || (k>=0x3000 && k<0xd7b0) ||
            k/256==0xf9 || k/256==0xfa || (k>=0xff00 && k<0xffdd)) expected[k]=1;
        if (k/256==0x11 || (k>=0x3130 && k<0x3190) ||
            (k>=0xac00 && k<0xd7a4)) expected[k]=2;
    }
    for (unsigned flags=0;flags<8;++flags) {
        g_uOption=flags;
        for (unsigned c=0;c<65536;++c) {
            bool answer=expected[c]==1 || (expected[c]==2 && !(flags&4));
            if (IsEastAsianChar(Unit(c))!=answer) return 1;
        }
    }
    puts("00a10240_TEST PASS 524288");
    return 0;
}
