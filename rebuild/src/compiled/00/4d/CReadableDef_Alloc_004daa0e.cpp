// CReadableDef::Alloc() -- the def factory: new CReadableDef (operator new 0x00BFEA1A, 0x26 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CReadableDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004DAA0E, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CReadableDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123E9F4
//   (RTTI .?AVCReadableDef@@ : CSubDefClassBase); push 0x26 = sizeof(CReadableDef) (header assert).
// Shape: `return new CReadableDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CReadableDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CReadableDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CReadableDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREADABLEDEF_ALLOC
#define FABLE_RETAIL_CREADABLEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#include "fable_string.h"
#include "engine/CReadableDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CReadableDef::Alloc()
{
    return new CReadableDef;
}