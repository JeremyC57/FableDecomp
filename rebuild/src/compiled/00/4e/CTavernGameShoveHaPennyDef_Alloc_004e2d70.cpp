// CTavernGameShoveHaPennyDef::Alloc() -- the def factory: new CTavernGameShoveHaPennyDef (operator new 0x00BFEA1A, 0x200 bytes), then a tail jump to the compiler-generated default constructor 0x004E1105
// Leaf: ?Alloc@CTavernGameShoveHaPennyDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E2D70, 25 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CTavernGameShoveHaPennyDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x200 = sizeof(CTavernGameShoveHaPennyDef) (header assert).
// Shape: `return new CTavernGameShoveHaPennyDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CTavernGameShoveHaPennyDef::CTavernGameShoveHaPennyDef() 0x004E1105 (??0CTavernGameShoveHaPennyDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x004E1105 CTavernGameShoveHaPennyDef_CTavernGameShoveHaPennyDef_004e1105.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CTavernGameShoveHaPennyDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_RTTI_DECLS
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CTAVERNGAMESHOVEHAPENNYDEF_ALLOC
#include "fable_string.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CTavernGameShoveHaPennyDef::Alloc()
{
    return new CTavernGameShoveHaPennyDef;
}