// CSnowTrollDef::Alloc() -- the def factory: new CSnowTrollDef (operator new 0x00BFEA1A, 0x60 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CSnowTrollDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00450025, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSnowTrollDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01232A1C
//   (RTTI .?AVCSnowTrollDef@@ : CSubDefClassBase); push 0x60 = sizeof(CSnowTrollDef) (header assert).
// Shape: `return new CSnowTrollDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CSnowTrollDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CSnowTrollDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CSnowTrollDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CSNOWTROLLDEF_ALLOC
#define FABLE_RETAIL_CSNOWTROLLDEF_COPY_DECLS
#define FABLE_RETAIL_CSNOWTROLLDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CSNOWTROLLDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CSnowTrollDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CSnowTrollDef::Alloc()
{
    return new CSnowTrollDef;
}