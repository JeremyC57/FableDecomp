// CTCActionUseBuyOrSteal::`scalar deleting destructor'(unsigned int) -- the destructor of the class in line (class table, RemoveFromGlobalTCs, ~PPerformer, the def release, ~CTCBase as a call), then operator delete when bit 0 of the flag is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072A730, length 75 bytes, slot 0 of the class table 0x0126679C (rtti-vtables.tsv).
// Leaf: ??_GCTCActionUseBuyOrSteal@@UAEPAXI@Z
// Callees: CTCBase::RemoveFromGlobalTCs @ 0x00686DF0, CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10,
// CTCBase::~CTCBase @ 0x00686830, operator delete @ 0x00BFE9BC.
// TU: VC7.1 writes the function beside the class table. The file of the constructor 0x0072A630 stores the table and holds the destructor 0x0072A680; that file is
//   included with no code of its own.
#include "../src/compiled/00/72/CTCActionUseBuyOrSteal_CTCActionUseBuyOrSteal_0072a630.cpp"
