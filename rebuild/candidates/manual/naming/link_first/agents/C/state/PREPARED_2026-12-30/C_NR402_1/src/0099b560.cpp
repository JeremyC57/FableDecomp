// CWideString::MakeOwnCopyOfData() -- copy the text when other strings share it
// Leaf: ?MakeOwnCopyOfData@CWideString@@IAEXXZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099B560, 128 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 517-529.
// Callees: operator new 0x00BFEA1A, basic_string::_M_range_initialize 0x0099C670, UnassignString 0x0099B4D0.
// AllocStringData is expanded.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
