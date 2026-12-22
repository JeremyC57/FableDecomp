// Leaf: ?TransferBinaryIn@CAnimationSet@@QAEXAAVCMemoryDataInputStream@@@Z
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSFER_IN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CMemoryDataInputStream.h"
template <class T> FABLE_FORCEINLINE T PersistRead(CMemoryDataInputStream& stream)
{
    T value;
    stream.Read(&value, sizeof(value));
    return value;
}
void CAnimationSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = PersistRead<unsigned long>(stream);
    Anims.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        Anims[i].first = PersistRead<unsigned long>(stream);
        Anims[i].second.TransferBinaryIn(stream);
    }
    DefaultFlags = PersistRead<long>(stream);
    DefaultTransitionTime = PersistRead<long>(stream);
    DefaultDelay = PersistRead<long>(stream);
    DefaultGroup.TransferBinaryIn(stream);
}
