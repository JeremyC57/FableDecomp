// CDataStream::~CDataStream() -- puts back the CDataStream vtable and chains to the base destructor
// Leaf: ??1CDataStream@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993B10, 11 bytes: mov [ecx],0x0129A69C (CDataStream's vtable) ; jmp 0x0099A300 (~CBaseClassNonCopyable).
// Identity: Ego_r.pdb and FableWin.pdb ??1CDataStream@@UAE@XZ, lib_data_stream.obj Release proc 2 (11 bytes) / Debug proc 3; user-written (the two
//   PDBs list it among the unit's own functions). Unchanged spelling; kit N1_DIS moved the body from a row-local model into the unit.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which defines it out of line as proc 2. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
