// CMemoryDataOutputStream::`scalar deleting destructor'(unsigned int) -- ~CMemoryDataOutputStream inlined (free the data buffer, NewLine, the CDataStream vtable store and the root base destructor), flag-tested delete
// Leaf: ??_GCMemoryDataOutputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009973C0, 68 bytes, thiscall, `ret 4`; free 0x00BFEA14, ~CCharString 0x0099EAE0, ~CBaseClassNonCopyable 0x0099A300,
//   operator delete 0x00BFE9BC; slot 0 of vtable 0x0129A788.
// Identity: Ego_r.pdb ??_GCMemoryDataOutputStream@@UAEPAXI@Z (lib_data_stream.obj Release proc 120) and FableWin.pdb the same (Debug proc 109).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which emits it pick-any through the CMemoryDataOutputStream vtable that proc 92 stores, with proc 93 inlined. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
