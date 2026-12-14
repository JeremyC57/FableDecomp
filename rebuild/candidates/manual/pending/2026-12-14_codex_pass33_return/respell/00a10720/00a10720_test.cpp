#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stdio.h>
#include <stdlib.h>
typedef WordWrapCharacter Unit;
unsigned g_uOption;
int FABLE_FASTCALL WordWrap_TokenizeW(const Unit*,Unit**);
int main()
{
    if (WordWrap_TokenizeW(0,0)) return 1;
    const Unit alphabet[]={'x',9,13,32,0x3000,0x4e00,0xac00,0x3010,0xff0c,40,41};
    for (unsigned trial=0;trial<8192;++trial) {
        g_uOption=trial%8;
        Unit text[14]={0};
        Unit* output[15]={0};
        bool east[14]={false};
        int n=trial%13, count=0, ends[14]={0};
        unsigned state=trial+31;
        for (int i=0;i<n;++i) {
            state=state*1664525+1013904223;
            unsigned code=(state>>12)%11;
            text[i]=alphabet[code];
            east[i]=code>=4 && code<=8 && (code!=6 || !(g_uOption&4));
            if (i==0) continue;
            if ((g_uOption&1) && (code==8 || code==10 || text[i-1]==0x3010 || text[i-1]==40)) continue;
            if (east[i-1] || east[i] || (code>=1 && code<=3)) ends[++count]=i;
        }
        if (n) ends[++count]=n;
        if (WordWrap_TokenizeW(text,0)!=count) return 2;
        if (WordWrap_TokenizeW(text,output) || output[count]) return 3;
        for (int j=0;j<count;++j) {
            if (!output[j] || output[j][ends[j+1]-ends[j]]) return 4;
            for (int k=ends[j];k<ends[j+1];++k)
                if (output[j][k-ends[j]]!=text[k]) return 5;
            delete[] output[j];
        }
    }
    puts("00a10720_TEST PASS 8193");
    return 0;
}
