#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"
#include <stdio.h>
#include <string.h>

long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
static unsigned int allocations;

// Allocations cross the production CBasicString/retail allocator boundary.
// Preserve written, terminator and padded byte ownership in the 32-bit object.
template<> void CBasicString<char>::SetString(const char* text,unsigned long length)
{
    PData=new char[length+4];
    ++allocations;
    memcpy(PData,text,length);
    memset(PData+length,0,4);
    StringLength=length;
    DataLength=length+4;
}
template<> CBasicString<char>::CBasicString(const char* text)
    : PData(0), StringLength(0), DataLength(0), UseFastExtend(true)
{
    SetString(text,static_cast<unsigned long>(strlen(text)));
}
template<> void CBasicString<char>::ExtendData(unsigned long length)
{
    if (length+4<=DataLength) return;
    char* buffer=new char[length+4];
    ++allocations;
    memcpy(buffer,PData,StringLength+1);
    delete[] PData;
    PData=buffer;
    DataLength=length+4;
}
CCharString::CCharString(const char* text,long length) : PStringData(0)
{
    ++NoStrings;
    SetString(text,length);
}
class StringObserver : public CCharString {
public:
    static long live() { return NoStrings; }
};

// Two historical caller-private names refer to the same native storage routines.
#pragma comment(linker, "/alternatename:??0CBasicStringChar@@QAE@PBD@Z=??0?$CBasicString@D@@QAE@PBD@Z")
#pragma comment(linker, "/alternatename:?g_CCharStringInstanceCount@@3JA=?NoStrings@CCharString@@1JA")
static bool check(const char* value, const char* expected)
{
    CCharString original(value);
    const CCharString shared(original);
    const CCharString result=original.GetAsLowerCase();
    return !strcmp(original.GetAsCharArray(),value) && !strcmp(shared.GetAsCharArray(),value) &&
           !strcmp(result.GetAsCharArray(),expected) && StringObserver::live()==3;
}
int main()
{
    if (!check("","") || !check("AbC09!", "abc09!") || !check("same", "same") ||
        StringObserver::live()!=0) return 1;
    puts("0099ed10_TEST PASS"); return 0;
}
