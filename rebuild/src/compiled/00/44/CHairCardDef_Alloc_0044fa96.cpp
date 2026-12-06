// CHairCardDef::Alloc() -- the def factory: new CHairCardDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CHairCardDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044FA96, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CHairCardDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123241C
//   (RTTI .?AVCHairCardDef@@ : CSubDefClassBase); push 0x2C = sizeof(CHairCardDef) (header assert).
// Shape: `return new CHairCardDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CHairCardDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CHairCardDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CHairCardDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CHAIRCARDDEF_ALLOC
#define FABLE_RETAIL_CHAIRCARDDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHAIRCARDDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CHairCardDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CHairCardDef::Alloc()
{
    return new CHairCardDef;
}