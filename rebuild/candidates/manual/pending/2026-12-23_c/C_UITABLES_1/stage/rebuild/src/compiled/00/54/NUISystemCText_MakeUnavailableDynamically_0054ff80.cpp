// NUISystem::CText::MakeUnavailableDynamically() -- sets Unavailable
// Leaf: ?MakeUnavailableDynamically@CText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054FF80, 8 bytes: `mov byte ptr [ecx+189h],1 ; ret`.
// Identity: slot 93 of the NUISystem::CText vtable 0x01249CCC, and in no other table; Ego_r.pdb and FableWin.pdb spells the function as above. +0x189 is CText::Unavailable, which
//   MakeAvailable 0x0054FF90 clears.
#define FABLE_RETAIL_CTEXT_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CText.h"
namespace NUISystem {
void CText::MakeUnavailableDynamically()
{
    Unavailable = true;
}
}
