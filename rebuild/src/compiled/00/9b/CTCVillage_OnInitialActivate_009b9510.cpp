// CVectorMap<unsigned long, CDefinitionManager::CDefClassInfo>::Update() -- if Dirty: std::sort over the elements, then clear Dirty
// Leaf: ?Update@?$CVectorMap@KVCDefClassInfo@CDefinitionManager@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B9510; unreferenced in retail (no call, no data).
// Identity: it calls the std::sort instance 0x009B9490, the sort of the definition manager's 24-byte class records.
// Twin: 0x009B94F0 is the Sort of the same map.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CDefinitionManager::CDefClassInfo>::Update();
