#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#define FABLE_RETAIL_CCONSOLE_HISTORY
#include "engine/CConsole.h"

void CConsole::SendMessageToUser(const CCharString& message)
{
    CConsoleCommandLine line(message);
    AddCommandLineToHistory(line);
}
