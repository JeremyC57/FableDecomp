// CCreatureModeDef::Alloc() -- the def factory: new CCreatureModeDef (operator new 0x00BFEA1A, 0x40 bytes), then a tail jump to the compiler-generated default constructor 0x004DE7DC
// Leaf: ?Alloc@CCreatureModeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E0B4B, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CCreatureModeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x40 = sizeof(CCreatureModeDef) (header assert).
// Shape: `return new CCreatureModeDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CCreatureModeDef::CCreatureModeDef() 0x004DE7DC (??0CCreatureModeDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004DE7DC CCreatureModeDef_CCreatureModeDef_004de7dc.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CCreatureModeDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREMODEDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CCREATUREMODEDEF_ALLOC
#include "fable_string.h"
#include "engine/CCreatureModeDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CCreatureModeDef::Alloc()
{
    return new CCreatureModeDef;
}