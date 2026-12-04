// Leaf: ?ToWideString@CDefString@@QBE?AVCWideString@@XZ
// Ego_r display_engine.obj records the 50-byte ToWideString member. Its implicit conversion and GetString both have 25-byte out-of-line copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CDefString.h"

CWideString CDefString::ToWideString() const
{
    CCharString text = this->operator CCharString();
    return text.ToWideString();
}
