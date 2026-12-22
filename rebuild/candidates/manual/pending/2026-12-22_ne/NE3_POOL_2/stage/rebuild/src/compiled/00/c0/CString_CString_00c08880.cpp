// CString::CString() -- MFC-style default constructor: point m_pchData at the shared empty string (_afxPchNil)
// Leaf: ??0CString@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08880, 11 bytes, thiscall, returns this.
// Identity (probable): the MFC Init() body `m_pchData = afxEmptyString`, here the libpk nil pointer _afxPchNil (0x0139C900,
//   the same global the landed CAutoMapEntry 0x00C3BAA0 / 0x00C3BAF0 constructors store); `__ehvec_ctor` arrays pair it with
//   ~CString 0x00C0BA40 (landed). Label correction: the catalog's "Object_SetVtable" reads a data pointer, not a vtable.
// Shape (NE3, 2026-12-22): MFC defines this constructor inline (afx.inl), and libpk's other functions expand it in place. This address is the
//   linker's one copy of the inline function, so the row takes it from engine/CString.h, where it is a pick-any function, not a second definition.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

namespace {
void EmitDefaultConstructor()
{
    CString text;
}
}
// Fidelity: the helper above is scaffolding, not retail: it constructs a string, so that VC7.1 emits the inline constructor as a pick-any COMDAT. Never called.
