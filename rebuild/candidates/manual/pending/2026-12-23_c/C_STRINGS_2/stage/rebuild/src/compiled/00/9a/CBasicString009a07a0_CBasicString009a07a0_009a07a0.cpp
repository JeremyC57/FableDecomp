// CCharStringData::CCharStringData(long length, char fill) -- a string block of `length` copies of `fill` with one reference
// Leaf: ??0CCharStringData@@QAE@JD@Z
// Name: FableWin.pdb 0x02F64E30. Retail: Fable.exe @ 0x009A07A0, 66 bytes, `ret 8`. Callee: CBasicString<char>::SetString(unsigned long, char)
//   @ 0x009A0390; the CBasicString<char> constructor (0x009A0550) is expanded, then NoRefs (+0xd) = 1.
// Home: the header has the body inline, because retail expands it in 0x0099EB40 (CCharString::MakeOwnCopyOfDataOrEmptyString) and 0x0099F2E0 (CCharString::LoadFromFile); this is its COMDAT copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_FILL
#include <new>
#include "fable_string.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitConstructor(void* where, long length, char fill) { new (where) CCharStringData(length, fill); }
}
