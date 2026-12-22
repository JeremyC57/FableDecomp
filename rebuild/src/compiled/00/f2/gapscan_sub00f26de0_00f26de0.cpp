// CHeroSoulsRoundDef::GetSizeofClass() -- sizeof(CHeroSoulsRoundDef) = 0x38
// Leaf: ?GetSizeofClass@CHeroSoulsRoundDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F26DE0, 6 bytes, mov eax,38h ; ret.
// Identity: slot 20 of the class table 0x012FB430, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CHeroSoulsRoundDef.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00f26de0@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CHeroSoulsRoundDef.h"
unsigned long CHeroSoulsRoundDef::GetSizeofClass()
{
    return sizeof(CHeroSoulsRoundDef);
}
