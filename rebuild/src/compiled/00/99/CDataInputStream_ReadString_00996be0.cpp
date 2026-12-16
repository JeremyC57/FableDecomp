// CDataInputStream::ReadString(unsigned long length) -- read `length` bytes into a stack memory output stream, NUL-terminate it, and return its contents as a CCharString
// Leaf: ?ReadString@CDataInputStream@@QAE?AVCCharString@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996BE0, 219 bytes (+ int3 padding), `ret 8` (hidden result, length).
// Identity: Ego_r.pdb and FableWin.pdb ?ReadString@CDataInputStream@@QAE?AVCCharString@@K@Z, lib_data_stream.obj Release proc 111 / Debug proc 18.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 111 after the five lib_data_stream functions it inlines (procs 14, 16, 92, 93, 94). Its call to
//   0x009964E0 now binds the PDB ?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z (Ego_r proc 105); the row-local model bound
//   the made-up ?ReadWithChunking@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
