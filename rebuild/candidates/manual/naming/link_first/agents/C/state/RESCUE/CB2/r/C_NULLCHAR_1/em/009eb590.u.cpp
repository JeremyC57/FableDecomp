#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONTAINS
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "fable_string.h"
#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::ConsoleConsoleListContainingString(CConsole& console, const std::vector<CGenericVar>& params)
{
    for (TInputsMap::iterator it = console.RegisteredConsoleInputs.begin(); it != console.RegisteredConsoleInputs.end(); ++it) {
        if (it->second->GetName().GetAsLowerCase().GetLength() > 5 && it->second->GetName().Contains(params[0].GetString().GetAsLowerCase()))
            console.SendMessageToUser(it->second->GetName());
    }
}
