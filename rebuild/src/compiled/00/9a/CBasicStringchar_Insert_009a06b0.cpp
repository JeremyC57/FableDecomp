// Leaf: ?Insert@?$CBasicString@D@@QAEXKPAD@Z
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
#include <string.h>
template<> void CBasicString<char>::Insert(unsigned long position, char* text)
{
    unsigned long oldLength=StringLength;
    if (position==oldLength) {
        unsigned long n=0;
        while(text[n]) ++n;
        Append(text,n);
        return;
    }
    unsigned long length=0;
    while(text[length]) ++length;
    ExtendData(length+oldLength);
    unsigned long newLength=StringLength+length;
    StringLength=newLength;
    PData[newLength]=0;
    unsigned long used=StringLength+1;
    unsigned long end=(used+3)&~3UL;
    memset(PData+used,0,end-used);
    memmove(PData+length+position, PData+position, oldLength-position);
    memcpy(PData+position,text,length);
}
