// CGuardDef::Alloc() -- the def factory: new CGuardDef (operator new 0x00BFEA1A, 0x50 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CGuardDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D89EC, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CGuardDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123C75C
//   (RTTI .?AVCGuardDef@@ : CSubDefClassBase); push 0x50 = sizeof(CGuardDef) (header assert).
// Shape: `return new CGuardDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CGuardDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CGuardDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CGuardDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGUARDDEF_ALLOC
#define FABLE_RETAIL_CGUARDDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CGuardDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CGuardDef::Alloc()
{
    return new CGuardDef;
}