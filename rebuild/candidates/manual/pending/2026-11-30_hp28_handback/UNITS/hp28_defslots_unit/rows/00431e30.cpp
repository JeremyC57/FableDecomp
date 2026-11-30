// CFrontEndDef::GetSizeofClass() -- the def's size: returns sizeof(CFrontEndDef) = 0x54
// Leaf: ?GetSizeofClass@CFrontEndDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431E30, 6 bytes (`mov eax,54h ; ret`), virtual thiscall.
// Identity (HP28, 2026-11-30, NF520 SLOT_QUEUE header_lane): FableWin.pdb ?GetSizeofClass@CFrontEndDef@@UAEKXZ (one PDB name set); retail
//   ??_7CFrontEndDef@@6B@ 0x01230FBC slot 20 = 0x00431E30 (rtti-vtables-full.tsv; CDefClassBase slot 20 GetSizeofClass, engine/CDefClassBase.h),
//   the slot the landed ??_GCFrontEndDef 0x00431E40's object binds under this spelling (SLOT_QUEUE witness 0x00431E40). Was the stand-in
//   ?GetSizeofClass@CFrontEndDef@@QAEHXZ on a one-line local struct.
// Layout: engine/CFrontEndDef.h (sizeof 0x54: CParentDefClassBase 0x3c, vAttractModeMovie +0x3c, three graphics +0x48..+0x50).
#define FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS
#include "engine/CFrontEndDef.h"
unsigned long CFrontEndDef::GetSizeofClass() { return sizeof(CFrontEndDef); }
