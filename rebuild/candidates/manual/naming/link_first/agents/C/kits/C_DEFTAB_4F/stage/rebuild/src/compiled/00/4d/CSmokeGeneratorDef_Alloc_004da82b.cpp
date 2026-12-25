// CSmokeGeneratorDef::Alloc() -- the def factory: new CSmokeGeneratorDef (operator new 0x00BFEA1A, 0x30 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CSmokeGeneratorDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004DA82B, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSmokeGeneratorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123E924
//   (RTTI .?AVCSmokeGeneratorDef@@ : CSubDefClassBase); push 0x30 = sizeof(CSmokeGeneratorDef) (row assert).
// Shape: `return new CSmokeGeneratorDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CSmokeGeneratorDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CSmokeGeneratorDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CSmokeGeneratorDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: engine/CSmokeGeneratorDef.h, with the Ego_r.pdb members; sizeof asserted there against the push of Fable.exe.
// Overrides: both PDBs' CSmokeGeneratorDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004DD9DD (Ego_r.pdb + FableWin.pdb), Copy 0x004DFFF6 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004D7A5C (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSmokeGeneratorDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CSmokeGeneratorDef::Alloc()
{
    return new CSmokeGeneratorDef;
}
