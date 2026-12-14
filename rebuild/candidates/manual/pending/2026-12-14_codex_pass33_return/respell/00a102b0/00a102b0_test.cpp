#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
unsigned g_uOption;
bool FABLE_FASTCALL WordWrap_CanBreakLineAt(const Unit*,const Unit*);
static bool east(Unit c)
{
    return c==0x4e00 || c==0x3010 || c==0xff0c || (c==0xac00 && !(g_uOption&4));
}
int main()
{
    Unit alphabet[]={0,9,13,32,10,40,41,65,0x4e00,0x3010,0xff0c,0xac00};
    for (g_uOption=0;g_uOption<8;++g_uOption)
        for (int i=0;i<12;++i)
            for (int j=0;j<12;++j) {
                Unit pair[2]={alphabet[i],alphabet[j]};
                Unit c=pair[1], prev=pair[0];
                bool space=c==9 || c==13 || c==32;
                bool prohibited=(g_uOption&1) && (c==41 || c==0xff0c || prev==40 || prev==0x3010);
                bool expect=!prohibited && (space || east(c) || east(prev));
                if (WordWrap_CanBreakLineAt(pair,pair)) return 1;
                if (WordWrap_CanBreakLineAt(pair+1,pair)!=expect) return 2;
                if (WordWrap_CanBreakLineAt(pair+1,0)!=expect) return 3;
            }
    puts("00a102b0_TEST PASS 3456");
    return 0;
}
