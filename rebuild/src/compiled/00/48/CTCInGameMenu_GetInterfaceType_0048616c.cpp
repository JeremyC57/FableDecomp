// CTCInGameMenu::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCInGameMenu@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048616C, 6 bytes, slot 21 of the class table 0x01236804.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInGameMenu.h"
#pragma optimize("s", on)

ETCInterfaceType CTCInGameMenu::GetInterfaceType() const
{
    return TCI_IN_GAME_MENU;
}
