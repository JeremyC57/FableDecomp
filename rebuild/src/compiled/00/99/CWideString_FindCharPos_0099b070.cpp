// CWideString::FindCharPos(wchar_t ch) const -- the place of the first `ch` in the text, or -1
// Leaf: ?FindCharPos@CWideString@@QBEJG@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099B070, 72 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 287-296.
// Callees: wcschr 0x00BFED8E. Global: CWideString::NullChar 0x0129A8E0.
// GetAsCharArray is called twice in the source (lines 288 and 292 of FableWin.exe) and expanded both times.
// wchar_t: the PDBs have the built-in type (`_W`); the rebuild has the unsigned short of <stddef.h> (`G`).
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
