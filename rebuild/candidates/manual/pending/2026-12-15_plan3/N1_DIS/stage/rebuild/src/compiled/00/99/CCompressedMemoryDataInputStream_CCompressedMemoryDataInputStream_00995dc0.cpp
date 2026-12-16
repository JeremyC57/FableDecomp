// CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream() -- the inlined CDataInputStream() zeroes the stream state, own vtable, Buffer/BufferSize null and the scoped compressor pointer null
// Leaf: ??0CCompressedMemoryDataInputStream@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00995DC0, 44 bytes: CBaseClassNonCopyable() 0x0099A2F0, +0x04..+0x14 zeroed (CDataInputStream() 0x00993B20
//   inlined), Buffer +0x18 / BufferSize +0x1c, the vtable 0x0129A758, then the scoped_ptr +0x20.
// Identity: Ego_r.pdb and FableWin.pdb ??0CCompressedMemoryDataInputStream@@QAE@XZ, lib_data_stream.obj Release proc 87 (44 bytes) / Debug proc 99.
//   Kit N1_DIS respelt it from ??0CCompressedMemoryDataInputStream_Retail@@QAE@XZ (a row-local model whose CDataStream carried
//   CDataInputStream()'s body as a misnamed inline ctor, the 35-byte ??0CDataStream@@QAE@XZ copy). Alone it cannot inline CDataInputStream(),
//   which retail calls out of line from 8 other objects: only this TU defines it before proc 87.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which defines it out of line as proc 87 on engine/CCompressedMemoryDataInputStream.h (FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_CTOR). Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
