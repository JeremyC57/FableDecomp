// NUISystem::CIconText::MakeUnavailable() -- the text is not available any more
// Leaf: ?MakeUnavailable@CIconText@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543A80, 8 bytes, thiscall; slot 92 of the class table 0x012470CC.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NUISystem_CIconText.h"

void NUISystem::CIconText::MakeUnavailable()
{
    Unavailable = true;
}
