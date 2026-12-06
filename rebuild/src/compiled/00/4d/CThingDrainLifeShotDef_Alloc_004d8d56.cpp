// CThingDrainLifeShotDef::Alloc() -- the def factory: new CThingDrainLifeShotDef (operator new 0x00BFEA1A, 0x3C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CThingDrainLifeShotDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D8D56, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CThingDrainLifeShotDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123CCA4
//   (RTTI .?AVCThingDrainLifeShotDef@@ : CSubDefClassBase); push 0x3C = sizeof(CThingDrainLifeShotDef) (header assert).
// Shape: `return new CThingDrainLifeShotDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CThingDrainLifeShotDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CThingDrainLifeShotDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CThingDrainLifeShotDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGDRAINLIFESHOTDEF_ALLOC
#define FABLE_RETAIL_CTHINGDRAINLIFESHOTDEF_CLASS
#define FABLE_RETAIL_CTHINGDRAINLIFESHOTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CTHINGDRAINLIFESHOTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CThingDrainLifeShotDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CThingDrainLifeShotDef::Alloc()
{
    return new CThingDrainLifeShotDef;
}