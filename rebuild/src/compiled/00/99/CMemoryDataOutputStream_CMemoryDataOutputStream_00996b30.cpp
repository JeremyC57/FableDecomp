// CMemoryDataOutputStream::~CMemoryDataOutputStream() -- free the Data byte array, then the inlined base destructors: the NewLine string (the implicit ~CDataOutputStream) and ~CDataStream, chaining to ~CBaseClassNonCopyable
// Leaf: ??1CMemoryDataOutputStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996B30, 47 bytes, thiscall, tail `jmp` 0x0099A300; free 0x00BFEA14, ~CCharString 0x0099EAE0; vtables 0x0129A788 then
//   0x0129A69C (no 0x0129A6E0 store: CDataOutputStream's destructor is implicit).
// Identity: Ego_r.pdb and FableWin.pdb ??1CMemoryDataOutputStream@@UAE@XZ, lib_data_stream.obj Release proc 93 / Debug proc 110.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 93. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
