// Leaf: ?GFHexCharStringToInt@@YIKABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00AFA060 and FableWin 02F63FE0. The first non-hex character ends the number.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#include "fable_string.h"

unsigned long FABLE_FASTCALL GFHexCharStringToInt(const CCharString& text)
{
    unsigned long value = 0;
    long i = 0;
    for (; i < text.GetLength(); ++i) {
        char c = text.GetChar(i);
        if (c != ' ' && c != '\t')
            break;
    }
    for (; i < text.GetLength(); ++i) {
        char c = text.GetChar(i);
        unsigned long digit;
        if (c >= '0' && c <= '9')
            digit = (c - '0');
        else if (c >= 'a' && c <= 'f')
            digit = (c - 'a' + 10);
        else if (c >= 'A' && c <= 'F')
            digit = (c - 'A' + 10);
        else
            break;
        value = (value << 4) + digit;
    }
    return value;
}
