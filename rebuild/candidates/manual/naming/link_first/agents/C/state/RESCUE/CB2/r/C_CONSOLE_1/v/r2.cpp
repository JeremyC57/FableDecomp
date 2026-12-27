#define FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE
#define FABLE_RETAIL_SYMBOLMAP_ENUM_PASS29
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30   // the comment list's destructor 0x004046B0 is only declared
#include "engine/CStringParser.h"
#include "engine/CConsole.h"

CConsoleInputBase* CConsole::GetRegisteredConsoleInput(const CCharString& name)
{
    TInputsMap::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
    if (it != RegisteredConsoleInputs.end())
        return it->second.Get();
    return 0;
}

void CConsole::RunCommandLine()
{
    CStringParser parser(FrontCommandLine.GetString());
    CParsedItem item;
    if (parser.ReadNextItem(item)) {
        if (item.GetType() == PARSED_ITEM_STRING) {
            CCharString name = item.GetString();
            CConsoleInputBase* input = GetRegisteredConsoleInput(name);
            if (!input)
                SendMessageToUser("unknown input - " + name);
            else
                input->ProcessCommandLine(FrontCommandLine.GetString(), *this);
        } else
            SendMessageToUser("command line was not a string");
    }
}
