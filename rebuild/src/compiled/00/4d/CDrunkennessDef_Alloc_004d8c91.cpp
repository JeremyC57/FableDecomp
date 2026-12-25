// CDrunkennessDef::Alloc() -- the def factory: new CDrunkennessDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CDrunkennessDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D8C91, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CDrunkennessDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123CB3C
//   (RTTI .?AVCDrunkennessDef@@ : CSubDefClassBase); push 0x2C = sizeof(CDrunkennessDef) (row assert).
// Shape: `return new CDrunkennessDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CDrunkennessDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CDrunkennessDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CDrunkennessDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: engine/CDrunkennessDef.h, with the Ego_r.pdb member; sizeof asserted there against the push of Fable.exe.
// Overrides: both PDBs' CDrunkennessDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004DC96F (Ego_r.pdb + FableWin.pdb), Copy 0x004E0F1B (FableWin.pdb name set only: one PDB), GetSizeofClass 0x004D52FA (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDRUNKENNESSDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CDrunkennessDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CDrunkennessDef::Alloc()
{
    return new CDrunkennessDef;
}
