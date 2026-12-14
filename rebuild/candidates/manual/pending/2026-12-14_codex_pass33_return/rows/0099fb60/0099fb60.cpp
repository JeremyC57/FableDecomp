// Flags: /O2 /Oy /W3
// Leaf: ?GFIntVectorToCharString@@YI?AVCCharString@@ABV?$vector@JV?$allocator@J@std@@@std@@@Z
#define FABLE_RETAIL_CCHARSTRING_LIST_ASSIGN_PASS32
#define FABLE_RETAIL_CCHARSTRING_PLUS_EQUALS_INLINE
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
#include "stlport/fable_containers.h"
CCharString FABLE_FASTCALL GFIntToCharString(long);

CCharString FABLE_FASTCALL GFIntVectorToCharString(const std::vector<long>& vals)
{
    CCharString str;
    if(!vals.empty()) {
        if(vals.size()==1)
            str=GFIntToCharString(vals[0]);
        else {
            for(long remaining_size=vals.size();remaining_size>2;--remaining_size) {
                long index=vals.size()-remaining_size;
                str+=GFIntToCharString(vals[index]);
                str+=", ";
            }
            str+=GFIntToCharString(vals[vals.size()-2]);
            str+=" and ";
            str+=GFIntToCharString(vals[vals.size()-1]);
        }
    }
    return str;
}
