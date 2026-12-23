// CConsoleCommandLine::CConsoleCommandLine() -- the CBaseClass base (0x0099A2D0), this class's vtable (0x0129C400), the line CCharString at +4 built from the empty literal @ 0x0122D70E (CCharString(const char*, long) @ 0x0099EBF0), then the byte at +8 and the dword at +0xc cleared
// Leaf: ??0CConsoleCommandLine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA2B0, length 48 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString::CCharString(const char*, long) @ 0x0099EBF0. Vtable 0x0129C400 names the class; the chunk label is propagated. Shape: `this` in esi, the vtable stored before the string constructor call, one zero register, `ret`.
// Home: the header has the body inline (FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES), because retail expands it in other functions of the unit; this is its COMDAT copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
#include <new>
#include "engine/CConsoleCommandLine.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitConstructor(void* where) { new (where) CConsoleCommandLine; }
}
