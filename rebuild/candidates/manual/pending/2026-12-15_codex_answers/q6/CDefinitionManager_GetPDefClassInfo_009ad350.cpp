// Leaf: ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z
// Flags: /O2 /Oy /W3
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
CDefinitionManager::CDefClassInfo* CDefinitionManager::GetPDefClassInfo(unsigned long crc)
{
    CVectorMap<unsigned long, CDefClassInfo>::iterator i = DefClassInfo.Find(crc);
    if (i == DefClassInfo.end())
        return 0;
    return &i->second;
}
