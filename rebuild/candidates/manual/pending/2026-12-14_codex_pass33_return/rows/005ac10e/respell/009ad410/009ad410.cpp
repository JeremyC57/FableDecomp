// Flags: /O2 /Oy /W3
// CDefinitionManager first checks the CRC index and falls back to the loaded symbol map.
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_SAVEBINARY_PASS23
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#include "engine/CCRC.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

// Leaf: ?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    long index;
    if (name.GetLength() == 0)
        return 0;
    if (!NameCRCToIndexMap.empty()) {
        long key = name.GetCRC();
        CVectorMap<unsigned long,long>::const_iterator it = NameCRCToIndexMap.Find(key);
        if (it != NameCRCToIndexMap.end())
            return it->second;
    } else if (PDefinitionSymbolMap->FindSymbol(name, index)) {
        return index;
    }
    return 0;
}
