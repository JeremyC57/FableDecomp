// CDecapitationDef::Alloc() -- the def factory: new CDecapitationDef (operator new 0x00BFEA1A, 0x30 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CDecapitationDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D9047, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CDecapitationDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123D5E4
//   (RTTI .?AVCDecapitationDef@@ : CSubDefClassBase); push 0x30 = sizeof(CDecapitationDef) (header assert).
// Shape: `return new CDecapitationDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CDecapitationDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CDecapitationDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CDecapitationDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDECAPITATIONDEF_ALLOC
#define FABLE_RETAIL_CDECAPITATIONDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CDecapitationDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CDecapitationDef::Alloc()
{
    return new CDecapitationDef;
}