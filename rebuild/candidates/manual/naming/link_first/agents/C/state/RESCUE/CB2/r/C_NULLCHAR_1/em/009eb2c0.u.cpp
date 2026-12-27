#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_SYMBOL
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_CCHARSTRING_CHAR_EQ
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "fable_string.h"
#include "engine/CStringParser.h"
#include "engine/CConsole.h"
namespace { extern CCharString OPEN_BRACKET; }  // 0x013CAA48 ("(")

void CConsole::SetHelpBarString()
{
    CStringParser parser(FrontCommandLine.GetString(), 0, CCharString(""), 0);
    CParsedItem item;
    if (parser.ReadNextItem(item) && item.IsString()) {
        CConsoleInputBase* input = GetRegisteredConsoleInput(item.GetString());
        if (!(parser.ReadNextItem(item) && item.IsSymbol()) || item.GetSymbol() == OPEN_BRACKET.GetAsCharArray()[0]) {
            if (input) {
                HelpBarString = input->GetHelp();
                return;
            }
        }
    }
}
