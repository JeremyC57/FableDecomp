// Leaf: ?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefPointer.h"
#ifndef FABLE_TEST_NAMED_DEF_DECLARATIONS
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const
{
    long index = GetDefGlobalIndexFromName(name);
    if (index > 0) {
        LoadDef(index);
        return InstantiatedDefs[index]->PDef;
    }
    return CDefPointer<const CDefClassBase>();
}
#endif
