//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/009b9530 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
