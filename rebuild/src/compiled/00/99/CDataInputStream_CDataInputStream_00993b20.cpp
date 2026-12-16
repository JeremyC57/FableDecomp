// CDataInputStream::CDataInputStream() -- empty input stream: position, size, source pointer and chunk counters all zero
// Leaf: ??0CDataInputStream@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993B20, 35 bytes: CBaseClassNonCopyable() 0x0099A2F0, +0x04..+0x14 zeroed, then the CDataInputStream vtable
//   0x0129A6B0 (the inlined CDataStream() store is dead and dropped).
// Identity: Ego_r.pdb and FableWin.pdb ??0CDataInputStream@@QAE@XZ, lib_data_stream.obj Release proc 3 (35 bytes) / Debug proc 4. Unchanged spelling.
//   Kit N1_DIS dropped the row-wide #pragma optimize("s",on): the leaf compiles to the same 35 bytes in the unit under plain /O2, and the
//   pragma only shrank the unit's pick-any deleting destructors to 28 bytes (retail 0x00996EA0 / 0x00996ED0 are 36).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which defines it out of line as proc 3. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
