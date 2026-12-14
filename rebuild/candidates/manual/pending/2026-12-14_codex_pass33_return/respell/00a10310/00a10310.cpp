// Leaf: ?WordWrap_FindNonWhiteSpaceForward@@YIPBGPBG@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"

const WordWrapCharacter* FABLE_FASTCALL WordWrap_FindNonWhiteSpaceForward(const WordWrapCharacter* text)
{
    while (*text==9 || *text==13 || *text==32 || *text==0x3000)
        ++text;
    if (*text==10)
        ++text;
    return *text ? text : 0;
}
