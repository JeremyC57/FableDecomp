// CConsoleCommandLine::CConsoleCommandLine(const CCharString& entry) -- a command line seeded with
// Leaf: ??0CConsoleCommandLine@@QAE@ABVCCharString@@@Z
// a string: CBase(), own vtable, the entry copied, UserEntry cleared and the cursor at the end.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EEA10, length 61 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Vtable 0x0129C400 = CConsoleCommandLine (rtti-vtables.tsv).
// Layout from the PDB (16 bytes): CCharString CurrentEntry +0x04, bool UserEntry +0x08,
// long CursorPosition +0x0c. The cursor is `entry.GetLength()` inlined: a null string block
// reads as length 0, otherwise the block's StringLength at +4 (CBasicString<char> layout as in
// the landed CCharString::operator= @ 0x0099EFE0), which is why the body forks on the block
// pointer with two copies of the epilogue.
// Home: the header has the body inline (FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY), because retail expands it in CConsole::SendMessageToUser 0x009EB260; this is its COMDAT copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
#include <new>
#include "engine/CConsoleCommandLine.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitTextConstructor(void* where, const CCharString& entry) { new (where) CConsoleCommandLine(entry); }
}
