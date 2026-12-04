#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
// Leaf: ?TransferBinaryIn@CAnimationEntry@@QAEXAAVCMemoryDataInputStream@@@Z
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSFER_IN
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SETDIRTY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CAnimationEntry.h"
#include "engine/CMemoryDataInputStream.h"

void CAnimationEntry::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    BankIndex = stream.ReadSLONG();
    AnimName.TransferBinaryIn(stream);
    GroupName.TransferBinaryIn(stream);
    unsigned long count = stream.ReadULONG();
    if (count == 0)
        return;

    Components.Reset(new CAnimComponentMap);
    Components->Map.reserve(count);
    for (unsigned long i = 0; i < count; ++i) {
        const EAnimComponent key = stream.ReadType<EAnimComponent>();
        typedef CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > AnimationComponents;
        AnimationComponents::iterator it = RegisteredComponentsByType.Find(key);
        CAnimComponentBase* component = it != RegisteredComponentsByType.end() ? it->second.Get()->Alloc() : 0;
        component->TransferBinaryIn(stream);
        const CIVCountedPointer<CAnimComponentBase> pointer(component);
        Components->Map.Insert(key, pointer);
    }
    Components->Map.SetDirty(false);
}
