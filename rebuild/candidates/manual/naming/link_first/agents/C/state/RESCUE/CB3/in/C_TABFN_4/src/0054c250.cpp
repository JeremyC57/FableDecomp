// NUISystem::CListArrow::Initialise() -- the sprite's Initialise, then Internal cleared
// Leaf: ?Initialise@CListArrow@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C250; slot 43 of the class table 0x01248F94.
// Name: Ego_r.pdb and FableWin.pdb; member Internal (+0x18c) from the shared header. The row was a free function named ChangeCameraAngle.
// Callee: CSprite::Initialise @ 0x0041A8D0.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CLISTARROW_MEMBERS
#define FABLE_RETAIL_CLISTARROW_VTABLE
#include "engine/NUISystem_CListArrow.h"

void NUISystem::CListArrow::Initialise()
{
    CSprite::Initialise();
    Internal = false;
}
