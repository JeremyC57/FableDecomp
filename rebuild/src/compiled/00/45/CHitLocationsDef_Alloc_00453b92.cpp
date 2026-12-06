// CHitLocationsDef::Alloc() -- the def factory: new CHitLocationsDef (operator new 0x00BFEA1A, 0x34 bytes), then a tail jump to the compiler-generated default constructor 0x0045264E
// Leaf: ?Alloc@CHitLocationsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00453B92, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CHitLocationsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x
//   (RTTI  : CSubDefClassBase); push 0x34 = sizeof(CHitLocationsDef) (header assert).
// Shape: `return new CHitLocationsDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callee: CHitLocationsDef::CHitLocationsDef() 0x0045264E (??0CHitLocationsDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb), the landed implicit-ctor row (0x0045264E CHitLocationsDef_CHitLocationsDef_0045264e.cpp) built from this header.
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CHitLocationsDef's default ctor compiler-generated, so no ctor is declared;
//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHITLOCATIONSDEF_ALLOC
#include "fable_string.h"
#include "engine/CHitLocationsDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CHitLocationsDef::Alloc()
{
    return new CHitLocationsDef;
}