// CThingBaseDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CThingBaseDef
//   expanded inline (~CThingComponentSet 0x00450BA0 on the Components member at +0x39, then ~CParentDefClassBase 0x00430300), then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCThingBaseDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677360, 38 bytes (+ int3 padding to 40), thiscall, `ret 4`; slot 0 of vftable ??_7CThingBaseDef@@6B@ 0x0125B664.
// Name (agent DEF13, 2026-12-06, PRIORITY def14): Ego_r.pdb ??_GCThingBaseDef@@UAEPAXI@Z (one PDB set: proven; FableWin.pdb names the slot's
//   ??_ECThingBaseDef@@UAEPAXI@Z, VC7.1's weak alias of ??_G) and the retail RTTI vftable placement. Was the free stand-in
//   ?CThingBaseDef_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z over a qualified ~CThingComponentSet / ~CParentDefClassBase call pair.
// Model: Option S thin row (the 0x004303F0 pattern): the landed owner 0x006772D0 (??0CThingBaseDef@@QAE@XZ, engine/CThingBaseDef.h over
//   CParentDefClassBase.h; ~CThingBaseDef compiler-generated in both PDBs) stores the vptr, so its TU emits ??_7CThingBaseDef@@6B@ and this slot-0
//   ??_G as a pick-any COMDAT, already in retail's 38-byte form (byte compare 0 diffs; the owner is unchanged).
#include "../src/compiled/00/67/CThingBaseDef_CThingBaseDef_006772d0.cpp"
