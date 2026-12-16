// CMemoryDataOutputStream::PeekData() -- pointer to the bytes written so far: the first element of the Data array, or the array object itself while it is empty
// Leaf: ?PeekData@CMemoryDataOutputStream@@QBEPBXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00995E70, 15 bytes, thiscall, plain `ret` (CArray<char>::GetAsCArray() const inlined).
// Identity: Ego_r.pdb and FableWin.pdb ?PeekData@CMemoryDataOutputStream@@QBEPBXXZ, lib_data_stream.obj Release proc 94 / Debug proc 118.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 94. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
