// CCameraModeDef::Alloc() -- the def factory: new CCameraModeDef (operator new 0x00BFEA1A, 0xD8 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CCameraModeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045D4D9, 39 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CCameraModeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01233B7C
//   (RTTI .?AVCCameraModeDef@@ : CParentDefClassBase); push 0xD8 = sizeof(CCameraModeDef) (header assert).
// Shape: `return new CCameraModeDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CCameraModeDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CCameraModeDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CCameraModeDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_ALLOC
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CCAMERAMODEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CCameraModeDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CCameraModeDef::Alloc()
{
    return new CCameraModeDef;
}