// CCameraManagerSetDef::Alloc() -- the def factory: new CCameraManagerSetDef (operator new 0x00BFEA1A, 0x4C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CCameraManagerSetDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045D5AA, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CCameraManagerSetDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01233C4C
//   (RTTI .?AVCCameraManagerSetDef@@ : CParentDefClassBase); push 0x4C = sizeof(CCameraManagerSetDef) (header assert).
// Shape: `return new CCameraManagerSetDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CCameraManagerSetDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CCameraManagerSetDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CCameraManagerSetDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMANAGERSETDEF_ALLOC
#include "fable_string.h"
#include "engine/CCameraManagerSetDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CCameraManagerSetDef::Alloc()
{
    return new CCameraManagerSetDef;
}