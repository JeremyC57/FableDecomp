// CWideString::AllocStringData(const wchar_t* str, long no_chars) -- a new text block with one owner; no_chars -1 means up to the zero
// Leaf: ?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099B3C0, 121 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 598-615.
// Callees: operator new 0x00BFEA1A, basic_string::_M_range_initialize 0x0099C670.
// The PDBs have a second AllocStringData, for a length alone (584-594), 0x0099B380 in Fable.exe.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
