#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
// Leaf: ?AddComponent@CAnimationEntry@@QAEXPAVCAnimComponentBase@@@Z
#define FABLE_RETAIL_CANIMATIONENTRY_ADD_COMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CAnimationEntry.h"

void CAnimationEntry::AddComponent(CAnimComponentBase* component)
{
    if (Components.IsNull())
        Components.Reset(new CAnimComponentMap);
    const EAnimComponent type = component->GetType();
    CAnimComponentMap* map = Components.Get();
    CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::iterator old = map->Map.Find(type);
    if (old != map->Map.end())
        map->Map.erase(old);
    Components->Map.Insert(type, CIVCountedPointer<CAnimComponentBase>(component));
    Components->Map.Update();
}
