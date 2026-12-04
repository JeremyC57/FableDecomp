// Leaf: ?AllocStringData@CCharString@@IAEPAVCCharStringData@@PBDJ@Z
#define FABLE_RETAIL_CCHARSTRING_PLUS_EQUALS_INLINE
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
// Fidelity: the public string append is a real user of MakeOwnCopyOfData
// and AllocStringData through the original inline definitions.
namespace {
typedef const CCharString& (CCharString::*AppendStringMember)(const CCharString&);
AppendStringMember OriginalAppendMember() { return &CCharString::operator+=; }
}
