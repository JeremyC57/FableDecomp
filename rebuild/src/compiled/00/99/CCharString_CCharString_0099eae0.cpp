// Leaf: ??1CCharString@@QAE@XZ
// Flags: /Ob0
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
inline CCharString::~CCharString()
{
    UnassignString();
    --NoStrings;
}
namespace {
void DestroyString(CCharString& value) { value.~CCharString(); }
}
