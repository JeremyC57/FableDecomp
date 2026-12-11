#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#include "fable_string.h"
#ifdef FABLE_TEST_LINK_SUBJECT
float __fastcall GFCharStringToFloat(const CCharString&);
#else
#include "0099e690.cpp"
#endif

bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); return false; }
bool __fastcall GFIsCharStringNumber(const CCharString&) { abort(); return false; }
const char CCharString::NullChar = 0;
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
class TextData : public CBasicString<char> {
public:
    TextData(char* s, unsigned long n) {
        PData = s; StringLength = n; DataLength = n+1; UseFastExtend = false;
    }
};
class Text : public CCharString {
    CCharStringData block;
public:
    Text(char* s, unsigned long n) {
        if (s) { block.Data = TextData(s,n); PStringData = &block; }
    }
};

static bool equalBits(float x, float y) { return memcmp(&x,&y,sizeof(float))==0; }
static bool check(char* s, int n) {
    Text value(s,n);
    long whole=0, decimal=0, scale=1;
    bool neg=false, fraction=false;
    for (int j=0; j<n; ++j) {
        if (s[j]=='-') neg=true;
        else if (s[j]=='.') fraction=true;
        else if (fraction) { decimal=decimal*10+int(s[j])-'0'; scale*=10; }
        else whole=whole*10+int(s[j])-'0';
    }
    double expected=double(whole)+double(decimal)/scale;
    if (neg) expected=-expected;
    float actual=GFCharStringToFloat(value);
    return equalBits(actual,static_cast<float>(expected));
}
int main() {
    const char alphabet[]={'0','3','9','-','.','a',0,static_cast<char>(0xff)};
    char s[6]; int cases=0, patterns=1;
    if (!check(0,0)) return 1;
    for (int n=0;n<=5;++n,patterns*=8) {
        for (int pattern=0;pattern<patterns;++pattern) {
            int k=pattern;
            for (int j=0;j<n;++j) { s[j]=alphabet[k%8]; k/=8; }
            s[n]=0;
            if (!check(s,n)) { printf("failed length %d pattern %d\n",n,pattern); return 2; }
            ++cases;
        }
    }
    printf("%d cases\n0099e690_TEST PASS\n",cases+1);
    return 0;
}
