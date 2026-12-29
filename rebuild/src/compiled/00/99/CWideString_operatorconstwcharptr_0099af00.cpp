// CWideString::operator const wchar_t*() const -- the text, or the empty text when the string has no block
// Leaf: ??BCWideString@@QBEPBGXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099AF00, 15 bytes. Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb; lib_wide_string.cpp 68-78. No callees.
// The PDBs list the operator, GetAsCharArray and Contains in this order, and Fable.exe has 0x0099AF00, the same code at 0x0099AF10, and Contains at 0x0099AF20.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
