// CPerceivedThingDef::Alloc() -- the def factory: new CPerceivedThingDef (operator new 0x00BFEA1A, 0x50 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CPerceivedThingDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D7EB6, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CPerceivedThingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123AA9C
//   (RTTI .?AVCPerceivedThingDef@@ : CSubDefClassBase); push 0x50 = sizeof(CPerceivedThingDef) (header assert).
// Shape: `return new CPerceivedThingDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CPerceivedThingDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CPerceivedThingDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CPerceivedThingDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERCEIVEDTHINGDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_HEARING
#include "fable_string.h"
#include "engine/CPerceivedThingDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CPerceivedThingDef::Alloc()
{
    return new CPerceivedThingDef;
}