// CTCLight::`scalar deleting destructor'(unsigned int flags) -- the compiler's own function of the class: the destructor 0x00640F80, then operator delete when bit 0 of flags is set
// Leaf: ??_GCTCLight@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00642670, 30 bytes, thiscall, `ret 4`; slot 0 of the class table 0x0125A194.
// Name: Ego_r.pdb and FableWin.pdb.
// TU: VC7.1 emits the function as a pick-any COMDAT beside the class table, and the destructor 0x00640F80 stores the table; that file is included with no code of its own.
#include "../src/compiled/00/64/CTCLight_CTCLight_00640f80.cpp"
