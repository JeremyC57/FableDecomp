// CSimBuildingDef::Alloc() -- the def factory: new CSimBuildingDef (operator new 0x00BFEA1A, 0x48 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CSimBuildingDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00462995, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSimBuildingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x012350C4
//   (RTTI .?AVCSimBuildingDef@@ : CParentDefClassBase); push 0x48 = sizeof(CSimBuildingDef) (header assert).
// Shape: `return new CSimBuildingDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CSimBuildingDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CSimBuildingDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CSimBuildingDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSIMBUILDINGDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_string.h"
#include "engine/CSimBuildingDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CSimBuildingDef::Alloc()
{
    return new CSimBuildingDef;
}