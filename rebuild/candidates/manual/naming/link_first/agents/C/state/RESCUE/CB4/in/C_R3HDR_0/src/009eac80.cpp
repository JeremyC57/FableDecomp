// CConsole::ScrollToHistoryBeginning() -- show the oldest history lines: the visible window starts at begin() and spans min(size, lines onscreen)
// Leaf: ?ScrollToHistoryBeginning@CConsole@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EAC80, 143 bytes. Catalog label "LinkedList_RotateToIndex" is wrong.
// Name: Ego_r.pdb 0x00B3DD70 and FableWin.pdb 0x030AE2A0, private. Fable.exe keeps the Ego_r.pdb order: 0x009EABE0 ScrollUpThroughHistory, 0x009EAC30
//   ScrollDownThroughHistory, this row, 0x009EAD10 ScrollToHistoryEnd (the window set back from end()), 0x009EAD60 DrawHistoryScrollBar.
//   ResetHistory (Ego_r.pdb 0x00B3E120, 16 bytes at most, after NextInHistory) is another function: 0x009EAF80 has it inline.
// Shape: STLport list (sentinel pointer only); size() is distance(begin(), end()) and is evaluated twice (once per
//   branch); advance() is the bidirectional __advance (if n > 0 forward, else backward) with the member iterator as
//   the loop variable (re-read / re-stored each step). The long line count against the unsigned size compares unsigned
//   (jbe); the second advance takes the unsigned size, so its backward loop survives behind a je.
// Layout: retail CConsole offsets as in the landed CConsole::SetHistoryMode 0x009EAB80: CommandLineHistory +0x4c,
//   VisibleHistoryStart +0x50, VisibleHistoryFinish +0x54, NumberOfHistoryLinesOnscreen +0x58.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_ADVANCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CCONSOLE_HISTORYLISTS
#include "engine/CConsole.h"

void CConsole::ScrollToHistoryBeginning()
{
    VisibleHistoryStart = VisibleHistoryFinish = CommandLineHistory.begin();
    if (CommandLineHistory.size() > NumberOfHistoryLinesOnscreen)
        std::advance(VisibleHistoryFinish, NumberOfHistoryLinesOnscreen);
    else
        std::advance(VisibleHistoryFinish, CommandLineHistory.size());
}
