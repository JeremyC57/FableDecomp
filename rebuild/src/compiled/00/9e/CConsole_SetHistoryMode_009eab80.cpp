// CConsole::SetHistoryMode() -- start to browse the history: the position goes to the newest user entry, which is copied into the front command line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EAB80, length 82 bytes.
// Name: ?SetHistoryMode@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 1095-1109 in FableWin.pdb.
// Callees: CCharString::operator=(const CCharString&) 0x0099EFB0, inside the command line's compiler-generated assignment, which is expanded.
// Shape: the member HistoryPos is itself the loop variable, as in FableWin.pdb's copy (0x030AEF20), which begins with a call of ResetHistory
//   (lib_console2.cpp 1155-1157). That one is an ordinary function behind this one. Fable.exe has it expanded here; its own copy there is 0x009EAA40,
//   which has no row yet, so it is marked inline. Without a user entry the position ends at end() and the mode stays as it was.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?SetHistoryMode@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

void CConsole::SetHistoryMode()
{
    ResetHistory();
    while (HistoryPos != CommandLineHistory.end()) {
        if (HistoryPos->UserEntry) {
            FrontCommandLine = *HistoryPos;
            HistoryMode = true;
            break;
        }
        ++HistoryPos;
    }
}

inline void CConsole::ResetHistory()
{
    HistoryPos = CommandLineHistory.begin();
}
