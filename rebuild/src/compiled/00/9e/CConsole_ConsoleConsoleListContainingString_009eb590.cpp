// 009eb590 CConsole::ConsoleConsoleListContainingString(console, params) -- write the name of every registered input that holds the first parameter to the user
// Name: ?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
// Leaf: ?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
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
        if (it->second->GetName().GetAsLowerCase().Contains(params[0].GetString().GetAsLowerCase()))
            console.SendMessageToUser(it->second->GetName());
    }
}
