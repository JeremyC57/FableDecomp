// CParticleAttacherDef::Alloc() -- the def factory: new CParticleAttacherDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the compiler-generated default constructor 0x004E0B9C
// Leaf: ?Alloc@CParticleAttacherDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E2AFA, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CParticleAttacherDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x34 = sizeof(CParticleAttacherDef) (header assert).
// Shape: `return new CParticleAttacherDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CParticleAttacherDef::CParticleAttacherDef() 0x004E0B9C (??0CParticleAttacherDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004E0B9C CParticleAttacherDef_CParticleAttacherDef_004e0b9c.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CParticleAttacherDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CPARTICLEATTACHERDEF_ALLOC
#include "fable_string.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CParticleAttacherDef::Alloc()
{
    return new CParticleAttacherDef;
}