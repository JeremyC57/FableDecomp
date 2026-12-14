// Leaf: ?SetLength@CWideString@@QAEXJ@Z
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

void CWideString::SetLength(long length)
{
    if (length == 0)
        SetString(0);
    else if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Resize(length);
    } else {
        PStringData = AllocStringData(length);
    }
}
