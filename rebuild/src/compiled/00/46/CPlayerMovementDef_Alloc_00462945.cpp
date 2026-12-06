// CPlayerMovementDef::Alloc() -- the def factory: new CPlayerMovementDef (operator new 0x00BFEA1A, 0x7C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CPlayerMovementDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00462945, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CPlayerMovementDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123505C
//   (RTTI .?AVCPlayerMovementDef@@ : CParentDefClassBase); push 0x7C = sizeof(CPlayerMovementDef) (header assert).
// Shape: `return new CPlayerMovementDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CPlayerMovementDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CPlayerMovementDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CPlayerMovementDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYERMOVEMENTDEF_ALLOC
#define FABLE_RETAIL_CPLAYERMOVEMENTDEF_COPY_DECLS
#define FABLE_RETAIL_CPLAYERMOVEMENTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CPLAYERMOVEMENTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CPlayerMovementDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CPlayerMovementDef::Alloc()
{
    return new CPlayerMovementDef;
}