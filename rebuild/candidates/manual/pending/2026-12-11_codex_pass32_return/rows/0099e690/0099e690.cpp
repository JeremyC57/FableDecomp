// Leaf: ?GFCharStringToFloat@@YIMABVCCharString@@@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "fable_assert.h"

bool __fastcall GFIsCharStringNumber(const CCharString&);

float __fastcall GFCharStringToFloat(const CCharString& cstr)
{
    FABLE_RETAIL_ASSERT(GFIsCharStringNumber(cstr));
    float top = 0.0f;
    float bottom = 0.0f;
    float bottom_divide = 1.0f;
    bool doing_top = true;
    bool is_negative = false;
    float val = 0.0f;
    unsigned long c1 = 0;
    char ch = cstr.GetChar(c1);
    for (; c1 < static_cast<unsigned long>(cstr.GetLength()); ch = cstr.GetChar(++c1)) {
        if (ch == '-')
            is_negative = true;
        else if (ch == '.')
            doing_top = false;
        else if (doing_top == true) {
            top *= 10.0f;
            top += ch - '0';
        } else {
            bottom *= 10.0;
            bottom += ch - '0';
            bottom_divide *= 10.0;
        }
    }
    val = top + bottom / bottom_divide;
    if (is_negative)
        val = -val;
    return val;
}
