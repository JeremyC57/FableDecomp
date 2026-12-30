// CSoundThemeDef::Alloc() -- the def factory: new CSoundThemeDef (operator new 0x00BFEA1A, 0x64 bytes), the default constructor 0x00455EAC out of line
// Leaf: ?Alloc@CSoundThemeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045C5AB, 22 bytes, static __fastcall. Name: Ego_r.pdb / FableWin.pdb.
//   `push 64h ; call operator new ; test eax,eax ; pop ecx ; je N ; mov ecx,eax ; jmp 0x00455EAC ; N: xor eax,eax ; ret`
// Model: engine/CSoundThemeDef.h (retail size 0x64).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSOUNDTHEMEDEF_PASS22
#define FABLE_RETAIL_CSOUNDTHEMEDEF_ALLOC_DECL
#include "rebuild_abi.h"
#include "engine/CSoundThemeDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CSoundThemeDef::Alloc()
{
    return new CSoundThemeDef;
}
