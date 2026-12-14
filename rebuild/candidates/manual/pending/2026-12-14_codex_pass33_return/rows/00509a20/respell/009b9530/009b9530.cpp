// Leaf: ?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CStringParser.h"
void CStringParser::Init(const char* text,void (__fastcall* callback)(const CCharString&),const CCharString& filename,long line)
{
    String=text;
    CursorPos.StringPos=0;
    CursorPos.Line=line;
    BaseLineOffset=line;
    Filename=filename;
    ErrorCallback=callback;
    CursorPos.InQuotes=false;
}
