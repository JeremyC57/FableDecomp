// CConsole::ScrollToHistoryBeginning() -- show the newest history lines: the visible window starts at begin() and spans the smaller of the size and the lines on screen
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EAC80, length 143 bytes.
// Name: ?ScrollToHistoryBeginning@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 995-1005 in FableWin.pdb.
// Shape: size() stands twice, once per branch. advance() is STLport's form for a list iterator, a loop for each sign; the unsigned size keeps the
//   backward loop behind a test for zero. The long line count is compared with the unsigned size as unsigned.
// Caller: AddCommandLineToHistory 0x009EAF80, through ResetHistory, which is expanded there.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?ScrollToHistoryBeginning@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_ADVANCE
#define FABLE_RETAIL_CCONSOLE_HISTORY
#include "engine/CConsole.h"

void CConsole::ScrollToHistoryBeginning()
{
    VisibleHistoryStart = VisibleHistoryFinish = CommandLineHistory.begin();
    if (CommandLineHistory.size() > NumberOfHistoryLinesOnscreen)
        std::advance(VisibleHistoryFinish, NumberOfHistoryLinesOnscreen - 1);
    else
        std::advance(VisibleHistoryFinish, CommandLineHistory.size());
}
