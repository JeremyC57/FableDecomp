// Leaf: ?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_ERASEFROMKEY
#define FABLE_RETAIL_CVECTORMAP_INSERT
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

void CParentDefClassBase::RemoveSubDef(const CCharString& name)
{
    SubDefInfoMap.EraseFromKey(name.GetCRC());
    SubDefInfoMap.Update();
}
