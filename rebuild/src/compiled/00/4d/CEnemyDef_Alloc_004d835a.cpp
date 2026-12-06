// CEnemyDef::Alloc() -- the def factory: new CEnemyDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CEnemyDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D835A, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CEnemyDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123B3F4
//   (RTTI .?AVCEnemyDef@@ : CSubDefClassBase); push 0x2C = sizeof(CEnemyDef) (header assert).
// Shape: `return new CEnemyDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CEnemyDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CEnemyDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CEnemyDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENEMYDEF
#define FABLE_RETAIL_CENEMYDEF_ALLOC
#define FABLE_RETAIL_CENEMYDEF_COPY_DECLS
#define FABLE_RETAIL_CENEMYDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CENEMYDEF_TRANSFER_DECL
#include "fable_string.h"
#include "engine/CEnemyDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CEnemyDef::Alloc()
{
    return new CEnemyDef;
}