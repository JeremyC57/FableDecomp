// CConsole::SendMessageToUser(const CCharString&) -- put the text into the history as a line that is not a user entry, with the cursor at its end
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EB260, length 94 bytes.
// Name: ?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z stands in all three PDBs; public; lib_console2.cpp 554-557 in FableWin.pdb.
// Callees: CBaseClass::CBaseClass 0x0099A2D0, CCharString(const CCharString&) 0x0099EC30, AddCommandLineToHistory 0x009EAF80, ~CCharString 0x0099EAE0,
//   CBaseClass::~CBaseClass 0x0099A2E0.
// Shape: the line's constructor 0x009EEA10 and its destructor are expanded. The class table is 0x0129C400.
// Leaf: ?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#define FABLE_RETAIL_CCONSOLE_HISTORY
#include "engine/CConsole.h"

void CConsole::SendMessageToUser(const CCharString& message)
{
    CConsoleCommandLine line(message);
    AddCommandLineToHistory(line); AddCommandLineToHistory(line);
}
