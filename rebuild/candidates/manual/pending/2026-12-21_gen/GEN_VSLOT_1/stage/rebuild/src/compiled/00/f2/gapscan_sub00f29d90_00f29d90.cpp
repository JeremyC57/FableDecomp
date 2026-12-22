// CCutsceneDef::GetSizeofClass() -- sizeof(CCutsceneDef) = 0x9C
// Leaf: ?GetSizeofClass@CCutsceneDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29D90, 6 bytes, mov eax,9Ch ; ret.
// Identity: slot 20 of the class table 0x012FB6E0, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CCutsceneDef.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00f29d90@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CCutsceneDef.h"
unsigned long CCutsceneDef::GetSizeofClass()
{
    return sizeof(CCutsceneDef);
}
