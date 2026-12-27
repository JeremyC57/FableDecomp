// CConsole::RevertToUserEntry() -- leaving a guess or the history restores the saved user entry into the front command line; otherwise the front line is emptied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA660, length 94 bytes.
// Name: ?RevertToUserEntry@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 1280-1295 in FableWin.pdb.
// Callees: CCharString::operator=(const CCharString&) 0x0099EFB0, inside the command line's compiler-generated assignment, which is expanded.
//   CCharString::operator=(const char*) 0x0099EFE0, inside CConsoleCommandLine::Reset(), which is expanded.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?RevertToUserEntry@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

void CConsole::RevertToUserEntry()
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
