// Leaf: ?SetString@?$CBasicString@D@@IAEXPBDK@Z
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
void* __cdecl operator new[](unsigned int);
template<> void CBasicString<char>::SetString(const char* text,unsigned long count)
{
    if(PData) {
        delete[] PData;
        PData=0;
    }
    unsigned long size=(count+4)&~3UL;
    char* allocated=static_cast<char*>(::operator new[](size));
    PData=allocated;
    DataLength=size;
    StringLength=count;
    allocated[count]=0;
    unsigned long start=StringLength+1;
    unsigned long end=(start+3)&~3UL;
    memset(PData+start,0,end-start);
    memcpy(PData,text,count);
}
