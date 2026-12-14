#define FABLE_TEST_LINK_SUBJECT
#include "00a10170.cpp"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
unsigned g_uOption;
static unsigned char expected[65536];
int main()
{
    static const unsigned marks[]={
        0x0022, 0x0024, 0x0028, 0x005B, 0x005C, 0x007B, 0x2018, 0x201C,
        0x2035, 0x3008, 0x300A, 0x300C, 0x300E, 0x3010, 0x3014, 0x301D,
        0xFE59, 0xFE5B, 0xFE5D, 0xFF04, 0xFF08, 0xFF3B, 0xFF5B, 0xFFE1,
        0xFFE5, 0xFFE6
    };
    for (unsigned i=0;i<sizeof(marks)/sizeof(*marks);++i) expected[marks[i]]=1;
    for (unsigned flags=0;flags<8;++flags) {
        g_uOption=flags;
        for (unsigned c=0;c<65536;++c) {
            bool answer=(flags&1) && expected[c];
            if (IsNonEndingChar(Unit(c))!=answer) return 1;
        }
    }
    puts("00a10170_TEST PASS 524288");
    return 0;
}
