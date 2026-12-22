// CSpecialAbilitiesFireballSpellDef::~CSpecialAbilitiesFireballSpellDef() -- the compiler-generated destructor: the vector at +0x44 (StaminaCost) frees its storage, then the out-of-line ~CParentDefClassBase
// Leaf: ??1CSpecialAbilitiesFireballSpellDef@@UAE@XZ
// Retail: Fable.exe @ 0x00457B72. Identity: its only caller is the scalar deleting destructor 0x00457B56 in slot 0 of vtable 0x012345A4,
//   RTTI .?AVCSpecialAbilitiesFireballSpellDef@@ : CParentDefClassBase; Ego_r.pdb / FableWin.pdb ??1CSpecialAbilitiesFireballSpellDef@@UAE@XZ.
//   Was CTCInventoryItem::OnDie, a row-local stand-in.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CSpecialAbilitiesFireballSpellDef compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ).
// Layout: Ego_r.pdb members at the retail offsets, the shared model in engine/CSpecialAbilitiesFireballSpellDef.h.
// TU: VC7.1 emits the implicit destructor for the vftable's deleting destructor, in the unit of the constructor 0x00457B35, included below with no code of its own (Option S).
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
#include "../src/compiled/00/45/CSpecialAbilitiesFireballSpellDef_CSpecialAbilitiesFireballSpellDef_00457b35.cpp"
