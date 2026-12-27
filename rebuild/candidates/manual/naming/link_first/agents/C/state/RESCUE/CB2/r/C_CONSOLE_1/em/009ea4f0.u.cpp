// CConsoleCommandLine::Reset(), CConsole::ResetCommandLineBuffers() and CConsole::RevertToUserEntry() -- three functions of retail's console file
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA4F0, length 26 bytes; then 0x009EA5A0 (53 bytes) and 0x009EA660 (94 bytes), whose rows include this file.
// Names: ?Reset@CConsoleCommandLine@@AAEXXZ, ?ResetCommandLineBuffers@CConsole@@AAEXXZ, ?RevertToUserEntry@CConsole@@AAEXXZ; private in the PDBs.
// Order: lib_console2.cpp 401-405, 1271-1276 and 1280-1295 in FableWin.pdb. Reset() is an ordinary function there; the two others stand behind it in the
//   same file and have it expanded, so the three share one file here.
// Callees: CCharString::operator=(const char*) 0x0099EFE0 with the empty text 0x0122D70E; CCharString::operator=(const CCharString&) 0x0099EFB0, inside the
//   compiler-generated assignment of the command line in 0x009EA660.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?Reset@CConsoleCommandLine@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RESET_DECL
#include "engine/CConsole.h"

void CConsoleCommandLine::Reset()                                  // 0x009EA4F0
{
    CurrentEntry = " ";
    UserEntry = false;
    CursorPosition = 0;
}

void CConsole::ResetCommandLineBuffers()                         // 0x009EA5A0
{
    FrontCommandLine.Reset();
    BackCommandLine.Reset();
    GuessMode = false;
    HistoryMode = false;
}

void CConsole::RevertToUserEntry()                               // 0x009EA660
{
    if (GuessMode) {
        FrontCommandLine = BackCommandLine;
        GuessMode = false;
    }
    else if (HistoryMode) {
        FrontCommandLine = BackCommandLine;
        HistoryMode = false;
    }
    else {
        FrontCommandLine.Reset();
    }
}
