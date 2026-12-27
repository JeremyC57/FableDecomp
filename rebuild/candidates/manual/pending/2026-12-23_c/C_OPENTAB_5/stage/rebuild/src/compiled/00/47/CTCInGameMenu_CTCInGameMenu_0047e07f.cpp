// CTCInGameMenu::~CTCInGameMenu() -- deletes the components, drops the dialogs and clears the state of the user interface
// Leaf: ??1CTCInGameMenu@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047E07F, 263 bytes, compiled for size.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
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
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCInGameMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"

extern template std::vector<CWideString>::~vector();              // 0x00412130, called out of line
extern template std::vector<CCharString>::~vector();              // 0x00414EA0
extern template std::vector<CEnginePrimitiveHandle>::~vector();   // 0x00440C40

CTCInGameMenu::~CTCInGameMenu()
{
    RemoveFromGlobalTCs();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    PVideoOptionsNotAcceptedDialog = 0;
    PVideoOptionsChangedDialog = 0;
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
}
