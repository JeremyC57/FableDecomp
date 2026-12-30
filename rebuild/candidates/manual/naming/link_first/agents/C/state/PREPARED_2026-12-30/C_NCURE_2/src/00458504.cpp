// CAttackPatternDef::~CAttackPatternDef() -- the compiler-generated destructor: the vector at +0x3C (AttackPattern) frees its storage, then the out-of-line ~CParentDefClassBase
// Leaf: ??1CAttackPatternDef@@UAE@XZ
// Retail: Fable.exe @ 0x00458504. Identity: its only caller is the scalar deleting destructor 0x004584E8 in slot 0 of vtable 0x01234A1C,
//   RTTI .?AVCAttackPatternDef@@ : CParentDefClassBase; Ego_r.pdb / FableWin.pdb ??1CAttackPatternDef@@UAE@XZ.
//   Was CTCInventoryItem::OnDie, a row-local stand-in.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CAttackPatternDef compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ).
// Unit: thin row of 0x004611C0, CAttackPatternDef::Alloc: VC7.1 writes this function there, with the constructor that Alloc calls.
#include "../src/compiled/00/46/CAttackPatternDef_Alloc_004611c0.cpp"
