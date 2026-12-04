// Leaf: ??YCCharString@@QAEABV0@ABV0@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_PLUS_EQUALS_INLINE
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

// Fidelity: scaffolding to emit the shared inline member in its physical owner
// translation unit, as used for GetHandValue in 007DA230.
namespace {
typedef const CCharString& (CCharString::*StringAppend)(const CCharString&);
StringAppend OriginalAppendMember() { return &CCharString::operator+=; }
}
