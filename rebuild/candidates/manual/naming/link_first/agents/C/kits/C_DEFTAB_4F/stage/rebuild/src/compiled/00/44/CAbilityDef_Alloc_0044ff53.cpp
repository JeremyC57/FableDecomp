// CAbilityDef::Alloc() -- the def factory: new CAbilityDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CAbilityDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044FF53, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CAbilityDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x012328E4
//   (RTTI .?AVCAbilityDef@@ : CSubDefClassBase); push 0x2C = sizeof(CAbilityDef) (row assert).
// Shape: `return new CAbilityDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CAbilityDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CAbilityDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CAbilityDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: engine/CAbilityDef.h, with the Ego_r.pdb member; sizeof asserted there against the push of Fable.exe.
// Overrides: both PDBs' CAbilityDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00452DF1 (Ego_r.pdb + FableWin.pdb), Copy 0x004540D3 (FableWin.pdb name set only: one PDB), GetSizeofClass 0x0044C627 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAbilityDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CAbilityDef::Alloc()
{
    return new CAbilityDef;
}
