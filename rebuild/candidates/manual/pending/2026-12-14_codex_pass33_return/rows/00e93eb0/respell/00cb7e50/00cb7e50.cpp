// Leaf: ?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
// AssociatedRegionName is the string at +24. Threads starts at +4.
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CScriptBase.h"

#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"

void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* function, const CCharString& region)
{
    function->AssociatedRegionName = region;
    Threads.push_back(CCountedPointer<CSpawnedFuncBase>(function));
}
