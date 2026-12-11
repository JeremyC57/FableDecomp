#define FABLE_RETAIL_CCHARSTRING_APPEND_CSTRING_BODY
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

// Stock two-object test supplies the authentic underlying buffer-append member.
template <>
void CBasicString<char>::Append(const char* src,unsigned long addLen)
{

    ExtendData(StringLength + addLen);

    char* dest = PData + StringLength;
    memcpy(dest, src, addLen);
    dest[addLen] = 0;

    unsigned int newLen = StringLength + addLen;
    StringLength = newLen;
    PData[newLen] = 0;

    unsigned int start = StringLength;
    char* padStart = PData;
    start = start + 1;
    unsigned int alignedEnd = (start + 3) & ~3u;
    unsigned int pad = alignedEnd - start;
    padStart = padStart + start;
    memset(padStart, 0, pad);
}


template<> void CBasicString<char>::Append(char character, unsigned long count)
{
    ExtendData(StringLength + count);
    memset(PData + StringLength, character, count);
    StringLength += count;
    PData[StringLength] = 0;
}

#ifdef FABLE_TEST_LINK_SUBJECT
CCharString FABLE_FASTCALL operator+(const CCharString& left, const char* right);
#else
CCharString FABLE_FASTCALL operator+(const CCharString& left, const char* right)
{
    CCharString result(left);
    result += right;
    return result;
}
#endif

int main()
{
    if (StringObserver::live() != 0) return 1;
    {
        CCharString empty;
        const CCharString emptyResult = empty + static_cast<const char*>(0);
        const CCharString fromEmpty = empty + "oak";
        if (emptyResult.GetLength() || strcmp(fromEmpty.GetAsCharArray(), "oak")) return 2;
        CCharString left("vale");
        const CCharString shared(left);
        const CCharString extended = left + "!";
        const CCharString same = left + "";
        const CCharString withOwnText = left + left.GetAsCharArray();
        if (strcmp(extended.GetAsCharArray(), "vale!") || strcmp(same.GetAsCharArray(), "vale")) return 3;
        if (strcmp(shared.GetAsCharArray(), "vale") || strcmp(left.GetAsCharArray(), "vale")) return 4;
        if (strcmp(withOwnText.GetAsCharArray(), "valevale") || StringObserver::live() != 8) return 5;
    }
    if (StringObserver::live() || !allocations) return 6;
    puts("0099f600_TEST PASS");
    return 0;
}
