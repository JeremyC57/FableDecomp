// CSpecialAbilitiesMultiStrikeDef::Alloc() -- the def factory: new CSpecialAbilitiesMultiStrikeDef (operator new 0x00BFEA1A, 0x9c bytes), the default constructor 0x00457178 out of line
// Leaf: ?Alloc@CSpecialAbilitiesMultiStrikeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045F7A9, 25 bytes, static __fastcall. Name: Ego_r.pdb / FableWin.pdb.
//   `push 9Ch ; call operator new ; test eax,eax ; pop ecx ; je N ; mov ecx,eax ; jmp 0x00457178 ; N: xor eax,eax ; ret`
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DTOR_DECL
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSPECIALABILITIESMULTISTRIKEDEF_COPY_DECLS
#include "fable_string.h"
#include "engine/CSpecialAbilitiesMultiStrikeDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesMultiStrikeDef::Alloc()
{
    return new CSpecialAbilitiesMultiStrikeDef;
}
