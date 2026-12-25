// CTeleporterDef::Alloc() -- the def factory: new CTeleporterDef (operator new 0x00BFEA1A, 0x34 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CTeleporterDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D9152, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CTeleporterDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123D834
//   (RTTI .?AVCTeleporterDef@@ : CSubDefClassBase); push 0x34 = sizeof(CTeleporterDef) (row assert).
// Shape: `return new CTeleporterDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CTeleporterDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CTeleporterDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CTeleporterDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: engine/CTeleporterDef.h, with the Ego_r.pdb members; sizeof asserted there against the push of Fable.exe.
// Overrides: both PDBs' CTeleporterDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004DEF0F (Ego_r.pdb + FableWin.pdb), Copy 0x004E1315 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004D5CCF (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTeleporterDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CTeleporterDef::Alloc()
{
    return new CTeleporterDef;
}
