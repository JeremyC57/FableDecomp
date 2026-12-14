// Leaf: ?CreateFromCharString@CWideString@@SI?AV1@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

CWideString FABLE_FASTCALL CWideString::CreateFromCharString(const CCharString& text)
{
    return CWideString(text);
}
