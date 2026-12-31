// CTCNoise::`scalar deleting destructor'(unsigned int) -- destroy, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCTCNoise@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00749A50, 65 bytes.
// TU: VC7.1 writes ??_GCTCNoise@@UAEPAXI@Z as a pick-any COMDAT beside the class table in the landed row 0x00749810 (the constructor), whose
//   unit is included below with no code of its own (the Option S thin home). Callees: ~CTCNoise 0x00749A70, operator delete 0x00BFE9BC.
#include "../src/compiled/00/74/CTCNoise_CTCNoise_00749810.cpp"
