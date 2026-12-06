// CFishingDef::Alloc() -- the def factory: new CFishingDef (operator new 0x00BFEA1A, 0x7C bytes), then a tail jump to the compiler-generated default constructor 0x004DE8F5
// Leaf: ?Alloc@CFishingDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E0DB9, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CFishingDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x7C = sizeof(CFishingDef) (header assert).
// Shape: `return new CFishingDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CFishingDef::CFishingDef() 0x004DE8F5 (??0CFishingDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004DE8F5 CFishingDef_CFishingDef_004de8f5.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CFishingDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CFISHINGDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CFISHINGDEF_PASS22
#define FABLE_RETAIL_CFISHINGDEF_ALLOC
#include "fable_string.h"
#include "engine/CFishingDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CFishingDef::Alloc()
{
    return new CFishingDef;
}