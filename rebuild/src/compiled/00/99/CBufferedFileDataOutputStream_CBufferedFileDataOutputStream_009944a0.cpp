// CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize) -- the stream base with its line end, the file, a fresh buffer, positions from the file's own position
// Leaf: ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009944A0, length 90 bytes (+ int3 padding).
// Identity: Ego_r.pdb and FableWin.pdb ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z, lib_data_stream.obj Release proc 47 (92 bytes) / Debug proc 83.
// Callees: CBaseClassNonCopyable() 0x0099A2F0, CCharString(const char*, long) 0x0099EBF0 for the line end NewLine at +0x04 (the text at 0x012397F8 is
//   CR LF, length -1), operator new[] 0x00BFEB22, CAFile::GetPosition (virtual slot 7, +0x1c) on the file.
// Vtables: 0x0129A6E0 CDataOutputStream (base, stored before NewLine is built), 0x0129A710 CBufferedFileDataOutputStream.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit, which defines it
//   out of line as proc 47 (engine/CBufferedFileDataOutputStream.h FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR). Kit NE3_STREAM_UNIT_1 moved the
//   body from a row-local model into the unit. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
