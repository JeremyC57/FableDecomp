// CMemoryDataOutputStream::CMemoryDataOutputStream() -- CDataOutputStream() inlined, this class's vtable, then the empty Data array and CurrentPosition zeroed
// Leaf: ??0CMemoryDataOutputStream@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996AF0, 53 bytes; callees CBaseClassNonCopyable() 0x0099A2F0, CCharString(const char*, long) 0x0099EBF0; vtables
//   0x0129A6E0 (CDataOutputStream, stored before the string ctor) and 0x0129A788 (CMemoryDataOutputStream).
// Identity: Ego_r.pdb and FableWin.pdb ??0CMemoryDataOutputStream@@QAE@XZ, lib_data_stream.obj Release proc 92 / Debug proc 108.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 92 (engine/CMemoryDataOutputStream.h retail branch). Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
