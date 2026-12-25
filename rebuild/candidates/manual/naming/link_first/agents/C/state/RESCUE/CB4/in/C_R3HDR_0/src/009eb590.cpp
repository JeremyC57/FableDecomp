// CConsole::ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&) -- console command: prints the name of each registered input whose name contains the first argument, upper and lower case alike
// Leaf: ?ConsoleConsoleListContainingString@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EB590. Public static (Ego_r.pdb 0x00B3EC20, FableWin.pdb 0x030B0370); registered by CConsole::Initialise 0x009ED190.
// Callees: CCharString copy 0x0099EC30 and destructor 0x0099EAE0, GetAsLowerCase 0x0099ED10, strstr 0x00BFEB3A, SendMessageToUser 0x009EB260.
// Layout: RegisteredConsoleInputs +0x40; CGenericVar ValString +8; CConsoleInputBase Name +4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CCHARSTRING_CONTAINS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCONSOLE_LISTCONTAININGSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDBASE_GETFORMATTEDNAME
#include "engine/CConsole.h"
#include "engine/CConsoleCommandBase.h"

void FABLE_FASTCALL CConsole::ConsoleConsoleListContainingString(CConsole& console, const std::vector<CGenericVar>& args)
{
    for (std::map<CCharString, CCountedPointer<CConsoleInputBase> >::iterator it = console.RegisteredConsoleInputs.begin(); it != console.RegisteredConsoleInputs.end(); ++it) {
        bool found;
        {
            CCharString text(args[0].GetString());
            found = it->second->GetName().GetAsLowerCase().Contains(text.GetAsLowerCase());
        }
        if (found)
            console.SendMessageToUser(it->second->GetName());
    }
}
