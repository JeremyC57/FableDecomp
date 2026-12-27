#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

inline void CConsole::ResetHistory()
{
    ScrollToHistoryBeginning();
}

void CConsole::AddCommandLineToHistory(const CConsoleCommandLine& line)
{
    if (CommandLineHistory.size() >= 256)
        CommandLineHistory.pop_back();
    CommandLineHistory.insert(CommandLineHistory.begin(), line);
    ScrollToHistoryBeginning();
}
