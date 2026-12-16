// CDataStream::`scalar deleting destructor'(unsigned int) -- ~CDataStream inlined (vtable store, ~CBaseClassNonCopyable), then operator delete on bit 0
// Leaf: ??_GCDataStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00996EA0, 36 bytes; slot 0 of the CDataStream vtable 0x0129A69C (its only retail reference).
// Identity: FableWin.pdb ??_GCDataStream@@UAEPAXI@Z, lib_data_stream.obj Debug proc 2. Ego_r folds it with 0x00996ED0 (Release procs 113 / 114 at one
//   address, both spelt ??_ECDataInputStream@@UAEPAXI@Z, identical-code folding retail does not do); Ego_d has ??_ECDataStream@@UAEPAXI@Z,
//   the vftable-slot alias of the same body (GOTCHAS NF424: the retail deleting destructor is the scalar ??_G). Unchanged spelling.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which emits it as the pick-any COMDAT retail kept here (the out-of-line ~CDataStream above inlined); the row's MakeOne scaffolding is gone. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
