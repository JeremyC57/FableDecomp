#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#include "fable_string.h"
#ifdef FABLE_TEST_LINK_SUBJECT
float __fastcall GFCharStringToFloat(const CCharString&);
#else
#include "00403a10.cpp"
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

int main() {
    char storage[33];
    for (int i=0;i<33;++i) storage[i]=static_cast<char>(i);
    for (int n=0;n<33;++n) {
        Text present(storage,n), missing(0,0);
        long (CCharString::*length)() const=&CCharString::GetLength;
        const char* (CCharString::*chars)() const=&CCharString::GetAsCharArray;
        if ((present.*length)()!=n || (present.*chars)()!=storage) return 1;
        if ((missing.*length)()!=0 || *(missing.*chars)()!=0) return 2;
    }
    puts("00403a10_TEST PASS");
    return 0;
}
