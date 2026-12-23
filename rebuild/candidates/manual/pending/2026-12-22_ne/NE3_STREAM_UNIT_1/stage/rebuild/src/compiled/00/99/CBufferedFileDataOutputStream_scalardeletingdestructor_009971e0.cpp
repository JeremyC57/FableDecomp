// CBufferedFileDataOutputStream::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: ??_GCBufferedFileDataOutputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009971E0, 30 bytes, thiscall, `ret 4`; slot 0 of vtable 0x0129A710.
// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 118 (30 bytes) / Debug proc 84.
// Callees: CBufferedFileDataOutputStream::~CBufferedFileDataOutputStream 0x009947A0 (??1CBufferedFileDataOutputStream@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: Option S thin row of 0x00993B50, the lib_data_stream unit, which emits it pick-any through the vtable that the constructor 0x009944A0 stores. Kit
//   NE3_STREAM_UNIT_1 retires the empty stand-in constructor that emitted the table here. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
