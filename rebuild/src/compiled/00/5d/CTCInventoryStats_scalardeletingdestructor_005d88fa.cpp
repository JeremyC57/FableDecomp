// CTCInventoryStats::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CTCInventoryStats 0x005CD2FE, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCInventoryStats@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D88FA, 28 bytes, thiscall, `ret 4`; slot 0 of the primary vftable 0x01254ADC
//   (??_7CTCInventoryStats@@6BCTCInventoryBase@NInventory@@@, RTTI .?AVCTCInventoryStats@@).
// Name (DEF48, T3 nf334 / PRIORITY def48): FableWin.pdb ??_GCTCInventoryStats@@UAEPAXI@Z (one PDB); Ego_r.pdb ??_ECTCInventoryStats@@UAEPAXI@Z,
//   the vftable slot spelling. Was the made-up free function ?CTCInventoryStats_ScalarDeletingDestructor@@YIPAXPAXHI@Z.
// Callees: CTCInventoryStats::~CTCInventoryStats 0x005CD2FE (??1CTCInventoryStats@@UAE@XZ, landed), operator delete 0x00BFE9BC.
// TU: VC7.1 emits ??_GCTCInventoryStats@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The
//   landed ctor 0x005CD2A6 ??0CTCInventoryStats@@QAE@AAVCThing@@@Z stores vftables 0x01254ADC / 0x01254AC4, so this function is produced by
//   that translation unit, included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, NF422 ctor-owned
//   units; precedents 0x00453BA8 / 0x0044F65A). The nf88 copy-constructor helper is not available: CTCInventoryStats is not copyable
//   (CTCBase : CBaseClassNonCopyable).
#include "../src/compiled/00/5c/CTCInventoryStats_CTCInventoryStats_005cd2a6.cpp"
