// CArenaRoundDef::GetSizeofClass() -- sizeof(CArenaRoundDef) = 0x38
// Leaf: ?GetSizeofClass@CArenaRoundDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F25B30, 6 bytes, mov eax,38h ; ret.
// Identity: slot 20 of the class table 0x012FB288, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CArenaRoundDef.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00f25b30@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArenaRoundDef.h"
unsigned long CArenaRoundDef::GetSizeofClass()
{
    return sizeof(CArenaRoundDef);
}
