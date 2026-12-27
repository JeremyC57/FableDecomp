// CConsole::PrevInHistory() -- walk the history position towards older entries until a user entry is found and shown in the front command line; without one the position is restored
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA980, length 92 bytes.
// Name: ?PrevInHistory@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 1113-1130 in FableWin.pdb.
// Callees: CCharString::operator=(const CCharString&) 0x0099EFB0, inside the command line's compiler-generated assignment, which is expanded.
// Shape: the list holds the newest line first, so "previous" steps forward through the nodes.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?PrevInHistory@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

void CConsole::PrevInHistory()
{
    std::list<CConsoleCommandLine>::iterator start = HistoryPos;
    bool found = false;
    while (HistoryPos != CommandLineHistory.end() && !found) {
        ++HistoryPos;
        if (HistoryPos != CommandLineHistory.end() && !HistoryPos->UserEntry) {
            FrontCommandLine = *HistoryPos;
            found = true;
        }
    }
    if (!found)
        HistoryPos = start;
}
