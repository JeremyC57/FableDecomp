// CTCInGameMenu::PeekGuiDef: the PLAYER_GUI definition by class index 1 (the handle releases its reference on return).
// Leaf: ?PeekGuiDef@CTCInGameMenu@@ABEABVCPlayerGuiDef@@XZ
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInGameMenu.h"

const CPlayerGuiDef& CTCInGameMenu::PeekGuiDef() const
{
    CDefPointer<const CPlayerGuiDef> def;
    CGameDefinitionManager::Get().GetDef("PLAYER_GUI", 1, &def);
    return *def;
}
