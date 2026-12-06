// CConsole::RunTextCommand(const CCharString&) -- run a script of ';'-separated console commands: each piece is appended to the command
// being built; outside quotes the command is put on the front line, run and the line reset, inside quotes the ';' is kept
// Leaf: ?RunTextCommand@CConsole@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EC710, 371 bytes (384 with padding), thiscall `ret 4`.
// Name: Ego_r.pdb 0x00B3FC50 + FableWin.pdb 0x030AC6A0 ?RunTextCommand@CConsole@@QAEXABVCCharString@@@Z (NAME_FIXES_QUEUE PRIORITY def3);
//   declared by engine/CConsole.h FABLE_RETAIL_CCONSOLE_STRINGBINDINGS. Was ?RunTextCommand@CConsole_Retail@@QAEXABVCCharString@@@Z on a
//   row-local CConsole_Retail / CBaseClassLine / CStringParser / CParsedItem / CCharString model.
// Header route (port_onto_header): engine/CConsole.h (FrontCommandLine +0x1C, a CConsoleCommandLine: CurrentEntry +0x20, UserEntry +0x24,
//   CursorPosition +0x28), engine/CConsoleCommandLine.h (_SETSTRING: the private inline SetString / Reset, both PDBs; CConsole a friend),
//   engine/CStringParser.h (retail class; _ISINQUOTES: FableWin.pdb's inline IsInQuotes, one PDB), engine/CParsedItem.h (retail class:
//   compiler-generated ctor / dtor), fable_string.h (retail CCharString).
// Callees: CCharString(const char*, long) 0x0099EBF0, default ctor 0x0099E4B0, dtor 0x0099EAE0, operator=(const CCharString&) 0x0099EFB0,
//   operator=(const char*) 0x0099EFE0, operator+=(const CCharString&) 0x0099F0A0, operator+=(const char*) 0x0099F100;
//   ??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z 0x00404720 (out of line) and the implicit destructor in place (~_List_base 0x004046B0
//   through FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE, two ~CCharString, ~CBaseClass 0x0099A2E0); CStringParser::ReadAsStringUntilString(const
//   CCharString&, CParsedItem&) 0x009BA110, ReadNextItem 0x009BA080; CParsedItem::GetString 0x009B9880; CConsole::RunCommandLine 0x009EB430
//   (private: FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE). Literals "" 0x0122D70E, ";" 0x0123542C.
// Shape: `while (parser.ReadAsStringUntilString(";", item))` (the ";" temporary is converted per test); the delimiter item is consumed with
//   an ignored ReadNextItem.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_ISINQUOTES
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
#define FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "fable_string.h"
#include "engine/CStringParser.h"
#include "engine/CConsole.h"

void CConsole::RunTextCommand(const CCharString& text)
{
    CStringParser parser(text);
    CParsedItem item;
    CCharString command;
    while (parser.ReadAsStringUntilString(";", item)) {
        command += item.GetString();
        if (!parser.IsInQuotes()) {
            FrontCommandLine.SetString(command);
            RunCommandLine();
            FrontCommandLine.Reset();
            command = "";
        } else {
            command += ";";
        }
        parser.ReadNextItem(item);
    }
}
