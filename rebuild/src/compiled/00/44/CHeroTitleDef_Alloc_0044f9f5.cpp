// CHeroTitleDef::Alloc() -- the def factory: new CHeroTitleDef (operator new 0x00BFEA1A, 0x50 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CHeroTitleDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044F9F5, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CHeroTitleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123234C
//   (RTTI .?AVCHeroTitleDef@@ : CSubDefClassBase); push 0x50 = sizeof(CHeroTitleDef) (header assert).
// Shape: `return new CHeroTitleDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CHeroTitleDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CHeroTitleDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CHeroTitleDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHEROTITLEDEF_ALLOC
#define FABLE_RETAIL_CHEROTITLEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHEROTITLEDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CHeroTitleDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CHeroTitleDef::Alloc()
{
    return new CHeroTitleDef;
}