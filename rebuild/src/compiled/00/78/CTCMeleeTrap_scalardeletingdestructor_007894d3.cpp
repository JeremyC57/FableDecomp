// CTCMeleeTrap::`scalar deleting destructor'(unsigned int flags) -- calls the destructor of the base directly (0x007891F8); the class has no destructor of its own in its source;
//   then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCMeleeTrap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007894D3, 28 bytes; slot 0 of the class table of CTCMeleeTrap.
// TU: VC7.1 writes the function beside the class table. The file of 0x00787DBC stores the table; that file is included with no code of its own.
#include "../src/compiled/00/78/CTCMeleeTrap_CTCMeleeTrap_00787dbc.cpp"
