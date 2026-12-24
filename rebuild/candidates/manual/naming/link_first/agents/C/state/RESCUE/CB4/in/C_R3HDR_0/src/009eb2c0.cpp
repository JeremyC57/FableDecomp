// CConsole::SetHelpBarString() -- parse the front command line: when it starts with the name of a registered input that is either alone or followed by the "(" symbol, show that input's help in the help bar, otherwise clear the bar
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB2C0, 368 bytes.
// Leaf: ?SetHelpBarString@CConsole@@AAEXXZ
// Callees: CCharString copy ctor 0x0099EC30, CCharString(const char*, long) 0x0099EBF0, default ctor 0x0099E4B0,
//          dtor 0x0099EAE0, operator=(const CCharString&) 0x0099EFB0, operator=(const char*) 0x0099EFE0;
//          CStringParser(const CCharString&, callback, const CCharString&, long) 0x00404720 and its inlined dtor
//          (~_List_base 0x004046B0, two ~CCharString, CBaseClass::~CBaseClass 0x0099A2E0); CStringParser::ReadNextItem
//          0x009BA080; CParsedItem::GetString 0x009B9880 and GetSymbol 0x009B9870 (both `lea eax,[ecx+8]`); CConsole::GetRegisteredConsoleInput(const CCharString&) 0x009EB220; the input's virtual slot 4 (+0x10, GetHelp, CCharString by value).
//          Globals: the "(" string OPEN_BRACKET (was g_CCharString_013caa48) (0x013CAA48), the "" literal 0x0122D70E.
//
// Shape: GetData's "" (0x0129AAF4) is an extern array so the "" literal (0x0122D70E) does not pool with it. The parser reads a by-value copy of the front entry; the item is a 12-byte {type, value, text} local.
// The "(" test is an inline CCharString::operator==(char) (null data is false, else the strcmp intrinsic
// against a {c, 0} buffer homed in a dead temporary slot, `__forceinline`). The help is assigned under nested ifs
// with an early return and one trailing `HelpBarString = ""` for every failure: if/else arms that each assign ""
// are cross-jumped too, but with `lea ecx` scheduled above the literal push.
// Fix (sweep 3): CCharString and CParsedItem are classes (the PDB keys) and the two accessors are const, so they bind
// the PDB symbols ?GetString@CParsedItem@@QBEABVCCharString@@XZ 0x009B9880 / ?GetSymbol@...@@QBE... 0x009B9870 (retail body
// order = the PDB member run GetSymbol, GetString, GetInteger, GetFloat). CBaseClass's destructor is virtual, so the
// inlined parser teardown binds ??1CBaseClass@@UAE@XZ 0x0099A2E0 (was the non-virtual QAE spelling). Same bytes.
// Layout: the retail CConsole offsets of the landed rows (0x009EA660): FrontCommandLine +0x1c, HelpBarString
// +0x3c; CStringParser as the landed 0x00CB7CB0 (0x28 bytes).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CHAR_EQ
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_SYMBOL
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
#include "engine/CConsole.h"
#include "engine/CStringParser.h"
#include "engine/CParsedItem.h"
class CConsoleInputBase { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual CCharString GetHelp() const;    // slot 4 (+0x10)
};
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
    HelpBarString = "";
}
