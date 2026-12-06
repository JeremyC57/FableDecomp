// CThingMultiArrowShotDef::Alloc() -- the def factory: new CThingMultiArrowShotDef (operator new 0x00BFEA1A, 0x54 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CThingMultiArrowShotDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00450B55, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CThingMultiArrowShotDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01232BBC
//   (RTTI .?AVCThingMultiArrowShotDef@@ : CSubDefClassBase); push 0x54 = sizeof(CThingMultiArrowShotDef) (header assert).
// Shape: `return new CThingMultiArrowShotDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CThingMultiArrowShotDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CThingMultiArrowShotDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CThingMultiArrowShotDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CTHINGMULTIARROWSHOTDEF_ALLOC
#define FABLE_RETAIL_CTHINGMULTIARROWSHOTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CTHINGMULTIARROWSHOTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CThingMultiArrowShotDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CThingMultiArrowShotDef::Alloc()
{
    return new CThingMultiArrowShotDef;
}