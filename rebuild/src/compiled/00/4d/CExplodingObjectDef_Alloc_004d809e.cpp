// CExplodingObjectDef::Alloc() -- the def factory: new CExplodingObjectDef (operator new 0x00BFEA1A, 0x34 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CExplodingObjectDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D809E, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CExplodingObjectDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123AD7C
//   (RTTI .?AVCExplodingObjectDef@@ : CSubDefClassBase); push 0x34 = sizeof(CExplodingObjectDef) (header assert).
// Shape: `return new CExplodingObjectDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CExplodingObjectDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CExplodingObjectDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CExplodingObjectDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPLODINGOBJECTDEF_ALLOC
#define FABLE_RETAIL_CEXPLODINGOBJECTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CEXPLODINGOBJECTDEF_RTTI_DECLS
#define FABLE_RETAIL_EXPLODING_OBJECT_DEF
#include "fable_string.h"
#include "engine/CExplodingObjectDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CExplodingObjectDef::Alloc()
{
    return new CExplodingObjectDef;
}