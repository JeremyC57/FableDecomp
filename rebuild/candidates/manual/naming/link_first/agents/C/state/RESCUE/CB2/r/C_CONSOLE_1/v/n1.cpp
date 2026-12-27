// CConsole::AddCommandLineToHistory(const CConsoleCommandLine&) -- put a line at the front of the history, which keeps 256 lines, and show the beginning again
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EAF80, length 107 bytes.
// Name: ?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z stands in all three PDBs; private; lib_console2.cpp 958-965 in FableWin.pdb.
// Callees: free 0x00BFEA14 and the line's deleting destructor (slot 0) in the expanded pop_back(), list<CConsoleCommandLine>::insert 0x009EEB00,
//   ScrollToHistoryBeginning 0x009EAC80.
// Shape: ResetHistory (lib_console2.cpp 1155-1157, one line) is expanded: the call at 0x009EAFE0 goes to ScrollToHistoryBeginning, whose only caller this is.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
#include "engine/CConsole.h"

void CConsole::AddCommandLineToHistory(const CConsoleCommandLine& line)
{
    if (CommandLineHistory.size() >= 256)
        CommandLineHistory.pop_back();
    CommandLineHistory.insert(CommandLineHistory.begin(), line);
    ResetHistory();
}

inline void CConsole::ResetHistory()
{
    ScrollToHistoryBeginning();
}
