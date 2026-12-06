// CTurncoatDef::Alloc() -- the def factory: new CTurncoatDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the compiler-generated default constructor 0x004DEBA3
// Leaf: ?Alloc@CTurncoatDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E0F9C, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CTurncoatDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x54 = sizeof(CTurncoatDef) (header assert).
// Shape: `return new CTurncoatDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CTurncoatDef::CTurncoatDef() 0x004DEBA3 (??0CTurncoatDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004DEBA3 CTurncoatDef_CTurncoatDef_004deba3.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CTurncoatDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTURNCOATDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CTURNCOATDEF_RTTI_DECLS
#define FABLE_RETAIL_CTURNCOATDEF_ALLOC
#include "fable_string.h"
#include "engine/CTurncoatDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CTurncoatDef::Alloc()
{
    return new CTurncoatDef;
}