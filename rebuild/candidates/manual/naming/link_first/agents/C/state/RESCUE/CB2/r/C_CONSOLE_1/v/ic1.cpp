#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#include "engine/CConsole.h"

inline CConsoleCommandLine::CConsoleCommandLine(const CCharString& entry) : CurrentEntry(entry), UserEntry(false) { CursorPosition = entry.GetLength(); }

void CConsole::SendMessageToUser(const CCharString& message)
{
    CConsoleCommandLine line(message);
    AddCommandLineToHistory(line);
}
