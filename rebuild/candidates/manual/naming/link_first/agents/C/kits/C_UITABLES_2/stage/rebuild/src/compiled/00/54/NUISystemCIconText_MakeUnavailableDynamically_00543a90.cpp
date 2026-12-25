// NUISystem::CIconText::MakeUnavailableDynamically() -- sets Unavailable
// Leaf: ?MakeUnavailableDynamically@CIconText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543A90, 8 bytes: `mov byte ptr [ecx+16Ch],1 ; ret`.
// Identity: slot 93 of the NUISystem::CIconText vtable 0x012470CC, and in no other table; Ego_r.pdb / FableWin.pdb spell the function as above. +0x16c is
//   CIconText::Unavailable, which MakeUnavailable 0x00543A80 (slot 92) sets and MakeAvailable 0x00543AA0 clears.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CICONTEXT_OVERRIDES
#include "engine/NUISystem_CIconText.h"
namespace NUISystem {
void CIconText::MakeUnavailableDynamically()
{
    Unavailable = true;
}
}
