// CConsole::ConsoleAddStringBinding(CConsole&, const std::vector<CGenericVar>&) -- console command: bind a name (the first argument) to a
//   command string (the second): StringBindingMap[name] = command
// Leaf: ?ConsoleAddStringBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009ECCE0, 88 bytes, public static __fastcall (console in ecx, args in edx), plain `ret`: two
//   CCharString copies (0x0099EC30) from args[1].ValString (+0x24: element stride 0x1C, +8) then args[0] (+0x08), the second-argument
//   address pushed for the assignment before the key, the out-of-line map<CCharString,CCharString>::operator[] 0x009AC700 on
//   StringBindingMap (+0x10), CCharString::operator= 0x0099EFB0, then the two destructors 0x0099EAE0 (name first).
// Identity: Ego_r.pdb 0x00B40310 + FableWin.pdb 0x030B1160 (leaf above); CConsole::Initialise 0x009ED190 (landed) registers it as a
//   CConsoleCommand<CConsole> handler (reloc_bindings.tsv binds this spelling there). Sibling of the landed ConsoleRunStringBinding 0x009ECD40.
// Model: engine/CConsole.h (_STRINGBINDINGS: StringBindingMap typed map<CCharString,CCharString>) with the new nested opt-in
//   FABLE_RETAIL_CCONSOLE_ADDSTRINGBINDING (the declaration), engine/CGenericVar.h (_PASS27 + _GETSTRING: GetString by value, inline);
//   stlport/fable_map.h default branch (operator[] declared, out of line as in retail).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GETSTRING
#define FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
#define FABLE_RETAIL_CCONSOLE_ADDSTRINGBINDING
#include "fable_string.h"
#include "engine/CConsole.h"

void FABLE_FASTCALL CConsole::ConsoleAddStringBinding(CConsole& console, const std::vector<CGenericVar>& args)
{
    CCharString command = args[1].GetString();
    CCharString name = args[0].GetString();
    console.StringBindingMap[name] = command;
}