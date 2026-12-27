// CTCHeroExperience::GetInterfaceType() const -- the type of the component, 104
// Leaf: ?GetInterfaceType@CTCHeroExperience@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DB510, 6 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 21 of the class table 0x0125F6C4.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

ETCInterfaceType CTCHeroExperience::GetInterfaceType() const
{
    return TCI_HERO_EXPERIENCE;
}
