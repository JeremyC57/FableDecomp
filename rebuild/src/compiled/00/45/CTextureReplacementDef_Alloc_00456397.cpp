// CTextureReplacementDef::Alloc() -- the def factory: new CTextureReplacementDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the compiler-generated default constructor 0x00454673
// Leaf: ?Alloc@CTextureReplacementDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00456397, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CTextureReplacementDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x34 = sizeof(CTextureReplacementDef) (header assert).
// Shape: `return new CTextureReplacementDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CTextureReplacementDef::CTextureReplacementDef() 0x00454673 (??0CTextureReplacementDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x00454673 CTextureReplacementDef_CTextureReplacementDef_00454673.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CTextureReplacementDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_ALLOC
#include "fable_string.h"
#include "engine/CTextureReplacementDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CTextureReplacementDef::Alloc()
{
    return new CTextureReplacementDef;
}