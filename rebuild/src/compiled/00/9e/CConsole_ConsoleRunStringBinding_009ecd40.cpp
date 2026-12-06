// CConsole::ConsoleRunStringBinding(CConsole&, const std::vector<CGenericVar>&) -- console command: run the text command bound to the name in the first argument, if any
// Leaf: ?ConsoleRunStringBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009ECD40, 63 bytes, `ret` (public static __fastcall: console in ecx, args in edx): the name copied into a
//   local (CCharString copy ctor 0x0099EC30 from args[0].ValString +8), StringBindingMap (+0x10) searched with _M_find<CCharString> 0x009AB5D0,
//   on a hit RunTextCommand 0x009EC710 with the node's value (+0x14), then ~CCharString 0x0099EAE0 on the local.
// Identity: Ego_r.pdb 0x00B40370 + FableWin.pdb 0x030B1230 ?ConsoleRunStringBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z;
//   CConsole::Initialise 0x009ED190 (landed) registers it (reloc_bindings.tsv binds this spelling there).
// Model: engine/CConsole.h opt-in FABLE_RETAIL_CCONSOLE_STRINGBINDINGS (StringBindingMap as map<CCharString,CCharString>, the two declarations),
//   engine/CGenericVar.h opt-in FABLE_RETAIL_CGENERICVAR_GETSTRING (?GetString@CGenericVar@@QBE?AVCCharString@@XZ, inline), stlport/fable_map.h
//   FABLE_RETAIL_STLP_TREE_MFIND_DECL (the _M_find<CCharString> call out of line, as retail).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#define FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "fable_string.h"
#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::ConsoleRunStringBinding(CConsole& console, const std::vector<CGenericVar>& args)
{
    CCharString name = args[0].GetString();
    std::map<CCharString, CCharString>::iterator binding = console.StringBindingMap.find(name);
    if (binding != console.StringBindingMap.end())
        console.RunTextCommand(binding->second);
}