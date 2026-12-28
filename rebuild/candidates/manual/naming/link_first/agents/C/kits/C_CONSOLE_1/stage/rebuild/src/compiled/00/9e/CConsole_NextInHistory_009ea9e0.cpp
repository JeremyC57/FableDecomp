// CConsole::NextInHistory() -- walk the history position towards newer entries until a user entry is found and shown; past the newest one the user's own line comes back
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA9E0, length 92 bytes.
// Name: ?NextInHistory@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 1134-1151 in FableWin.pdb.
// Callees: CCharString::operator=(const CCharString&) 0x0099EFB0, inside the command line's compiler-generated assignment, which is expanded.
//   RevertToUserEntry 0x009EA660 (tail jump).
// Shape: the list holds the newest line first, so "next" steps back through the nodes and stops at begin().
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?NextInHistory@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

void CConsole::NextInHistory()
{
    bool found = false;
    while (HistoryPos != CommandLineHistory.begin() && !found) {
        --HistoryPos;
        if (HistoryPos->UserEntry) {
            FrontCommandLine = *HistoryPos;
            found = true;
        }
    }
    if (!found)
        RevertToUserEntry();
}
