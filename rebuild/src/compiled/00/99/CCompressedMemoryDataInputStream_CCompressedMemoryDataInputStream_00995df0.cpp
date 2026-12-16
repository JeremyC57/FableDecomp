// CCompressedMemoryDataInputStream::~CCompressedMemoryDataInputStream() -- own vtable, delete[] the buffer, delete the owned compressor, then the inlined empty ~CDataStream and the ~CBaseClassNonCopyable tail
// Leaf: ??1CCompressedMemoryDataInputStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00995DF0, 52 bytes. Callees: operator delete[] 0x00BFEB1C, the compressor's deleting destructor through vtable
//   slot 0 (flag 1), ~CBaseClassNonCopyable 0x0099A300 (tail jump). Vtables 0x0129A758 (stored first) and 0x0129A69C (CDataStream).
// Identity: Ego_r.pdb and FableWin.pdb ??1CCompressedMemoryDataInputStream@@UAE@XZ (public virtual), lib_data_stream.obj Release proc 88 / Debug
//   proc 101. Kit N1_DIS respelt it from ??1CCompressedMemoryDataInputStream_Retail@@QAE@XZ (a row-local non-virtual model).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which defines it out of line as proc 88 (FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_CTOR; the scoped_ptr destructor inline through
//   FABLE_RETAIL_SCOPED_PTR_RESET's checked_delete). Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
