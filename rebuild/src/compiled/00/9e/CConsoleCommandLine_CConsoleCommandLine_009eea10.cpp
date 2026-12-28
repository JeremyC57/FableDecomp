// CConsoleCommandLine::CConsoleCommandLine(const CCharString&) -- a line with this text that is not a user entry, with the cursor at its end
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EEA10, length 61 bytes.
// Name: ??0CConsoleCommandLine@@QAE@ABVCCharString@@@Z stands in all three PDBs. It is written in the header: lib_console2.hpp line 235 in FableWin.pdb
//   (0x030AC600). Fable.exe has it expanded in CConsole::SendMessageToUser 0x009EB260 too.
// Callees: CBaseClass::CBaseClass 0x0099A2D0, CCharString(const CCharString&) 0x0099EC30. The class table is 0x0129C400.
// Leaf: ??0CConsoleCommandLine@@QAE@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#include <new>
#include "engine/CConsoleCommandLine.h"

// A helper that Fable.exe does not have: it makes the compiler write the inline constructor out, which is this row.
namespace {
void EmitTextConstructor(void* where, const CCharString& entry) { new (where) CConsoleCommandLine(entry); }
}
