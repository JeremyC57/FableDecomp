// Leaf: ?AddDefClass@CDefinitionManager@@QAEXABVCDefClassInit@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFINITIONMANAGER_ADDDEFCLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASS_REGISTRATION
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CVectorMap.h"
#include "engine/CDefinitionManager.h"

#include "engine/CCRC.h"
#include "engine/CPersistContext.h"
#include "engine/NProgressDisplay.h"
extern bool g_bDefsCompiling;
extern bool g_bDefsLoaded;

void CDefinitionManager::AddDefClass(const CDefClassInit& init)
{
    NProgressDisplay::DisplayProgress("Add Def Class", -1.0f, false, false);
    CDefClassInfo info(init);
    DefClassInfo.Insert(CCRC::Calc(0, init.Name.GetAsCharArray(), init.Name.GetLength()), info);
    DefClassInfo.Update();
    if (g_bDefsCompiling || !g_bDefsLoaded) {
        CCharString nullName = "NULLDEF_" + init.Name;
        InstantiateDef(init.Name, nullName, false);
        const CDefinitionManager& manager = *this;
        const CDefClassInfo* registered = manager.GetPDefClassInfo(init.Name);
        CDefPointer<CDefClassBase> def = GetPDefFromGlobalIndex(registered->GlobalIndices[0]);
        CPersistContext context;
        context.InitClearMode();
        def->Transfer(context);
    }
}