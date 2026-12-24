// NUISystem::CListArrow::Initialise() -- the CSprite initialiser, then Internal is cleared
// Leaf: ?Initialise@CListArrow@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054C250.
// Identity: slot 43 of the NUISystem::CListArrow vtable 0x01248F94, and in no other table; Ego_r.pdb / FableWin.pdb ?Initialise@CListArrow@NUISystem@@UAEXXZ.
// Callee: NUISystem::CSprite::Initialise() 0x0041A8D0 (slot 43 of the CSprite vtable). +0x18c is CListArrow::Internal (Ego_r.pdb +0x1bc).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CLISTARROW_MEMBERS
#define FABLE_RETAIL_CLISTARROW_OVERRIDES
#include "engine/NUISystem_CListArrow.h"
namespace NUISystem {
void CListArrow::Initialise()
{
    CSprite::Initialise();
    Internal = false;
}
}
