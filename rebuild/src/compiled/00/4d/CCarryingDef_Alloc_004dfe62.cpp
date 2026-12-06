// CCarryingDef::Alloc() -- the def factory: new CCarryingDef (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the compiler-generated default constructor 0x004DD8FF
// Leaf: ?Alloc@CCarryingDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004DFE62, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CCarryingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x38 = sizeof(CCarryingDef) (header assert).
// Shape: `return new CCarryingDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CCarryingDef::CCarryingDef() 0x004DD8FF (??0CCarryingDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004DD8FF CCarryingDef_CCarryingDef_004dd8ff.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CCarryingDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRYINGDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CCARRYINGDEF_ALLOC
#include "fable_string.h"
#include "engine/CCarryingDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CCarryingDef::Alloc()
{
    return new CCarryingDef;
}