// CDataOutputStream::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (NewLine, then the inline ~CDataStream and the root base), then free this when bit 0 of flags is set
// Leaf: ??_GCDataOutputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996F00, 46 bytes, thiscall, `ret 4`; ~CCharString 0x0099EAE0, the CDataStream vptr 0x0129A69C, ~CBaseClassNonCopyable
//   0x0099A300, operator delete 0x00BFE9BC; slot 0 of vtable 0x0129A6E0.
// Identity: Ego_r.pdb ??_GCDataOutputStream@@UAEPAXI@Z (lib_data_stream.obj Release proc 115, 46 bytes) and FableWin.pdb the same (Debug proc 35).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which emits it pick-any through the CDataOutputStream vtable that proc 14 stores. Kit N1_RS retires the never-called MakeStream_00996f00
//   (`new CDataOutputStream`) that emitted the table. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
