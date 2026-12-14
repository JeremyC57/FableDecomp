#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#ifdef FABLE_TEST_WITH_STRING_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_DECL_PASS33
#define FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_DECL_PASS33
#endif
#include "fable_string.h"
#include <stdio.h>
#include <string.h>

unsigned long FABLE_FASTCALL GFHexCharStringToInt(const CCharString&);
const char CCharString::NullChar = 0;
static bool check(char* buffer,long length,unsigned long answer)
{
    CCharStringData block;
    memcpy(&block.Data,&buffer,sizeof(buffer));
    memcpy(reinterpret_cast<char*>(&block.Data)+4,&length,sizeof(length));
    CCharStringData* handle=buffer?&block:0;
    const CCharString& value = *reinterpret_cast<const CCharString*>(&handle);
#ifdef FABLE_TEST_WITH_STRING_ACCESSORS
    if (value.GetLength() != (buffer ? length : 0)) return false;
    const char* actual = value.GetAsCharArray();
    if (buffer ? actual!=buffer : (!actual || *actual)) return false;
#endif
    return GFHexCharStringToInt(value)==answer;
}
int main()
{
    if(!check(0,0,0)||!check("",0,0)||!check(" \t \t",4,0))return 1;
    if(!check("0x2A",4,0)||!check(" -F",3,0)||!check(" \nFF",4,0))return 2;
    if(!check("1ffffffff",9,~0UL)||!check(" A3b4zC",7,0xa3b4))return 3;
    const char* digits="0123456789abcdefABCDEF";
    for(int code=0;code<256;++code) {
        char s[]=" \t9.2";
        s[3]=char(code);
        const char* p=code?strchr(digits,code):0;
        unsigned long expected=p?0x902+16*((p-digits)>=16?(p-digits)-6:(p-digits)):9;
        if(!check(s,5,expected)||!check(s,3,9))return 4;
    }
    unsigned long seed=1;
    for(unsigned i=0;i<8192;++i){
        seed=seed*1664525UL+1013904223UL;
        char text[24];
        int n=sprintf(text,(i&1)?"\t%lx":"  %lX",seed);
        if(!check(text,n,seed))return 5;
    }
    puts("0099e750_TEST PASS");return 0;
}
