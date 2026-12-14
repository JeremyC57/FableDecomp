// Leaf: ??0CWideString@@IAE@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_WIDE_LENGTH_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

CWideString::CWideString(const CCharString& text)
{
    ++NoStrings;
    long length = text.GetLength();
    PStringData = AllocStringData(length);
    for (long i = 0; i < length; ++i)
        PStringData->SetChar(i, (wchar_t)(text.GetChar(i) & 255));
}
