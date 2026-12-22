// CFireHeartPatternDef::GetSizeofClass() -- sizeof(CFireHeartPatternDef) = 0x34
// Leaf: ?GetSizeofClass@CFireHeartPatternDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D34EF0, 6 bytes, mov eax,34h ; ret.
// Identity: slot 20 of the class table 0x012CCC50, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CFireHeartPatternDef.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00d34ef0@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CFireHeartPatternDef.h"
unsigned long CFireHeartPatternDef::GetSizeofClass()
{
    return sizeof(CFireHeartPatternDef);
}
