// CTCInGameMenu::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCInGameMenu@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00486172, 23 bytes, `ret 4`, slot 22 of the class table 0x01236804. The text is made here, without a call of StatGetClassTypeName.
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

CCharString CTCInGameMenu::GetClassTypeName() const
{
    return CCharString("CTCInGameMenu", -1);
}
