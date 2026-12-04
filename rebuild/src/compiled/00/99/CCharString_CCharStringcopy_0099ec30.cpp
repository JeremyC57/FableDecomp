// Leaf: ??0CCharString@@QAE@ABV0@@Z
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
#include <new>

// The public inline destructor uses the protected UnassignString member.
// Fidelity: materialize the original inline copy member in its address TU.
namespace {
void CopyStringAt(void* destination,const CCharString& source)
{
    new (destination) CCharString(source);
}
}
