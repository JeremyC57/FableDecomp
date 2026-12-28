// NUISystem::CManager::GetMiscThingsDef() -- the UI_MISC_THINGS_DEF definition from the manager's own definition manager, else from the game's.
// Leaf: ?GetMiscThingsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIMiscThingsDef@NUISystem@@@@XZ
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb (public virtual).
// Retail 0x0041D8E7, 163 bytes; slot 42 of NUISystem::CManager's class table 0x01230134.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CDefinitionManager::GetGlobalIndexFromClassIndex
//   0x009AD390, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<NUISystem::CUIMiscThingsDef> 0x0042B312 (called at
//   0x0041D929 and 0x0041D965).
// Layout: m_pDefinitionManager +0x64 (read at 0x0041D8F3).
#if defined(_MSC_VER)
#pragma optimize("s", on)
#pragma optimize("y", off)
#endif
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

CDefPointer<NUISystem::CUIMiscThingsDef> NUISystem::CManager::GetMiscThingsDef()
{
    CDefPointer<const CUIMiscThingsDef> misc;
    if (m_pDefinitionManager) {
        long index = m_pDefinitionManager->GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
        m_pDefinitionManager->GetDef(index, &misc);
    } else {
        long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
        CGameDefinitionManager::Get().GetDef(index, &misc);
    }
    return misc;
}
