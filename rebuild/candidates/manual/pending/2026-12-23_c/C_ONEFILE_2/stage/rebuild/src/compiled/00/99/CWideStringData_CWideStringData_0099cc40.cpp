// CWideStringData::CWideStringData(const wchar_t* text, long length) -- a block with the first `length` letters of the text and one owner
// Leaf: ??0CWideStringData@@QAE@PBGJ@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099CC40, 51 bytes. Name: FableWin.pdb and Ego_d.pdb; lib_wide_string.hpp 54, inline in the class. Nothing in Fable.exe calls this copy:
//   AllocStringData 0x0099B3C0 expands the constructor.
// Callee: basic_string<unsigned short>::_M_range_initialize 0x0099C670.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
