#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned made,cleared;
const char CCharString::NullChar=0;
template<> inline CBasicString<char>::CBasicString(const char* text) {
    ++made; unsigned n=strlen(text);
    char* copy=(char*)malloc(n+1);memcpy(copy,text,n+1);
    char** p=(char**)this;*p=copy;
    ((unsigned*)this)[1]=n;
}
inline CCharString::CCharString() {PStringData=0;}
inline CCharString::~CCharString() {if(PStringData)UnassignString();}
inline void CCharString::UnassignString() {
    if(!PStringData)abort();
    ++cleared;free(*(char**)PStringData);::operator delete(PStringData);PStringData=0;
}
int main() {
    {CBasicString<char> initial("seed"); free(*(char**)&initial); *(char**)&initial=0;}
    CCharString actual;unsigned previous=0;char longText[1100];memset(longText,'x',1099);longText[1099]=0;
    for(unsigned sample=0;sample<8192;++sample) {
        made=cleared=0;char expected[1110];
        switch(sample%5) {
        case 0: actual.Sprintf("%02u-%s:%d",sample%53,"gate",-int(sample));
                sprintf(expected,"%02u-%s:%d",sample%53,"gate",-int(sample));break;
        case 1: actual.Sprintf("%s","");expected[0]=0;break;
        case 2: actual.Sprintf("%s",longText);memcpy(expected,longText,1025);expected[1025]=0;break;
        case 3: actual.Sprintf("%% %c %x",'A'+sample%26,sample*31);sprintf(expected,"%% %c %x",'A'+sample%26,sample*31);break;
        default: actual.Sprintf("");expected[0]=0;break;
        }
        if(strcmp(actual.GetAsCharArray(),expected)||cleared!=previous||made!=(*expected?1u:0u))return 1;
        previous=*expected?1u:0u;
    }
    puts("0099f1f0_TEST PASS 8192 native variadic string formats, truncation, replacement and empty results");
}
