// Leaf: ??0CCharString@@QAE@PBDJ@Z
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

CCharString::CCharString(
    const char* text,
    long length)
    : PStringData(0)
{
    ++NoStrings;

    if (PStringData != 0)
        UnassignString();

    if (text != 0 && text[0] != '\0')
        PStringData = AllocStringData(text, length);
}
