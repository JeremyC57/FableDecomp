// CCreatureGeneratorDef::Alloc() -- the def factory: new CCreatureGeneratorDef (operator new 0x00BFEA1A, 0x40 bytes), then a tail jump to the compiler-generated default constructor 0x004DE1DF
// Leaf: ?Alloc@CCreatureGeneratorDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E0513, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CCreatureGeneratorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x40 = sizeof(CCreatureGeneratorDef) (header assert).
// Shape: `return new CCreatureGeneratorDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CCreatureGeneratorDef::CCreatureGeneratorDef() 0x004DE1DF (??0CCreatureGeneratorDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004DE1DF CCreatureGeneratorDef_CCreatureGeneratorDef_004de1df.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CCreatureGeneratorDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CCREATUREGENERATORDEF_ALLOC
#include "fable_string.h"
#include "engine/CCreatureGeneratorDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CCreatureGeneratorDef::Alloc()
{
    return new CCreatureGeneratorDef;
}