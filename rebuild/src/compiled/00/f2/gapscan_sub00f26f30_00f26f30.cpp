// CHeroSoulsWaveDef::GetSizeofClass() -- sizeof(CHeroSoulsWaveDef) = 0x38
// Leaf: ?GetSizeofClass@CHeroSoulsWaveDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F26F30, 6 bytes, mov eax,38h ; ret.
// Identity: slot 20 of the class table 0x012FB498, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CHeroSoulsWaveDef.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00f26f30@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsWaveDef.h"
unsigned long CHeroSoulsWaveDef::GetSizeofClass()
{
    return sizeof(CHeroSoulsWaveDef);
}
