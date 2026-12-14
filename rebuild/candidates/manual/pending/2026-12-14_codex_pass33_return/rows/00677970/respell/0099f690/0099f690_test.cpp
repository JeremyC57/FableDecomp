#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
#include <cassert>
#include <cstdio>
#include <cstring>

CCharString __fastcall operator+(const char*, const CCharString&);
long CCharString::NoStrings = 0;
const char CCharString::NullChar = 0;
static unsigned activeBlocks;
struct StringCount : CCharString { static long current() { return NoStrings; } };

template<> inline void CBasicString<char>::SetString(const char* value,unsigned long count) {
    char* copy = new char[count+1];
    memcpy(copy,value,count);
    copy[count] = 0;
    PData = copy;
    StringLength = count;
    DataLength = count+1;
    UseFastExtend = false;
    ++activeBlocks;
}
template<> inline CBasicString<char>::CBasicString(const char* value) {
    SetString(value,(unsigned long)strlen(value));
}
inline void CCharString::UnassignString() {
    if (PStringData) {
        if (--PStringData->NoRefs == 0) {
            delete[] PStringData->Data.PeekData();
            delete PStringData;
            --activeBlocks;
        }
        PStringData=0;
    }
}
inline const CCharString& CCharString::operator+=(const CCharString& other) {
    if (!other.PStringData) return *this;
    const char* first = GetAsCharArray();
    const char* second = other.GetAsCharArray();
    const unsigned length = strlen(first) + strlen(second);
    char* joined = new char[length + 1];
    strcpy(joined,first);
    strcat(joined,second);
    UnassignString();
    PStringData = new CCharStringData(joined);
    delete[] joined;
    return *this;
}
int main() {
    unsigned cases=0;
    for(unsigned a=0;a<=64;++a)
    for(unsigned b=0;b<=48;++b) {
        char left[72], right[58], expected[144];
        for(unsigned i=0;i<a;++i) left[i]=(char)('!'+(i*13+a)%91);
        for(unsigned j=0;j<b;++j) right[j]=(char)('!'+(j*11+b)%91);
        left[a]=right[b]=0;
        strcpy(expected,left); strcat(expected,right);
        {
            CCharString rightValue(right);
            CCharString result=left+rightValue;
            CCharString alias(result);
            assert(!strcmp(result.GetAsCharArray(),expected));
            assert(!strcmp(alias.GetAsCharArray(),expected));
            assert(!strcmp(rightValue.GetAsCharArray(),right));
            CCharString empty(0);
            empty += rightValue;
            assert(!strcmp(empty.GetAsCharArray(),right));
        }
        assert(!activeBlocks && !StringCount::current());
        ++cases;
    }
    printf("0099f690_TEST PASS %u concatenations, shared returns and allocation balances\n",cases);
    return 0;
}
