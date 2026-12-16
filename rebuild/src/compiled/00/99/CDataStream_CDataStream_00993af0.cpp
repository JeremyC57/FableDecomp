// CDataStream::CDataStream() -- the protected base constructor: CBaseClassNonCopyable(), then the CDataStream vtable
// Leaf: ??0CDataStream@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993AF0, 18 bytes: push esi ; mov esi,ecx ; call 0x0099A2F0 (CBaseClassNonCopyable()) ;
//   mov [esi],0x0129A69C (CDataStream's vtable, rtti-vtables.tsv) ; mov eax,esi ; pop esi ; ret.
// Identity: Ego_r.pdb and FableWin.pdb ??0CDataStream@@IAE@XZ, lib_data_stream.obj proc 1 of both (Release 18 bytes). Kit N1_DIS respelt it
//   from ??0CDataStream@@QAE@XZ (a row-local model with a public ctor); the PDBs make it protected and user-declared.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit, which
//   defines this ctor out of line first (engine/CDataStream.h FABLE_RETAIL_CDATASTREAM_CTOR). Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
