// CConversation::GetSizeofClass() -- sizeof(CConversation) = 0x5C
// Leaf: ?GetSizeofClass@CConversation@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E54D00, 6 bytes, mov eax,5Ch ; ret.
// Identity: slot 20 of the class table 0x012E5FF0, the GetSizeofClass slot of every CDefClassBase table (landed rows of the sibling def classes). The constant is
//   the class size in engine/CConversation.h. Ego_r.pdb / FableWin.pdb have this spelling. No code calls the address, only the table holds it.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?ReturnConstant_00e54d00@T@@QAEHXZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CConversation.h"
unsigned long CConversation::GetSizeofClass()
{
    return sizeof(CConversation);
}
