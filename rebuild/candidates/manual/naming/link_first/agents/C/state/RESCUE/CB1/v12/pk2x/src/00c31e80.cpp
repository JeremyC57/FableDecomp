// IDataStream::~IDataStream() -- nothing to release: puts the class table back
// Leaf: ??1IDataStream@@UAE@XZ
// Flags: /EHsc
// Naming (kit C_PKTABLES_2, 2026-12-25): the self was ??1T@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31E80, 7 bytes. Unwind action of the constructor 0x00C31F60.
// Table (kit C_PKTABLES_2): 0x012B4E00 has two slots, 0 pure (0x00BFEA08) and 1 the deleting destructor 0x00C31E90; the class comes from libpk/IDataStream.h now.
// Fidelity: scaffolding, not retail: this call, not expanded, makes the compiler write the inline destructor as a function.
// Thin row: the destructor is defined in the file of 0x00C31F60, included below; no code of its own.
#include "../src/compiled/00/c3/CMemoryStream_CMemoryStream_00c31f60.cpp"
