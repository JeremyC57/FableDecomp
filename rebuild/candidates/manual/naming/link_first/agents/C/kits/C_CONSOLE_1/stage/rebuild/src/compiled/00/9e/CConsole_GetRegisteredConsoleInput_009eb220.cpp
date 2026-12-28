// CConsole::GetRegisteredConsoleInput(const CCharString&) -- look up a registered console input by its name in lower case; null when there is none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EB220, length 59 bytes.
// Name: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z stands in all three PDBs; private; lib_console2.cpp 1357-1364 in
//   FableWin.pdb.
// Callees: CCharString::GetAsLowerCase 0x0099ED10 (its result lies in the argument's place), the map's _M_find 0x009EED20, ~CCharString 0x0099EAE0.
// CConsole::RunCommandLine 0x009EB430 stands behind it: retail has both in one source file and expands this function there.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_SYMBOLMAP_ENUM_PASS29
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30   // the destructor of the parser's list of comments, 0x004046B0, is only declared
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "engine/CStringParser.h"
#include "engine/CConsole.h"

CConsoleInputBase* CConsole::GetRegisteredConsoleInput(const CCharString& name)
{
    TInputsMap::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
    if (it != RegisteredConsoleInputs.end())
        return it->second.Get();
    return 0;
}

// CConsole::RunCommandLine() -- the first item of the front command line must be the name of a registered input, which gets the whole line; otherwise a
// message says what is wrong. An empty line does nothing.
// Retail: 0x009EB430, 345 bytes (row file CConsole_RunCommandLine_009eb430.cpp).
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
