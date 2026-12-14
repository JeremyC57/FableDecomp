// Leaf: ?GetMiscThingsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIMiscThingsDef@NUISystem@@@@XZ
// Retail: 0x0041D8E7, 163 bytes.
// Flags: /Os /Oy-
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD

#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CManager.h"

// Retail calls the CUIMiscThingsDef specialization at 0x0042B312 in both branches.
template<> inline bool CDefinitionManager::GetDef<NUISystem::CUIMiscThingsDef>(
    long index, CDefPointer<const NUISystem::CUIMiscThingsDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}

CDefPointer<NUISystem::CUIMiscThingsDef> NUISystem::CManager::GetMiscThingsDef()
{
    CDefPointer<const CUIMiscThingsDef> definition;
    if (m_pDefinitionManager) {
        long index = m_pDefinitionManager->GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
        m_pDefinitionManager->GetDef(index, &definition);
    } else {
        long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
        CGameDefinitionManager::Get().GetDef(index, &definition);
    }
    return definition;
}
