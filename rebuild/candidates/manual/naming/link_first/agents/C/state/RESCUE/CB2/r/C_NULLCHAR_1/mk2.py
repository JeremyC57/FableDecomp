# header overlays + drafts for 009eb2c0 / 009eb590
S='/tmp/claude-0/s/912842151751/scratchpad/'; I=S+'wt_cb2_h/rebuild/include/engine/'; R=S+'lanes/CB2/r/C_NULLCHAR_1/'
def ov(n,reps):
    t=open(I+n,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    for a,b in reps: assert t.count(a)==1,(n,a,t.count(a)); t=t.replace(a,b)
    open(R+'inc/engine/'+n,'w',encoding='latin-1',newline='').write(t.replace('\n',nl))
ov('CConsoleCommandLine.h',[('''#endif
};
FABLE_STATIC_ASSERT_AT(16''','''#endif
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
    // Opt-in (row 0x009EB2C0 CConsole::SetHelpBarString): all three PDBs ?GetString@CConsoleCommandLine@@ABE?AVCCharString@@XZ (private; CConsole is the
    // caller, so a friend), inline in retail: 0x009EB2C8..0x009EB2D0 copy CurrentEntry into a temporary. No layout change.
    friend class CConsole;
    CCharString GetString() const { return CurrentEntry; }
#endif
};
FABLE_STATIC_ASSERT_AT(16''')])
ov('CConsoleCommandBase.h',[('''private:
    CCharString Name;
};
class CConsoleCommandBase : public CConsoleInputBase {
#ifdef FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR''','''private:
#ifdef FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
    // Opt-in (rows 0x009EB2C0, 0x009EB590). A PDB does not record friends. In both PDBs GetHelp and GetName are protected and CConsole does not derive
    // from this class, yet CConsole::SetHelpBarString calls GetHelp (slot 4, 0x009EB3D8) and the list command 0x009EB590 reads Name.
    friend class CConsole;
#endif
    CCharString Name;
};
class CConsoleCommandBase : public CConsoleInputBase {
#ifdef FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR''')])
ov('CConsole.h',[('''class CFontBank;
''','''#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
// (opt-in below: RegisteredConsoleInputs as the map of all three PDBs; engine/CConsoleCommandBase.h with FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29 and
// FABLE_RETAIL_CCONSOLECOMMAND_CTORS has CConsoleInputBase)
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CConsoleCommandBase.h"
#endif
class CFontBank;
'''),('''    unsigned char RegisteredConsoleInputs[0xC]; // +0x40 TInputsMap
''','''#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
    // Opt-in (rows 0x009EB2C0, 0x009EB590): the PDBs' type of the member, same offset, and the members of CConsole that go with it. Declarations only.
    typedef std::map<CCharString, CCountedPointer<CConsoleInputBase> > TInputsMap;
    TInputsMap RegisteredConsoleInputs;         // +0x40
    void SetHelpBarString();                                                                          // 0x009EB2C0
    CConsoleInputBase* GetRegisteredConsoleInput(const CCharString& name);                            // 0x009EB220
public:
    void SendMessageToUser(const CCharString& message);                                               // 0x009EB260
    static void FABLE_FASTCALL ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&);   // 0x009EB590
private:
#else
    unsigned char RegisteredConsoleInputs[0xC]; // +0x40 TInputsMap
#endif
''')])
C='''#define FABLE_RETAIL_CCHARSTRING
%s#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLEINPUTBASE_FRIEND_CCONSOLE
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "fable_string.h"
'''
open(R+'e/009eb2c0.cpp','w').write(C%'''#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_SYMBOL
#define FABLE_RETAIL_CPARSEDITEM_ISSTRING
#define FABLE_RETAIL_CCHARSTRING_CHAR_EQ
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
'''+'''#include "engine/CStringParser.h"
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
    HelpBarString = "";
}
''')
open(R+'e/009eb590.cpp','w').write(C%'''#define FABLE_RETAIL_CCHARSTRING_CONTAINS
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
'''+'''#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::ConsoleConsoleListContainingString(CConsole& console, const std::vector<CGenericVar>& params)
{
    for (TInputsMap::iterator it = console.RegisteredConsoleInputs.begin(); it != console.RegisteredConsoleInputs.end(); ++it) {
        if (it->second->GetName().GetAsLowerCase().Contains(params[0].GetString().GetAsLowerCase()))
            console.SendMessageToUser(it->second->GetName());
    }
}
''')
