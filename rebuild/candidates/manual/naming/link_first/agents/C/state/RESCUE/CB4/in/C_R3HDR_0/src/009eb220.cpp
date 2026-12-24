// CConsole::GetRegisteredConsoleInput(const CCharString&) -- look up a registered console input by its lower-cased name (null when absent)
// Naming (agentNF31, 2026-11-12): CCharString::ToLower (0x0099ED10) respelled GetAsLowerCase: Ego_r.pdb 0x00AFA690 + FableWin.pdb
//   0x02F61580 ?GetAsLowerCase@CCharString@@QBE?AV1@XZ (fable_string.h declares it at 0x0099ED10).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB220, 59 bytes (64 with padding). PDB: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z.
// Callees: CCharString::GetAsLowerCase 0x0099ED10 (its temporary lives in the dead argument slot), the input map's _M_find
//   0x009EED20 (iterator in eax), ~CCharString 0x0099EAE0.
// Shape: RegisteredConsoleInputs.find(...) with an iterator local; end() is the header pointer.
// Layout: retail CConsole RegisteredConsoleInputs +0x40 (STLport map, 12 bytes); node value pair at +0x10.
// Leaf: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#include "engine/CConsole.h"

CConsoleInputBase* CConsole::GetRegisteredConsoleInput(const CCharString& name)
{
    std::map<CCharString, CCountedPointer<CConsoleInputBase> >::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
    if (it != RegisteredConsoleInputs.end())
        return it->second.Get();
    return 0;
}
