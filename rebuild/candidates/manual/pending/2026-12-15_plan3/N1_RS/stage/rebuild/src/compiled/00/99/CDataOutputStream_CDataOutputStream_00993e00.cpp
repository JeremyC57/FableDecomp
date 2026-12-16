// CDataOutputStream::CDataOutputStream() -- CDataStream() inlined (CBaseClassNonCopyable(), its dead vtable store dropped), own vtable, then the NewLine string member built from the "\r\n" literal
// Leaf: ??0CDataOutputStream@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993E00, 33 bytes; callees CBaseClassNonCopyable() 0x0099A2F0, CCharString(const char*, long) 0x0099EBF0 (literal 0x012397F8, -1);
//   vtable 0x0129A6E0 = CDataOutputStream (rtti-vtables.tsv).
// Identity: Ego_r.pdb and FableWin.pdb ??0CDataOutputStream@@QAE@XZ, lib_data_stream.obj Release proc 14 (33 bytes) / Debug proc 34.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 14 (engine/CDataOutputStream.h FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR). Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
