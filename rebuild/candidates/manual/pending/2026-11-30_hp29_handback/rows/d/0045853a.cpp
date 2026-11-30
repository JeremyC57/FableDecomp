// CObjectFamilyDef::GetSizeofClass() -- the def's size: returns sizeof(CObjectFamilyDef) = 0x48
// Leaf: ?GetSizeofClass@CObjectFamilyDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045853A, 6 bytes (`mov eax,48h ; ret`), virtual thiscall.
// Identity (HP29, 2026-11-30, SLOT_PDB_CLASSES header_lane; T3 nf324): FableWin.pdb ?GetSizeofClass@CObjectFamilyDef@@UAEKXZ (one PDB name set);
//   retail ??_7CObjectFamilyDef@@6B@ 0x01234A84 slot 20 = 0x0045853A (rtti-vtables-full.tsv; CDefClassBase slot 20 GetSizeofClass,
//   engine/CDefClassBase.h), the slot the landed ctor 0x0045851D's object emits under this spelling. Was the free __fastcall stand-in
//   ?CObjectFamilyDef_GetSizeofClass@@YIHXZ. The 0x00431E30 (CFrontEndDef) form.
// Layout: engine/CObjectFamilyDef.h (sizeof 0x48: CParentDefClassBase, Objects vector), as the landed 0x0046C294.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS
#include "engine/CObjectFamilyDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
unsigned long CObjectFamilyDef::GetSizeofClass() { return sizeof(CObjectFamilyDef); }
