// CDoorDef::Alloc() -- the def factory: new CDoorDef (operator new 0x00BFEA1A, 0x3C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CDoorDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D7BE7, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CDoorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123A714
//   (RTTI .?AVCDoorDef@@ : CSubDefClassBase); push 0x3C = sizeof(CDoorDef) (header assert).
// Shape: `return new CDoorDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CDoorDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CDoorDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CDoorDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDOORDEF
#define FABLE_RETAIL_CDOORDEF_ALLOC
#define FABLE_RETAIL_CDOORDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CDOORDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CDoorDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CDoorDef::Alloc()
{
    return new CDoorDef;
}