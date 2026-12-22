// CRequest_00c09110::`scalar deleting destructor'(unsigned int) -- compiler-generated: the empty virtual destructor puts back the class table 0x012B1AA0, then operator
//   delete when bit 0 of the flags is set
// Leaf: ??_GCRequest_00c09110@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09860, slot 1 of the class table 0x012B1AA0. Callees: operator delete 0x00BFE9BC.
// Name (NE3, 2026-12-22): the row had CVtable_012b1aa0, a second name for the same table; the landed libpk/CSoundSystemOwner.h, Process_00c172f0 0x00C172F0 and LoadBank
//   0x00C17260 call the class CRequest_00c09110. Descriptive: libpk has no PDB.
// Shape: CSoundSystem::ExtractMetaData 0x00C09110 keeps a request on its frame, so its file emits the table with this function; the row takes it from there.
#include "../src/compiled/00/c0/unattributed_Process00c09110_00c09110.cpp"
