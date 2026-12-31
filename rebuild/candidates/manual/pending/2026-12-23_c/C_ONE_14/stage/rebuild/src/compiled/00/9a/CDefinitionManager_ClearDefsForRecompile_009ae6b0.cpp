// CDefinitionManager::ClearDefsForRecompile(const CCharString& name) -- for every def whose type name matches (case-insensitively; all defs when the name is empty): make sure it is loaded (LoadDef 0x9AD6E0), then re-file its counted object in the recompile map (+0xc4, operator[] 0x9B7BC0) under {index, key from the object's vslot 0x48}
// Leaf: ?ClearDefsForRecompile@CDefinitionManager@@IAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009AE6B0, length 268 bytes (`ret 4`). Type-name table @ 0x013CA828 (GetName 0x9D49F0), _stricmp 0xBFEBA8, key-data ctor 0x9BAA70.
// Note: the +1/+1/-1 refcount triple is a by-value pass-through copy (param copy, return copy, param dtor); the map-slot assignment keeps the old pointer in a local (short release form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRINGTABLE_ASCHARARRAY
#define FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE
#define FABLE_RETAIL_CDEFSTRING_EQUALSCASEINSENSITIVE_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLEARDEFSFORRECOMPILE_ONE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_INITCLEARMODE_ONE
#include <string.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

void CDefinitionManager::ClearDefsForRecompile(const CCharString& name)
{
    CPersistContext context;
    context.InitClearMode();
    unsigned long count = InstantiatedDefs.size();
    for (long i = 0; i < count; ++i) {
        CInstantiatedDefInfo* def = InstantiatedDefs[i];
        if (!name.IsEmpty() && !def->ClassName.EqualsCaseInsensitive(name))
            continue;
        LoadDef(i);                                                      // GetPDefFromGlobalIndex 0x009ADA10, expanded here
        CDefPointer<const CDefClassBase> pdef = CDefPointer<CDefClassBase>(InstantiatedDefs[i]->PDef);
        def->PDef->Transfer(context);
        RecompiledDefs[i] = pdef;
    }
}
