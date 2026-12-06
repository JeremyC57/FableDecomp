// CNymphDef::Alloc() -- the def factory: new CNymphDef (operator new 0x00BFEA1A, 0x50 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CNymphDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D93A0, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CNymphDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123DE3C
//   (RTTI .?AVCNymphDef@@ : CSubDefClassBase); push 0x50 = sizeof(CNymphDef) (header assert).
// Shape: `return new CNymphDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CNymphDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CNymphDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CNymphDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CNYMPHDEF_ALLOC
#define FABLE_RETAIL_CNYMPHDEF_DEF_VIRTUALS
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#include "fable_string.h"
#include "engine/CNymphDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CNymphDef::Alloc()
{
    return new CNymphDef;
}