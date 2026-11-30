// CThingBaseDef::GetSizeofClass() -- the def's size: returns sizeof(CThingBaseDef) = 0x70
// Leaf: ?GetSizeofClass@CThingBaseDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677350, 6 bytes (`mov eax,70h ; ret`), virtual thiscall.
// Identity (HP29, 2026-11-30, SLOT_PDB_CLASSES header_lane; T3 nf324): FableWin.pdb ?GetSizeofClass@CThingBaseDef@@UAEKXZ (one PDB name set);
//   retail ??_7CThingBaseDef@@6B@ 0x0125B664 slot 20 = 0x00677350 (rtti-vtables-full.tsv; CDefClassBase slot 20 GetSizeofClass,
//   engine/CDefClassBase.h), the slot the landed 0x006772D0's object emits under this spelling. Was the free __fastcall stand-in
//   ?CThingBaseDef_GetSizeofClass@@YIHXZ. The 0x00431E30 (CFrontEndDef) form.
// Layout: engine/CThingBaseDef.h, retail member branch (FABLE_RETAIL_CTHINGBASEDEF; sizeof 0x70 asserted).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#include "engine/CThingBaseDef.h"
unsigned long CThingBaseDef::GetSizeofClass() { return sizeof(CThingBaseDef); }
