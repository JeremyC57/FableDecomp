#define FABLE_RETAIL_CANIMATIONSET_TRANSFERBINARYIN
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSFER_IN
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimationSet.h"
#include "engine/CMemoryDataInputStream.h"
struct CAnimPair { unsigned long first; CAnimationEntry second; CAnimPair() : first(0), second() { } };

void CAnimationSet::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    unsigned long count = stream.ReadULONG();
    Anims.resize(count, reinterpret_cast<const std::pair<unsigned long, CAnimationEntry>&>(CAnimPair()));
    for (unsigned long i = 0; i < count; ++i) {
        Anims[i].first = stream.ReadULONG();
        Anims[i].second.TransferBinaryIn(stream);
    }
    DefaultFlags = stream.ReadSLONG();
    DefaultTransitionTime = stream.ReadSLONG();
    DefaultDelay = stream.ReadSLONG();
    DefaultGroup.TransferBinaryIn(stream);
}
