// dynamic initializer for CWideString::NullString -- make the empty string and register its destructor for the end of the program
// Leaf: _$E1
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x01223DA0, 27 bytes. Name: Ego_r.pdb and FableWin.pdb; lib_wide_string.cpp 18.
// Callees: CWideString(const wchar_t*) 0x0099B6B0, atexit 0x004012BC.
// The compiler writes the function for the definition of NullString 0x013BCA24.
// The function stands in the file of the constructor 0x0099AED0, which is included here and has all of the text.
#include "../src/compiled/00/99/CWideString_CWideString_0099aed0.cpp"
