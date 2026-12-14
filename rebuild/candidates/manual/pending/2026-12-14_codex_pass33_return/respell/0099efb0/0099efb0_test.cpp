#define FABLE_TEST_LINK_SUBJECT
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
#include "stlport/fable_containers.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

#ifndef FABLE_TEST_PASS32_STRING_STORAGE_H
#define FABLE_TEST_PASS32_STRING_STORAGE_H
long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
static unsigned int allocations;

// Allocations cross the production CBasicString/retail allocator boundary.
// Preserve written, terminator and padded byte ownership in the 32-bit object.
template<> inline void CBasicString<char>::SetString(const char* text,unsigned long length)
{
    PData=new char[length+4];
    ++allocations;
    memcpy(PData,text,length);
    memset(PData+length,0,4);
    StringLength=length;
    DataLength=length+4;
}
template<> inline CBasicString<char>::CBasicString(const char* text)
    : PData(0), StringLength(0), DataLength(0), UseFastExtend(true)
{
    SetString(text,static_cast<unsigned long>(strlen(text)));
}
template<> inline void CBasicString<char>::ExtendData(unsigned long length)
{
    if (length+4<=DataLength) return;
    char* buffer=new char[length+4];
    ++allocations;
    memcpy(buffer,PData,StringLength+1);
    delete[] PData;
    PData=buffer;
    DataLength=length+4;
}
inline CCharString::CCharString(const char* text,long length) : PStringData(0)
{
    ++NoStrings;
    SetString(text,length);
}
class StringObserver : public CCharString {
public:
    static long live() { return NoStrings; }
};


// The native lower-level buffer append is supplied to the stock two-object test.
template <>
inline void CBasicString<char>::Append(const char* src,unsigned long addLen)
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

#endif


int main()
{
    for (unsigned i=0; i<4096; ++i) {
        char left[20], right[20];
        sprintf(left, "left%u", i);
        sprintf(right, "right%u", i);
        {
            CCharString empty, x(left), y(right);
            CCharString& from = (i&1) ? y : empty;
            CCharString& to = (i&2) ? x : empty;
            CCharString saved(from);
            const char* expected = saved.GetAsCharArray();
            assert(&(to=from)==&to);
            assert(to.GetAsCharArray()==expected);
            assert(&(to=to)==&to);
            assert(to.GetAsCharArray()==expected);
            if (i&1) assert(!strcmp(to.GetAsCharArray(),right));
            if (i&4) {
                from=x;
                assert(to.GetAsCharArray()==expected || &from==&to);
            }
            assert(StringObserver::live()==4);
        }
        assert(StringObserver::live()==0);
    }
    puts("0099efb0_TEST PASS (4096 cases)");
    return 0;
}
