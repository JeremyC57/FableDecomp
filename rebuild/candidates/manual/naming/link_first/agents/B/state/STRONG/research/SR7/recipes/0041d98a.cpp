// NUISystem::CManager::GetIconsDef: the UI_ICONS_DEF definition from the manager's own definition manager, else from the game's.
// Leaf: ?GetIconsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIIconsDef@NUISystem@@@@XZ
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CManager.h"

CDefPointer<NUISystem::CUIIconsDef> NUISystem::CManager::GetIconsDef()
{
    CDefPointer<const CUIIconsDef> icons;
    if (m_pDefinitionManager) {
        long index = m_pDefinitionManager->GetGlobalIndexFromClassIndex("UI_ICONS_DEF", 1);
        m_pDefinitionManager->GetDef(index, &icons);
    } else {
        long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_ICONS_DEF", 1);
        CGameDefinitionManager::Get().GetDef(index, &icons);
    }
    return icons;
}
