// CPhysicsDef::Alloc() -- the def factory: new CPhysicsDef (operator new 0x00BFEA1A, 0x44 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CPhysicsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044F67C, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CPhysicsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01231E34
//   (RTTI .?AVCPhysicsDef@@ : CSubDefClassBase); push 0x44 = sizeof(CPhysicsDef) (header assert).
// Shape: `return new CPhysicsDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CPhysicsDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CPhysicsDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CPhysicsDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPHYSICSDEF_ALLOC
#define FABLE_RETAIL_CPHYSICSDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CPhysicsDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CPhysicsDef::Alloc()
{
    return new CPhysicsDef;
}