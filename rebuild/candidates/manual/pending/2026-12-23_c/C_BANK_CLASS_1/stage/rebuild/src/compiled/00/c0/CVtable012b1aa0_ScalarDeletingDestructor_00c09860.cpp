// PKSerialiseCWriter::`scalar deleting destructor'(unsigned int) -- compiler-generated: the empty virtual destructor puts back the class table 0x012B1AA0, then operator
//   delete when bit 0 of the flags is set
// Leaf: ??_GPKSerialiseCWriter@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09860, slot 1 of the class table 0x012B1AA0. Callees: operator delete 0x00BFE9BC.
// Name: the class is the writer of libpk's serialise parser; ValidateWriter 0x00C31A70 returns it, and SerialiseBankMetaData 0x00C17820 makes the parser from it. Descriptive: libpk has no PDB.
// Shape: CSoundSystem::ExtractMetaData 0x00C09110 keeps a request on its frame, so its file emits the table with this function; the row takes it from there.
#include "../src/compiled/00/c0/unattributed_Process00c09110_00c09110.cpp"
