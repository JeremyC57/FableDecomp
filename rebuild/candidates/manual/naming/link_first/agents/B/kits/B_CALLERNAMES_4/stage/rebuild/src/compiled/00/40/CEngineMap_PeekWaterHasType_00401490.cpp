// GFStringsAreEqual(const unsigned short* a, const unsigned short* b) -- are two wide strings equal
// Leaf: ?GFStringsAreEqual@@YI_NPBG0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00401490, 16 bytes. Callee: wcscmp 0x00BFE94C (MSVCR71 import thunk).
// Name: Ego_r.pdb 0x004018E0 / FableWin.pdb ?GFStringsAreEqual@@YI_NPB_W0@Z (wchar_t is unsigned short in this build); bound by 0x0041E6D3.
// Form: the inline function of fable_string.h; retail keeps one copy out of line and expands it elsewhere.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ_HELPER
#include "fable_string.h"

namespace {
// Fidelity: scaffolding, not retail: never called, makes the compiler emit the copy.
bool (__fastcall *EmitStringsAreEqual())(const unsigned short*, const unsigned short*) { return &GFStringsAreEqual; }
}
