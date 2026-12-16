// CDataInputStream::`scalar deleting destructor'(unsigned int) -- the implicit ~CDataInputStream (= ~CDataStream) inlined, then operator delete on bit 0
// Leaf: ??_GCDataInputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996ED0, 36 bytes; slot 0 of the CDataInputStream vtable 0x0129A6B0 (its only retail reference).
// Identity: two spellings of one alias pair: Ego_r.pdb (Release procs 113 / 114, folded with 0x00996EA0) and FableWin.pdb (Debug proc 5) spell the
//   vftable-slot alias ??_ECDataInputStream@@UAEPAXI@Z, Ego_d spells ??_GCDataInputStream@@UAEPAXI@Z. The landed precedent (GOTCHAS NF424 /
//   504: ??_E / ??_G are one address's alias pair, and retail's deleting destructor is the scalar ??_G; e.g. 0x00996F30 ??_GCFileDataOutputStream,
//   FableWin ??_E proc 77) takes the ??_G leaf. Kit N1_DIS respelt it from ??_GCDataStream@@UAEPAXI@Z, which named the other class
//   (T3 route4-identity: the RTTI placement puts this body in the CDataInputStream table).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which emits it as the pick-any COMDAT retail kept here; the row's MakeOne scaffolding is gone. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
