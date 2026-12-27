// CConsole::SetHelpBarString() -- parse the front command line: when it starts with the name of a registered input that is either alone or not followed by a symbol other than "(", show that input's help in the help bar, otherwise clear the bar
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB2C0, 368 bytes.
// Name: ?SetHelpBarString@CConsole@@AAEXXZ, private in the PDBs.
// Callees: CCharString copy ctor 0x0099EC30, CCharString(const char*, long) 0x0099EBF0, default ctor 0x0099E4B0,
//          dtor 0x0099EAE0, operator=(const CCharString&) 0x0099EFB0, operator=(const char*) 0x0099EFE0;
//          CStringParser(const CCharString&, callback, const CCharString&, long) 0x00404720 and its inlined dtor
//          (~_List_base 0x004046B0, two ~CCharString, CBaseClass::~CBaseClass 0x0099A2E0); CStringParser::ReadNextItem
//          0x009BA080; CParsedItem::GetString 0x009B9880 and GetSymbol 0x009B9870; CConsole::GetRegisteredConsoleInput 0x009EB220;
//          the input's virtual slot 4 (+0x10, GetHelp, CCharString by value).
//          Globals: the "(" string OPEN_BRACKET (0x013CAA48), the "" literal 0x0122D70E, CCharString::NullChar 0x0129AAF4.
// Shape: the help is assigned under nested ifs with an early return and one trailing `HelpBarString = ""` for every failure: if/else arms
//   that each assign "" are cross-jumped too, but with `lea ecx` scheduled above the literal push.
// Leaf: ?SetHelpBarString@CConsole@@AAEXXZ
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

CCharString CConsoleCommandLine::GetString() const
{
    return CurrentEntry;
}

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
    HelpBarString = "";
}
