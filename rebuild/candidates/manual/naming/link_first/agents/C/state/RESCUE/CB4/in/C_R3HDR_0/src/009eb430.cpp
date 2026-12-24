// Leaf: ?RunCommandLine@CConsole@@AAEXXZ
// CConsole::RunCommandLine() -- parse the front command line and run it: the first item must be a string naming a registered input (looked up lower-cased), which is executed with a copy of the whole line; otherwise report "unknown input - <name>" or "command line was not a string" to the user
// Naming (agentNF31, 2026-11-12): CCharString::ToLower (0x0099ED10) respelled GetAsLowerCase: Ego_r.pdb 0x00AFA690 + FableWin.pdb
//   0x02F61580 ?GetAsLowerCase@CCharString@@QBE?AV1@XZ (fable_string.h declares it at 0x0099ED10).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB430, 345 bytes (352 with padding).
// Callees: CCharString copy ctor 0x0099EC30, CCharString(const char*, long) 0x0099EBF0, default ctor 0x0099E4B0,
//          dtor 0x0099EAE0, GetAsLowerCase 0x0099ED10, `__fastcall` operator+(const char*, const CCharString&) 0x0099F690;
//          CStringParser(const CCharString&, callback, const CCharString&, long) 0x00404720 and its inlined dtor
//          (~_List_base 0x004046B0, two ~CCharString, CBaseClass::~CBaseClass 0x0099A2E0); CStringParser::ReadNextItem
//          0x009BA080; CParsedItem::GetString 0x009B9880; the input map's _M_find 0x009EED20; CConsole::SendMessageToUser
//          0x009EB260; the input's virtual slot 1 (+0x04, Execute(const CCharString&, CConsole*)).
//          Literals: "" 0x0122D70E, "unknown input - " 0x0129C4C8, "command line was not a string" 0x0129C4A8.
//
// Shape: the parser reads a by-value copy of the front entry; the input name is a named copy of the item's
// string (alive across both arms) looked up through a GetAsLowerCase temporary passed to the map's inline find; the counted pointer's
// object is loaded once for the null test and the call.
// Layout: the retail CConsole offsets of the landed rows (0x009EA660): FrontCommandLine +0x1c,
// RegisteredConsoleInputs +0x40; CStringParser as the landed 0x00CB7CB0 (0x28 bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
#include "engine/CConsole.h"
#include "engine/CStringParser.h"
#include "engine/CParsedItem.h"
class CConsoleInputBase { public:
    virtual void v00();
    virtual void Execute(const CCharString& commandLine, CConsole* console);  // slot 1 (+0x04)
};
CCharString __fastcall operator+(const char* text, const CCharString& string);    // 0x0099F690

void CConsole::RunCommandLine()
{
    CStringParser parser(FrontCommandLine.GetString(), 0, CCharString(""), 0);
    CParsedItem item;
    if (parser.ReadNextItem(item)) {
        if (item.IsString()) {
            CCharString name = item.GetString();
            std::map<CCharString, CCountedPointer<CConsoleInputBase> >::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
            CConsoleInputBase* input = 0;
            if (it != RegisteredConsoleInputs.end())
                input = it->second.Get();
            if (!input)
                SendMessageToUser("unknown input - " + name);
            else
                input->Execute(FrontCommandLine.GetString(), this);
        } else
            SendMessageToUser("command line was not a string");
    }
}
