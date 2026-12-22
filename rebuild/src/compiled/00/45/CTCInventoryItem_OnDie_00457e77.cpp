// CSpecialAbilitiesBurntEffectDef::~CSpecialAbilitiesBurntEffectDef() -- the compiler-generated destructor: the vector at +0x48 (Color) frees its storage, then the out-of-line ~CParentDefClassBase
// Leaf: ??1CSpecialAbilitiesBurntEffectDef@@UAE@XZ
// Retail: Fable.exe @ 0x00457E77. Identity: its only caller is the scalar deleting destructor 0x00457E5B in slot 0 of vtable 0x012346DC,
//   RTTI .?AVCSpecialAbilitiesBurntEffectDef@@ : CParentDefClassBase; Ego_r.pdb / FableWin.pdb ??1CSpecialAbilitiesBurntEffectDef@@UAE@XZ.
//   Was CTCInventoryItem::OnDie, a row-local stand-in.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CSpecialAbilitiesBurntEffectDef compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ).
// Layout: Ego_r.pdb members at the retail offsets, the shared model in engine/CTCBurntEffect.h.
// TU: VC7.1 emits the implicit destructor for the vftable's deleting destructor, in the unit of the constructor 0x00457E3A, included below with no code of its own (Option S).
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
#include "../src/compiled/00/45/CSpecialAbilitiesBurntEffectDef_CSpecialAbilitiesBurntEffectDef_00457e3a.cpp"
