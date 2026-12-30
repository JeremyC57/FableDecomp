// std::__final_insertion_sort over pair<unsigned long, CDefinitionManager::CDefClassInfo> (24-byte elements) -- insertion sort of the first 16, unguarded insertion sort of the rest
// Leaf: ??$__final_insertion_sort@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@std@@YIXPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@0V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B91F0, 81 bytes, __fastcall (first in ecx, last in edx, the comparator pushed).
// Caller: std::sort 0x009B9490, the sort of the definition manager's class records.
// Callees: __insertion_sort 0x009B8F70 (twice), __unguarded_insertion_sort_aux 0x009B80C0. The body is the shared header's (STLport 4.6 _algo.c).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_FASTCALL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_CDEFCLASSINFO_NAMED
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
typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo> Element;
typedef CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo> Compare;
template void __fastcall std::__final_insertion_sort(Element*, Element*, Compare);
