// CConsole::SendMessageToUser(const CCharString&) -- wrap the text in a non-user command line (cursor at its end) and add it to the console's history
// Leaf: ?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EB260, length 94 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 and CBaseClass::~CBaseClass @ 0x0099A2E0 (the command
// line's base, both out of line), CCharString::CCharString(const CCharString&) @ 0x0099EC30,
// CConsole::AddCommandLineToHistory(const CConsoleCommandLine&) @ 0x009EAF80, CCharString::~CCharString @ 0x0099EAE0.
// Vtable 0x0129C400 = CConsoleCommandLine (rtti-vtables.tsv); the line is a 16-byte stack object
// {vptr, CurrentEntry +4, UserEntry +8, CursorPosition +0xc}. Its constructor copies the text, clears
// UserEntry and takes the text's length (the inline GetLength: `p ? p->StringLength : 0`, where the
// null pointer itself serves as the zero); the inlined destructor destroys the string and calls the
// base destructor without re-storing the line's vtable.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#include "engine/CConsole.h"

void CConsole::SendMessageToUser(const CCharString& message)
{
    CConsoleCommandLine line(message);
    AddCommandLineToHistory(line);
}
