// CInventoryDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CInventoryDef, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCInventoryDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004554AA; slot 0 of vftable 0x01233404 (??_7CInventoryDef@@6B@, stored by the landed constructor
//   0x004550AC). Identity: retail RTTI .?AVCInventoryDef@@ plus Ego_r.pdb / FableWin.pdb ??1CInventoryDef@@UAE@XZ (0x004554C6, the callee).
//   Was ?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z calling the stand-in ?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z.
// TU (Option S, NF571 2026-12-01; the NF422 / NF424 thin-row pattern): VC7.1 emits ??_GCInventoryDef@@UAEPAXI@Z as a pick-any COMDAT beside
//   the vtable, only in a TU whose code stores the vptr; 0x004554C6 CInventoryDef::~CInventoryDef (probe), so this function is
//   produced by that translation unit, included below with no code of its own.
#include "../src/compiled/00/45/CPatchTesselationEdgeStrip_CPatchTesselationEdgeStrip_004554c6.cpp"
