// dynamic atexit destructor for CWideString::NullString -- the text is given up and one string less is counted
// Leaf: _$E2
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0122A550, 78 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 18.
// Callees: free 0x00BFEA14, operator delete 0x00BFE9BC.
// The compiler writes the function for the definition of NullString 0x013BCA24. The destructor 0x0099B510 is expanded.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
